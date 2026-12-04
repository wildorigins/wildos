#include "installrelay.h"
#include "terminalview.h"

#include <KWindowSystem>

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QRegularExpression>
#include <QWidget>
#include <QWindow>

namespace
{
const QString service = QStringLiteral("org.wildos.Installs");
const QString path = QStringLiteral("/org/wildos/Installs/Relay");
const QString iface = QStringLiteral("org.wildos.Installs1.Relay");

QDBusMessage method(const QString &name, const QVariantList &args)
{
    QDBusMessage msg = QDBusMessage::createMethodCall(service, path, iface, name);
    msg.setArguments(args);
    return msg;
}

QString readProc(int pid, const char *file)
{
    QFile f(QStringLiteral("/proc/%1/%2").arg(pid).arg(QLatin1String(file)));
    if (!f.open(QIODevice::ReadOnly)) {
        return {};
    }
    return QString::fromUtf8(f.read(4096)).trimmed();
}

// The program actually running: the deepest of the foreground process's
// first children (the wrapping shell, sudo, then apt).
int leafOf(int pid)
{
    for (int depth = 0; depth < 16; ++depth) {
        const int child = readProc(pid, QByteArray("task/" + QByteArray::number(pid) + "/children").constData()).section(QLatin1Char(' '), 0, 0).toInt();
        if (child <= 0) {
            break;
        }
        pid = child;
    }
    return pid;
}

// What the last line of output shows on screen: no colours or cursor
// moves, only the text after the last carriage return.
QString screenText(const QString &text)
{
    static const QRegularExpression escapes(QStringLiteral("\x1b\\[[0-?]*[ -/]*[@-~]|\x1b\\][^\x07\x1b]*(\x07|\x1b\\\\)?|\x1b[()*+][0-9A-Za-z]|\x1b[=>78DEHMNOZc]"));
    QString s = text;
    s.remove(escapes);
    return s;
}
}

QStringList InstallRelay::wrap(const QStringList &command)
{
    static const QString script = QStringLiteral("\"$@\"; s=$?; printf '\\033]777;wildos-exit;%d\\007' \"$s\"; exit \"$s\"");
    return QStringList{QStringLiteral("/bin/sh"), QStringLiteral("-c"), script, QStringLiteral("sh")} + command;
}

bool InstallRelay::wanted(const QString &argv0, const QStringList &command)
{
    if (command.isEmpty() || QFileInfo(argv0).fileName() != QLatin1String("x-terminal-emulator")) {
        return false;
    }
    static const QRegularExpression installWords(QStringLiteral("(^|[\\s/'\";&|])(apt|apt-get|aptitude|dpkg|pkcon|nala|gdebi|flatpak|steamdeps)(\\s|$)|\\binstall\\b"));
    return installWords.match(command.join(QLatin1Char(' '))).hasMatch();
}

InstallRelay::InstallRelay(TerminalView *view, QWidget *window, const QStringList &command)
    : QObject(window)
    , m_view(view)
    , m_window(window)
    , m_command(command)
{
    m_pid = view->getShellPID();

    m_flush.setInterval(100);
    connect(&m_flush, &QTimer::timeout, this, &InstallRelay::flush);
    m_quiet.setSingleShot(true);
    m_quiet.setInterval(1000);
    connect(&m_quiet, &QTimer::timeout, this, &InstallRelay::checkWaiting);

    connect(view, &QTermWidget::receivedData, this, &InstallRelay::onData);
    connect(view, &QTermWidget::finished, this, &InstallRelay::detach);
    connect(qApp, &QCoreApplication::aboutToQuit, this, &InstallRelay::detach);

    QDBusConnection bus = QDBusConnection::systemBus();
    bus.connect(service, path, iface, QStringLiteral("Input"), this, SLOT(onInput(QString, QString)));
    bus.connect(service, path, iface, QStringLiteral("Raise"), this, SLOT(onRaise(QString, QString)));

    const QVariantMap props = {{QStringLiteral("command"), command}, {QStringLiteral("pid"), uint(std::max(m_pid, 0))}};
    auto *pending = new QDBusPendingCallWatcher(bus.asyncCall(method(QStringLiteral("Attach"), {props}), 5000), this);
    connect(pending, &QDBusPendingCallWatcher::finished, this, [this, pending] {
        QDBusPendingReply<QString> reply = *pending;
        pending->deleteLater();
        if (reply.isError()) {
            // No install card on this PC: the terminal carries on alone.
            m_failed = true;
            m_pending.clear();
            return;
        }
        m_id = reply.value();
        flush();
        m_flush.start();
        if (m_detached) {
            m_detached = false;
            detach();
        }
    });
}

