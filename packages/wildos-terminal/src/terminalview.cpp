#include "terminalview.h"
#include "config.h"
#include "termlinks.h"

#include <QApplication>
#include <QBuffer>
#include <QClipboard>
#include <QHash>
#include <QDesktopServices>
#include <QDir>
#include <QFileInfo>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QProcess>
#include <QProcessEnvironment>
#include <QSaveFile>
#include <QScrollBar>
#include <QStandardPaths>
#include <QTimer>
#include <QUuid>

namespace
{
// The design's ThinScrollBar, in widget form: no track, a slim pale thumb.
const QString scrollBarStyle = QStringLiteral(
    "QScrollBar:vertical { background: transparent; width: 12px; margin: 2px 2px 2px 2px; border: none; }"
    "QScrollBar::handle:vertical { background: rgba(%1,%2); border-radius: 3px; min-height: 32px; margin: 0px 2px 0px 2px; }"
    "QScrollBar::handle:vertical:hover { background: rgba(%1,%3); margin: 0px 1px 0px 1px; }"
    "QScrollBar::handle:vertical:pressed { background: rgba(%1,%4); margin: 0px 1px 0px 1px; }"
    "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; border: none; background: none; }"
    "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }");

const QString noScrollBarStyle = QStringLiteral(
    "QScrollBar:vertical { background: transparent; width: 12px; margin: 2px 2px 2px 2px; border: none; }"
    "QScrollBar::handle:vertical, QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical,"
    "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { border: none; background: none; }");

// Pale on dark colours and dark on light ones, whichever stands out more.
QString scrollBarStyleOn(const QColor &background)
{
    const bool light = qGray(background.rgb()) > 127;
    return scrollBarStyle.arg(light ? QStringLiteral("0,0,0") : QStringLiteral("255,255,255"),
                              light ? QStringLiteral("0.36") : QStringLiteral("0.28"),
                              light ? QStringLiteral("0.48") : QStringLiteral("0.40"),
                              light ? QStringLiteral("0.56") : QStringLiteral("0.48"));
}

QString expandHome(const QString &path)
{
    if (path == QLatin1String("~")) {
        return QDir::homePath();
    }
    if (path.startsWith(QLatin1String("~/"))) {
        return QDir::homePath() + path.mid(1);
    }
    return path;
}

// The key the bash integration binds to its edit; no keyboard sends it.
const QString editKey = QStringLiteral("\x1b[59999~");
// Written at the end of each prompt and before each command runs.
const QString promptMark = QStringLiteral("\x1b]133;B;wildos\x07");
const QString commandMark = QStringLiteral("\x1b]133;C\x07");

QString bashIntegration()
{
    // A build run from its tree uses the file beside the sources.
    const QString installed = QStringLiteral(WILDOS_TERMINAL_DATADIR "/bash-integration.sh");
    if (QFileInfo::exists(installed)) {
        return installed;
    }
    const QString source = QStringLiteral(WILDOS_TERMINAL_SOURCEDIR "/bash-integration.sh");
    return QFileInfo::exists(source) ? source : QString();
}

// The colour predicted commands are drawn in: the scheme's text colour, faded
// towards its background. The scheme's own grey will not do, in Solarized
// Dark it is almost the background.
QString predictColour()
{
    const Scheme &scheme = Config::instance()->currentScheme();
    auto mix = [](int text, int back) {
        return QString::number((text * 62 + back * 38) / 100);
    };
    const QColor &f = scheme.foreground, &b = scheme.background;
    return QStringLiteral("38;2;%1;%2;%3").arg(mix(f.red(), b.red()), mix(f.green(), b.green()), mix(f.blue(), b.blue()));
}

// A private file per terminal in the runtime directory, which only this
// user can read.
QString newEditFile()
{
    const QString runtime = QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation);
    if (runtime.isEmpty()) {
        return QString();
    }
    const QString dir = runtime + QStringLiteral("/wildos-terminal");
    if (!QDir().mkpath(dir)) {
        return QString();
    }
    QFile::setPermissions(dir, QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
    return dir + QStringLiteral("/edit-") + QUuid::createUuid().toString(QUuid::WithoutBraces);
}

// Thin accent outline around the pane that has focus when a tab is split,
// as Windows Terminal marks it. It never takes the pointer.
class Outline : public QWidget
{
public:
    explicit Outline(QWidget *parent)
        : QWidget(parent)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setAttribute(Qt::WA_NoSystemBackground);
        setFocusPolicy(Qt::NoFocus);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        QColor c = Config::instance()->accent();
        c.setAlphaF(0.85);
        p.setPen(QPen(c, 1));
        p.drawRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5));
    }
};
}

