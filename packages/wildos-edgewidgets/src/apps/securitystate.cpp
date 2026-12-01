#include "securitystate.h"

#include <QFileInfo>
#include <QProcess>

namespace
{
const QString statusTool = QStringLiteral("/usr/libexec/wildos/security-status");
}

SecurityState::SecurityState(QObject *parent)
    : QObject(parent)
{
    // The chip's interval: most of this rarely changes, but a minute keeps
    // it honest after a service stops or updates arrive.
    m_timer.setInterval(60000);
    connect(&m_timer, &QTimer::timeout, this, &SecurityState::refresh);
    m_recheck.setSingleShot(true);
    m_recheck.setInterval(10000);
    connect(&m_recheck, &QTimer::timeout, this, &SecurityState::refresh);
}

bool SecurityState::available() const
{
    return QFileInfo(statusTool).isExecutable();
}

void SecurityState::setActive(bool active)
{
    if (active == m_active) {
        return;
    }
    m_active = active;
    Q_EMIT activeChanged();
    if (active) {
        refresh();
        m_timer.start();
    } else {
        m_timer.stop();
        m_recheck.stop();
    }
}

void SecurityState::refresh()
{
    if (m_process || !available()) {
        return;
    }
    m_process = new QProcess(this);
    connect(m_process, &QProcess::finished, this, [this] {
        const QByteArray output = m_process->readAllStandardOutput();
        m_process->deleteLater();
        m_process = nullptr;
        receive(output);
    });
    connect(m_process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            m_process->deleteLater();
            m_process = nullptr;
        }
    });
    m_process->start(statusTool, {});
}

void SecurityState::receive(const QByteArray &output)
{
    QVariantMap next;
    const QList<QByteArray> lines = output.split('\n');
    for (const QByteArray &line : lines) {
        const int at = line.indexOf('=');
        if (at > 0) {
            next.insert(QString::fromUtf8(line.left(at)).trimmed(), QString::fromUtf8(line.mid(at + 1)).trimmed());
        }
    }
    if (next.isEmpty()) {
        return;
    }
    // A new warning has to be seen twice in a row, as on the chip, so a
    // service a few seconds late at sign-in never flashes a warning.
    if (checked() && warningsIn(next).size() > warnings().size() && !m_warningSeenOnce) {
        m_warningSeenOnce = true;
        m_recheck.start();
        return;
    }
    m_warningSeenOnce = false;
    m_status = next;
    Q_EMIT statusChanged();
}

QStringList SecurityState::warningsIn(const QVariantMap &s)
{
    const QStringList ignored = s.value(QStringLiteral("ignored")).toString().split(QLatin1Char(','), Qt::SkipEmptyParts);
    const auto off = [&](const QString &key) {
        return s.value(key).toString() == QLatin1String("off") && !ignored.contains(key);
    };
    QStringList list;
    // Never ignorable: the chip stays amber until the firewall is back.
    if (s.value(QStringLiteral("firewall")).toString() == QLatin1String("off")) {
        list << QStringLiteral("firewall");
    }
    if (off(QStringLiteral("encryption"))) {
        list << QStringLiteral("encryption");
    }
    if (s.value(QStringLiteral("updates")).toString() == QLatin1String("waiting")) {
        list << QStringLiteral("updates");
    }
    for (const QString &key : {QStringLiteral("apps"), QStringLiteral("devices"), QStringLiteral("secureboot")}) {
        if (off(key)) {
            list << key;
        }
    }
    return list;
}