void InstallRelay::onData(const QString &latin1)
{
    if (m_failed) {
        return;
    }
    // The widget hands the pty's bytes over as Latin-1; the program wrote
    // UTF-8, possibly split across reads.
    QString text = m_decoder.decode(latin1.toLatin1());
    static const QRegularExpression exitMark(QStringLiteral("\x1b\\]777;wildos-exit;(\\d+)\x07"));
    const QRegularExpressionMatch mark = exitMark.match(m_carry + text);
    if (mark.hasMatch()) {
        m_exit = mark.captured(1).toInt();
        text.remove(exitMark);
    }
    m_carry = text.right(32);
    m_pending.append(text);
    const int nl = text.lastIndexOf(QLatin1Char('\n'));
    m_line = nl >= 0 ? text.mid(nl + 1) : m_line + text;
    if (m_line.size() > 2048) {
        m_line = m_line.right(2048);
    }
    if (m_state != QLatin1String("installing")) {
        report(QStringLiteral("installing"), QString());
    }
    m_quiet.start();
}

void InstallRelay::flush()
{
    if (m_id.isEmpty() || m_pending.isEmpty()) {
        return;
    }
    QDBusConnection::systemBus().asyncCall(method(QStringLiteral("Output"), {m_id, m_pending}));
    m_pending.clear();
}

void InstallRelay::report(const QString &state, const QString &note)
{
    m_state = state;
    if (!m_id.isEmpty()) {
        flush();
        const QVariantMap props = {{QStringLiteral("state"), state}, {QStringLiteral("note"), note}};
        QDBusConnection::systemBus().asyncCall(method(QStringLiteral("Report"), {m_id, props}));
    }
}

void InstallRelay::checkWaiting()
{
    if (!m_view || m_id.isEmpty()) {
        return;
    }
    int fg = m_view->getForegroundProcessId();
    if (fg <= 0) {
        fg = m_pid;
    }
    fg = leafOf(fg);
    const QString comm = readProc(fg, "comm");
    QString line = screenText(m_line);
    const int cr = line.lastIndexOf(QLatin1Char('\r'), line.endsWith(QLatin1Char('\r')) ? -2 : -1);
    if (cr >= 0) {
        line = line.mid(cr + 1);
    }
    line = line.trimmed();

    // sudo's "[sudo] password for dan:", su's "Password:", or pkexec,
    // whose password goes to the admin prompt rather than the terminal.
    static const QRegularExpression passwordWords(
        QStringLiteral("password|passphrase|passwort|mot de passe|contrase|senha|wachtwoord|parola|hasło|heslo|jelszó|пароль|密码|密碼|パスワード|mật khẩu"),
        QRegularExpression::CaseInsensitiveOption);
    if (comm == QLatin1String("pkexec") || (!line.isEmpty() && (line.startsWith(QLatin1String("[sudo]")) || passwordWords.match(line).hasMatch()))) {
        if (m_state != QLatin1String("waiting-password")) {
            report(QStringLiteral("waiting-password"), line);
        }
        return;
    }
    if (line.isEmpty()) {
        return;
    }
    // A process reading the terminal sleeps in the tty driver. Where the
    // kernel will not say (sudo runs as root), a line ending the way
    // questions do stands in for it.
    const QString wchan = readProc(fg, "wchan");
    const QString stat = readProc(fg, "stat");
    const bool sleeping = stat.section(QLatin1Char(')'), -1).trimmed().startsWith(QLatin1Char('S'));
    bool reading;
    if (!wchan.isEmpty() && wchan != QLatin1String("0")) {
        reading = sleeping && (wchan.contains(QLatin1String("tty_read")) || wchan.contains(QLatin1String("wait_woken")));
    } else {
        static const QRegularExpression question(QStringLiteral("[:?\\]>)]$"));
        reading = question.match(line).hasMatch();
    }
    if (reading && m_state != QLatin1String("waiting-input")) {
        report(QStringLiteral("waiting-input"), line);
    }
}

void InstallRelay::onInput(const QString &id, const QString &text)
{
    if (id != m_id || !m_view) {
        return;
    }
    m_view->sendText(text + QLatin1Char('\r'));
}

void InstallRelay::onRaise(const QString &id, const QString &token)
{
    if (id != m_id || !m_window) {
        return;
    }
    if (m_window->isMinimized()) {
        m_window->showNormal();
    }
    m_window->show();
    m_window->raise();
    if (!token.isEmpty()) {
        KWindowSystem::setCurrentXdgActivationToken(token);
    }
    if (QWindow *w = m_window->windowHandle()) {
        KWindowSystem::activateWindow(w);
    }
    m_window->activateWindow();
}

void InstallRelay::detach()
{
    if (m_failed || m_detached) {
        return;
    }
    m_detached = true;
    if (m_id.isEmpty()) {
        // Attach has not answered yet; it detaches when it does.
        return;
    }
    m_flush.stop();
    // The command's own exit status when it reported one; otherwise still
    // running means the window was closed on it.
    const bool ok = m_exit >= 0 ? m_exit == 0 : m_pid <= 0 || !QFileInfo::exists(QStringLiteral("/proc/%1").arg(m_pid));
    flush();
    // Waited for, briefly: the app may be about to quit.
    QDBusConnection::systemBus().call(method(QStringLiteral("Detach"), {m_id, ok, QString()}), QDBus::Block, 1000);
}