TerminalView::TerminalView(const QVariantMap &profile, const QString &directory, const QStringList &command, QWidget *parent)
    : QTermWidget(0, parent)
    , m_profileId(profile.value(QStringLiteral("id")).toString())
    , m_profileName(profile.value(QStringLiteral("name")).toString())
    , m_icon(profile.value(QStringLiteral("icon"), QStringLiteral("terminal")).toString())
{
    Config *config = Config::instance();

    QStringList program = command;
    if (program.isEmpty()) {
        program = QProcess::splitCommand(profile.value(QStringLiteral("command")).toString());
    }
    if (program.isEmpty()) {
        program = {config->defaultShell()};
    }
    // A plain bash gets the integration that lets a selection in the line
    // being typed be deleted. Anything else, bash with options of its own
    // included, starts exactly as asked.
    const QString integration = bashIntegration();
    if (command.isEmpty() && program.size() == 1 && QFileInfo(program.first()).fileName() == QLatin1String("bash") && !integration.isEmpty()) {
        m_editFile = newEditFile();
        if (!m_editFile.isEmpty()) {
            program << QStringLiteral("--rcfile") << integration;
        }
    }
    setShellProgram(program.first());
    setArgs(program.mid(1));

    QString dir = directory;
    if (dir.isEmpty()) {
        dir = expandHome(profile.value(QStringLiteral("directory")).toString());
    }
    if (dir.isEmpty() || !QFileInfo(dir).isDir()) {
        dir = QDir::homePath();
    }
    setWorkingDirectory(dir);

    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert(QStringLiteral("TERM"), QStringLiteral("xterm-256color"));
    env.insert(QStringLiteral("COLORTERM"), QStringLiteral("truecolor"));
    env.insert(QStringLiteral("TERM_PROGRAM"), QStringLiteral("wildos-terminal"));
    env.remove(QStringLiteral("DESKTOP_STARTUP_ID"));
    env.remove(QStringLiteral("XDG_ACTIVATION_TOKEN"));
    env.remove(QStringLiteral("WILDOS_TERMINAL_EDIT_FILE"));
    env.remove(QStringLiteral("WILDOS_TERMINAL_PREDICT"));
    if (!m_editFile.isEmpty()) {
        if (config->predictCommands()) {
            env.insert(QStringLiteral("WILDOS_TERMINAL_PREDICT"), predictColour());
        }
        env.insert(QStringLiteral("WILDOS_TERMINAL_EDIT_FILE"), m_editFile);
    }
    setEnvironment(env.toStringList());

    // The stock pieces of the widget that would look like another app:
    // the size label while resizing and the flow control warning box.
    // Ctrl+S freezing output surprises people coming from Windows, so XON
    // and XOFF are off as there.
    setTerminalSizeHint(false);
    setFlowControlEnabled(false);
    setFlowControlWarningEnabled(false);
    setConfirmMultilinePaste(false);
    setMotionAfterPasting(2);
    setScrollBarPosition(QTermWidget::ScrollBarRight);
    setMargin(6);
    setAutoClose(true);
    setContextMenuPolicy(Qt::CustomContextMenu);

    if (QScrollBar *bar = findChild<QScrollBar *>()) {
        bar->setAttribute(Qt::WA_TranslucentBackground);
        bar->setAutoFillBackground(false);
        connect(bar, &QScrollBar::rangeChanged, this, &TerminalView::styleScrollBar);
    }

    applyConfig();

    m_display = display();
    if (m_display) {
        m_display->installEventFilter(this);
        m_links = new TermLinks(this, m_display);
        m_links->setColour(config->currentScheme().foreground);
        connect(m_links, &TermLinks::activated, this, [](const QUrl &url) {
            QDesktopServices::openUrl(url);
        });
    }

    m_outline = new Outline(this);
    m_outline->hide();

    connect(this, &QWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
        if (Config::instance()->pasteOnRightClick() && !(QApplication::keyboardModifiers() & Qt::ShiftModifier)) {
            paste();
        } else {
            Q_EMIT contextMenuWanted(pos);
        }
    });
    connect(this, &QTermWidget::termGetFocus, this, &TerminalView::focused);
    connect(this, &QTermWidget::titleChanged, this, &TerminalView::titleUpdated);
    connect(this, &QTermWidget::finished, this, &TerminalView::closed);
    if (!m_editFile.isEmpty()) {
        connect(this, &QTermWidget::receivedData, this, &TerminalView::watchShell);
    }

    startShellProgram();
}

TerminalView::~TerminalView()
{
    if (!m_editFile.isEmpty()) {
        QFile::remove(m_editFile);
    }
}

void TerminalView::watchShell(const QString &data)
{
    // A mark can be split between two reads, so the end of the last one is
    // kept to be searched with this one.
    const QString text = m_markTail + data;
    const qsizetype prompt = text.lastIndexOf(promptMark);
    const qsizetype command = text.lastIndexOf(commandMark);
    if (prompt >= 0 || command >= 0) {
        m_atPrompt = prompt > command;
    }
    m_markTail = text.right(promptMark.size());
}

void TerminalView::clearSelection()
{
    // QTermWidget has no public way to clear a selection; its noMatchFound
    // slot does exactly that, and the display is redrawn since no output
    // may prompt it.
    QMetaObject::invokeMethod(this, "noMatchFound");
    if (m_display) {
        QMetaObject::invokeMethod(m_display, "updateImage");
    }
}

bool TerminalView::editSelectedInput(const QKeyEvent *key)
{
    if (m_editFile.isEmpty() || !m_atPrompt || !m_display) {
        return false;
    }
    const auto mods = key->modifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier);
    if (mods) {
        return false;
    }
    QString kind;
    if (key->key() == Qt::Key_Delete && !(key->modifiers() & Qt::ShiftModifier)) {
        kind = QStringLiteral("delete");
    } else if (key->key() == Qt::Key_Backspace && !(key->modifiers() & Qt::ShiftModifier)) {
        kind = QStringLiteral("backspace");
    } else if (!key->text().isEmpty() && key->text().at(0).isPrint()) {
        kind = QStringLiteral("type");
    } else {
        return false;
    }

    // Only bash itself may be reading: a program it started, a password
    // prompt among them, must never get the edit key.
    const int shell = getShellPID();
    if (shell <= 0 || getForegroundProcessId() != shell) {
        return false;
    }

    QString text = selectedText(false);
    while (text.endsWith(QLatin1Char('\n'))) {
        text.chop(1);
    }
    if (text.isEmpty() || text.contains(QLatin1Char('\n')) || text.contains(QLatin1Char('\r'))) {
        return false;
    }

    // How far the selection starts from the cursor in screen cells, rows
    // included, which is how readline lays a long line out. Bash turns it
    // into a place in the line and checks the text is there.
    const QRect cursor = m_display->inputMethodQuery(Qt::ImCursorRectangle).toRect();
    if (cursor.height() <= 0) {
        return false;
    }
    const int cursorLine = historyLinesCount() + (cursor.top() - getMargin()) / cursor.height();
    const int cursorColumn = m_display->inputMethodQuery(Qt::ImCursorPosition).toInt();
    int startLine = 0;
    int startColumn = 0;
    getSelectionStart(startLine, startColumn);
    const qint64 cells = qint64(startLine - cursorLine) * screenColumnsCount() + (startColumn - cursorColumn);

    QSaveFile file(m_editFile);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    file.write(QStringLiteral("%1\n%2\n%3").arg(kind).arg(cells).arg(text).toUtf8());
    if (!file.commit()) {
        return false;
    }
    sendText(editKey);
    clearSelection();
    return kind != QLatin1String("type");
}

QWidget *TerminalView::display() const
{
    for (QWidget *w : findChildren<QWidget *>()) {
        if (QByteArray(w->metaObject()->className()).contains("TerminalDisplay")) {
            return w;
        }
    }
    return nullptr;
}

void TerminalView::styleScrollBar()
{
    QScrollBar *bar = findChild<QScrollBar *>();
    if (!bar) {
        return;
    }
    // Nothing to scroll back to yet: the bar keeps its room, so the columns
    // do not change, but shows no thumb.
    const QString style = bar->maximum() > 0 ? scrollBarStyleOn(Config::instance()->currentScheme().background) : noScrollBarStyle;
    if (bar->styleSheet() != style) {
        bar->setStyleSheet(style);
    }
}

void TerminalView::applyConfig()
{
    Config *config = Config::instance();
    setColorScheme(config->currentScheme().path);
    styleScrollBar();
    setTerminalOpacity(config->opacity() / 100.0);
    QFont font = config->terminalFont();
    if (m_zoom != 0) {
        font.setPointSize(std::max(4, font.pointSize() + m_zoom));
    }
    setTerminalFont(font);
    const QString shape = config->cursorShape();
    setKeyboardCursorShape(shape == QLatin1String("block") ? KeyboardCursorShape::BlockCursor
                           : shape == QLatin1String("underline") ? KeyboardCursorShape::UnderlineCursor
                                                                  : KeyboardCursorShape::IBeamCursor);
    setBlinkingCursor(config->cursorBlink());
    setBoldIntense(config->boldBright());
    setHistorySize(config->scrollback());
    if (m_links) {
        m_links->setColour(config->currentScheme().foreground);
    }
}

QString TerminalView::displayTitle() const
{
    // With a prompt that sets no title, the terminal widget gives its own
    // class name (#1016).
    const QString t = title().trimmed();
    return t.isEmpty() || t == QLatin1String("QTermWidget") ? m_profileName : t;
}

QString TerminalView::currentDirectory()
{
    const QString dir = workingDirectory();
    return QFileInfo(dir).isDir() ? dir : QString();
}

QString TerminalView::shellFolder()
{
    const int shell = getShellPID();
    const int front = getForegroundProcessId();
    const auto name = [](int pid) {
        QFile comm(QStringLiteral("/proc/%1/comm").arg(pid));
        return comm.open(QIODevice::ReadOnly) ? QString::fromUtf8(comm.readAll()).trimmed() : QString();
    };
    const QString running = front > 0 ? name(front) : name(shell);
    // What these show is somewhere else, and the folder ssh was started in
    // would be a wrong answer rather than none.
    static const QStringList elsewhere = {
        QStringLiteral("ssh"), QStringLiteral("autossh"), QStringLiteral("sshpass"), QStringLiteral("mosh"), QStringLiteral("mosh-client"),
        QStringLiteral("telnet"), QStringLiteral("sftp"), QStringLiteral("docker"), QStringLiteral("podman"), QStringLiteral("kubectl"),
        QStringLiteral("distrobox"), QStringLiteral("toolbox"), QStringLiteral("lxc"), QStringLiteral("incus"), QStringLiteral("machinectl"),
        QStringLiteral("nsenter"), QStringLiteral("chroot"), QStringLiteral("virsh"), QStringLiteral("tmux: client"), QStringLiteral("screen"),
        QStringLiteral("zellij"), QStringLiteral("sudo"), QStringLiteral("su"), QStringLiteral("doas"), QStringLiteral("run0"),
    };
    if (elsewhere.contains(running)) {
        return QString();
    }
    // A shell started inside the shell has a folder of its own. Any other
    // program leaves the shell where it was.
    static const QStringList shells = {
        QStringLiteral("bash"), QStringLiteral("sh"), QStringLiteral("dash"), QStringLiteral("zsh"), QStringLiteral("fish"),
        QStringLiteral("ksh"), QStringLiteral("tcsh"), QStringLiteral("nu"), QStringLiteral("pwsh"),
    };
    const int pid = front > 0 && shells.contains(running) ? front : shell;
    const QFileInfo folder(QFile::symLinkTarget(QStringLiteral("/proc/%1/cwd").arg(pid)));
    return folder.isDir() ? folder.absoluteFilePath() : QString();
}

bool TerminalView::hasSelection()
{
    return !selectedText(true).isEmpty();
}

QString TerminalView::printableText()
{
    QString text = selectedText(true);
    if (text.trimmed().isEmpty()) {
        QBuffer buffer;
        buffer.open(QIODevice::WriteOnly);
        saveHistory(&buffer);
        text = QString::fromUtf8(buffer.data());
    }
    text.remove(QLatin1Char('\r'));
    QStringList lines = text.split(QLatin1Char('\n'));
    for (QString &line : lines) {
        while (!line.isEmpty() && line.back().isSpace()) {
            line.chop(1);
        }
    }
    // The rows under the prompt are blank until something is written there,
    // and would otherwise print as most of a page of nothing.
    while (!lines.isEmpty() && lines.last().isEmpty()) {
        lines.removeLast();
    }
    while (!lines.isEmpty() && lines.first().isEmpty()) {
        lines.removeFirst();
    }
    return lines.join(QLatin1Char('\n'));
}

void TerminalView::copy()
{
    const QString text = selectedText(true);
    if (!text.isEmpty()) {
        QApplication::clipboard()->setText(text, QClipboard::Clipboard);
    }
}

void TerminalView::paste()
{
    QString text = QApplication::clipboard()->text(QClipboard::Clipboard);
    if (text.isEmpty()) {
        return;
    }
    QString body = text;
    while (body.endsWith(QLatin1Char('\n')) || body.endsWith(QLatin1Char('\r'))) {
        body.chop(1);
    }
    if (Config::instance()->warnMultilinePaste() && (body.contains(QLatin1Char('\n')) || body.contains(QLatin1Char('\r')))) {
        Q_EMIT pasteNeedsConfirming(text);
        return;
    }
    sendPaste(text);
}

void TerminalView::sendPaste(QString text)
{
    text.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
    text.replace(QLatin1Char('\n'), QLatin1Char('\r'));
    if (text.contains(QLatin1Char('\r'))) {
        m_atPrompt = false;
    }
    bracketText(text);
    sendText(text);
    setFocus();
}

void TerminalView::zoomBy(int step)
{
    m_zoom = std::clamp(m_zoom + step, -6, 30);
    applyConfig();
}

void TerminalView::resetZoom()
{
    m_zoom = 0;
    applyConfig();
}

void TerminalView::setOutlined(bool on)
{
    m_outline->setGeometry(rect());
    m_outline->setVisible(on);
    m_outline->raise();
}

void TerminalView::resizeEvent(QResizeEvent *event)
{
    QTermWidget::resizeEvent(event);
    if (m_outline) {
        m_outline->setGeometry(rect());
    }
}

QUrl TerminalView::linkAt(const QPoint &pos) const
{
    return m_links ? m_links->linkAt(pos) : QUrl();
}

bool TerminalView::eventFilter(QObject *watched, QEvent *event)
{
    if (watched != m_display) {
        return QTermWidget::eventFilter(watched, event);
    }
    if (event->type() == QEvent::ShortcutOverride) {
        // The emulator claims Alt with a letter, the arrows, Tab and a few
        // others before any shortcut sees them. Terminal's own shortcuts
        // (Alt+Shift+= to split, Alt+arrows between panes) must win; any
        // key that is not one of them still reaches the shell as typed.
        event->ignore();
        return true;
    }
    if (event->type() == QEvent::KeyPress) {
        auto *key = static_cast<QKeyEvent *>(event);
        const auto mods = key->modifiers() & (Qt::ControlModifier | Qt::ShiftModifier | Qt::AltModifier | Qt::MetaModifier);
        // Shortcuts on Alt are matched here rather than with QShortcut: the
        // emulator's key handling gets them first and X keyboard layouts
        // report the shifted symbol (Alt+Shift+= arrives as Alt+Shift++).
        if (mods == (Qt::AltModifier | Qt::ShiftModifier)) {
            if (key->key() == Qt::Key_Plus || key->key() == Qt::Key_Equal) {
                Q_EMIT windowKey(QStringLiteral("split-right"));
                return true;
            }
            if (key->key() == Qt::Key_Minus || key->key() == Qt::Key_Underscore) {
                Q_EMIT windowKey(QStringLiteral("split-down"));
                return true;
            }
        }
        if (mods == Qt::AltModifier) {
            const QHash<int, QString> arrows = {
                {Qt::Key_Left, QStringLiteral("pane-left")}, {Qt::Key_Right, QStringLiteral("pane-right")},
                {Qt::Key_Up, QStringLiteral("pane-up")}, {Qt::Key_Down, QStringLiteral("pane-down")},
            };
            if (arrows.contains(key->key())) {
                Q_EMIT windowKey(arrows.value(key->key()));
                return true;
            }
        }
        if (mods == (Qt::ControlModifier | Qt::AltModifier) && key->key() >= Qt::Key_1 && key->key() <= Qt::Key_9) {
            Q_EMIT windowKey(QStringLiteral("tab-%1").arg(key->key() - Qt::Key_0));
            return true;
        }
        // A line sent to the shell is a command starting: nothing more may
        // be edited until bash draws its next prompt.
        if (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter
            || (mods == Qt::ControlModifier && (key->key() == Qt::Key_J || key->key() == Qt::Key_M || key->key() == Qt::Key_O))) {
            m_atPrompt = false;
        }
        if (editSelectedInput(key)) {
            return true;
        }
        if (mods == Qt::ControlModifier && Config::instance()->ctrlCopyPaste()) {
            if (key->key() == Qt::Key_C) {
                // As in Windows Terminal: with text selected, Ctrl+C copies it
                // and clears the selection, so the next Ctrl+C stops the
                // running command.
                const QString text = selectedText(true);
                if (!text.isEmpty()) {
                    QApplication::clipboard()->setText(text, QClipboard::Clipboard);
                    clearSelection();
                    return true;
                }
            } else if (key->key() == Qt::Key_V) {
                paste();
                return true;
            }
        }
    } else if (event->type() == QEvent::MouseButtonRelease) {
        auto *mouse = static_cast<QMouseEvent *>(event);
        if (mouse->button() == Qt::LeftButton && Config::instance()->copyOnSelect()) {
            // The widget finishes the selection in its own release handler,
            // which runs after this filter.
            // Copying on select leaves the selection, so a Ctrl+C after it
            // still copies (and clears it) rather than stopping the command.
            QTimer::singleShot(0, this, [this] {
                copy();
            });
        }
    }
    return QTermWidget::eventFilter(watched, event);
}
