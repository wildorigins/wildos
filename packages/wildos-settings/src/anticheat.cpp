#include "anticheat.h"

#include <QClipboard>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QHash>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QRandomGenerator>
#include <QSaveFile>
#include <QStandardPaths>

namespace
{
const QString checker = QStringLiteral("/usr/libexec/wildos/anticheat-check");
const QString helper = QStringLiteral("/usr/libexec/wildos/settings-anticheat");
// Named as Settings' own launcher, so the desktop starts it as Settings and
// a password prompt it raises says it comes from Settings.
const QString autostartName = QStringLiteral("org.wildos.settings.desktop");

QString stateFile()
{
    QString base = qEnvironmentVariable("XDG_STATE_HOME");
    if (base.isEmpty()) {
        base = QDir::homePath() + QStringLiteral("/.local/state");
    }
    return base + QStringLiteral("/wildos-settings/anticheat.json");
}

QString autostartFile()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + QStringLiteral("/autostart/") + autostartName;
}

QString bootId()
{
    QFile file(QStringLiteral("/proc/sys/kernel/random/boot_id"));
    return file.open(QIODevice::ReadOnly) ? QString::fromLatin1(file.readAll()).trimmed() : QString();
}

// The drivers the key has to cover: every one dkms built for the running
// kernel, loaded or not. With Secure Boot on, one that is not signed is
// exactly the one that never loads (NVIDIA's, a Wi-Fi driver), and one
// loaded only on demand (VirtualBox's) needs the signature just the same.
QVariantList signable(const QVariantMap &found)
{
    return found.value(QStringLiteral("built")).toList();
}

QString signingState(const QVariantMap &found)
{
    return found.value(QStringLiteral("signing")).toMap().value(QStringLiteral("state")).toString();
}
}

AntiCheat::AntiCheat(QObject *parent)
    : QObject(parent)
{
}

AntiCheat::~AntiCheat()
{
    // A rebuild under way carries on when Settings closes: an unbuilt
    // driver left halfway is worse than one signed while nobody watches.
    if (m_helper) {
        m_helper->disconnect(this);
        m_helper->setParent(nullptr);
        m_helper = nullptr;
    }
}

void AntiCheat::refresh()
{
    if (m_check) {
        return;
    }
    m_check = new QProcess(this);
    connect(m_check, &QProcess::finished, this, [this](int exitCode) {
        const QByteArray out = m_check->readAllStandardOutput();
        m_check->deleteLater();
        m_check = nullptr;
        const QJsonDocument json = QJsonDocument::fromJson(out);
        if (exitCode == 0 && json.isObject()) {
            m_found = json.object().toVariantMap();
            m_loaded = true;
            settle();
        }
        Q_EMIT changed();
    });
    m_check->start(QStringLiteral("python3"), {QStringLiteral("-I"), checker});
    Q_EMIT changed();
}

bool AntiCheat::needsSigning() const
{
    const QVariantList drivers = signable(m_found);
    if (drivers.isEmpty()) {
        return false;
    }
    return signingState(m_found) != QLatin1String("enrolled") || unsignedBuilt() > 0;
}

bool AntiCheat::nvidiaUnsigned() const
{
    return needsSigning() && m_found.value(QStringLiteral("nvidia")).toBool();
}

int AntiCheat::unsignedBuilt() const
{
    int count = 0;
    for (const QVariant &driver : signable(m_found)) {
        if (!driver.toMap().value(QStringLiteral("covered")).toBool()) {
            ++count;
        }
    }
    return count;
}

// Only for this PC's own key: a key dkms made for itself is replaced by
// that one rather than approved, so signing starts from the first step.
bool AntiCheat::signedNotApproved() const
{
    const bool ownKey = m_found.value(QStringLiteral("signing")).toMap().value(QStringLiteral("wildos")).toBool();
    return ownKey && !signable(m_found).isEmpty() && unsignedBuilt() == 0 && signingState(m_found) != QLatin1String("enrolled");
}

int AntiCheat::fixCount() const
{
    return otherFixes() + (startupDue() ? 1 : 0);
}

// The start-up line comes last, once everything else passes: its lockdown
// is only written while Secure Boot is on, and the drivers have to be
// signed before lockdown is forced.
bool AntiCheat::startupDue() const
{
    return m_loaded && m_found.contains(QStringLiteral("startup"))
        && m_found.value(QStringLiteral("startup")).toString() != QLatin1String("on") && otherFixes() == 0;
}

int AntiCheat::otherFixes() const
{
    if (!m_loaded) {
        return 0;
    }
    int count = 0;
    count += m_found.value(QStringLiteral("secure_boot")).toString() != QLatin1String("on");
    count += m_found.value(QStringLiteral("tpm")).toString() != QLatin1String("on");
    count += m_found.value(QStringLiteral("iommu")).toString() != QLatin1String("on");
    count += needsSigning() || !m_found.value(QStringLiteral("unsigned")).toList().isEmpty();
    count += m_found.contains(QStringLiteral("ptrace"))
        && m_found.value(QStringLiteral("ptrace")).toString() != QLatin1String("on");
    // Checks from before the service was one leave it out.
    count += m_found.contains(QStringLiteral("service"))
        && m_found.value(QStringLiteral("service")).toString() != QLatin1String("installed");
    // Lockdown follows Secure Boot; on its own it only counts when Secure
    // Boot is on and the start-up line turned it off.
    count += m_found.value(QStringLiteral("secure_boot")).toString() == QLatin1String("on")
        && m_found.value(QStringLiteral("lockdown")).toString() != QLatin1String("on");
    return count;
}

QString AntiCheat::state() const
{
    if (!m_loaded) {
        return QStringLiteral("checking");
    }
    if (m_found.value(QStringLiteral("tpm")).toString() == QLatin1String("missing")
        || m_found.value(QStringLiteral("iommu")).toString() == QLatin1String("missing")) {
        return QStringLiteral("cant");
    }
    if (m_found.value(QStringLiteral("secure_boot")).toString() == QLatin1String("legacy")) {
        return QStringLiteral("legacy");
    }
    if (signedNotApproved() && (!m_code.isEmpty() || signingState(m_found) == QLatin1String("pending"))) {
        return QStringLiteral("waiting");
    }
    return fixCount() == 0 ? QStringLiteral("ready") : QStringLiteral("needs");
}

// What the last restart did with a key queued from here. The request itself
// (MokNew) is root's to read, so Settings goes by its own note: queued in
// this start-up means still waiting; after a restart the key is either in
// the firmware's list or the blue screen went by, which deletes the request
// either way. The code is forgotten as soon as that is known, as the page
// promised.
void AntiCheat::settle()
{
    QFile file(stateFile());
    QVariantMap saved;
    if (file.open(QIODevice::ReadOnly)) {
        saved = QJsonDocument::fromJson(file.readAll()).object().toVariantMap();
    }
    const QString queued = saved.value(QStringLiteral("code")).toString();
    m_code.clear();
    if (queued.isEmpty()) {
        return;
    }
    const bool enrolled = signingState(m_found) == QLatin1String("enrolled");
    if (!enrolled && saved.value(QStringLiteral("code_boot")).toString() == bootId()) {
        m_code = queued;
        return;
    }
    if (enrolled) {
        m_approved = true;
    } else {
        m_skipped = true;
    }
    saved.remove(QStringLiteral("code"));
    saved.remove(QStringLiteral("code_boot"));
    writeState(saved);
}

void AntiCheat::writeState(const QVariantMap &state) const
{
    const QString path = stateFile();
    QDir().mkpath(QFileInfo(path).path());
    if (state.isEmpty()) {
        QFile::remove(path);
        return;
    }
    QSaveFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
        file.write(QJsonDocument(QJsonObject::fromVariantMap(state)).toJson(QJsonDocument::Compact));
        file.commit();
    }
}

QString AntiCheat::newCode() const
{
    QString code;
    for (int i = 0; i < 8; ++i) {
        code += QChar(u'0' + QRandomGenerator::system()->bounded(10));
    }
    return code;
}

void AntiCheat::sign()
{
    runHelper(QStringLiteral("sign"), {});
}

void AntiCheat::allowWatching()
{
    runHelper(QStringLiteral("ptrace"), {});
}

void AntiCheat::installService()
{
    runHelper(QStringLiteral("service"), {});
}

void AntiCheat::setUpStartup()
{
    runHelper(QStringLiteral("startup"), {});
}

void AntiCheat::enrol(const QString &code)
{
    runHelper(QStringLiteral("enrol"), code.toLatin1() + '\n');
}

void AntiCheat::runHelper(const QString &what, const QByteArray &input)
{
    if (m_helper) {
        return;
    }
    m_error.clear();
    m_step = tr("Waiting for your password");
    m_helper = new QProcess(this);
    connect(m_helper, &QProcess::readyReadStandardOutput, this, [this] {
        static const QHash<QString, const char *> steps{
            {QStringLiteral("key"), QT_TR_NOOP("Making a key for this PC")},
            {QStringLiteral("nvidia"), QT_TR_NOOP("Signing the NVIDIA driver. This takes a few minutes.")},
            {QStringLiteral("driver"), QT_TR_NOOP("Signing the drivers built on this PC")},
            {QStringLiteral("startup"), QT_TR_NOOP("Updating the start-up files")},
            {QStringLiteral("enrol"), QT_TR_NOOP("Asking the firmware to trust the key")},
            {QStringLiteral("grub"), QT_TR_NOOP("Updating the start-up settings")},
            {QStringLiteral("service"), QT_TR_NOOP("Installing Easy Anti-Cheat from Epic")},
            {QStringLiteral("ptrace"), QT_TR_NOOP("Updating the start-up files. This takes a minute or two.")},
        };
        while (m_helper->canReadLine()) {
            const QString line = QString::fromUtf8(m_helper->readLine()).trimmed();
            if (line.startsWith(QLatin1String("step ")) && steps.contains(line.mid(5))) {
                m_step = tr(steps.value(line.mid(5)));
                Q_EMIT changed();
            }
        }
    });
    connect(m_helper, &QProcess::finished, this, [this, what, input](int exitCode) {
        m_helper->deleteLater();
        m_helper = nullptr;
        m_step.clear();
        if (exitCode == 126 || exitCode == 127) {
            m_error = tr("Nothing was changed because the password was not given.");
        } else if (exitCode == 3) {
            m_error = tr("A driver did not build again with the new key. The ones that did are signed; try again, or see /var/log/wildos/anticheat.log.");
        } else if (exitCode != 0 && what == QLatin1String("ptrace")) {
            m_error = tr("The setting could not be changed. See /var/log/wildos/anticheat.log.");
        } else if (exitCode == 6 && what == QLatin1String("service")) {
            m_error = tr("Easy Anti-Cheat could not be downloaded from Epic. Check the internet connection and try again.");
        } else if (exitCode != 0 && what == QLatin1String("service")) {
            m_error = tr("Easy Anti-Cheat could not be installed. See /var/log/wildos/anticheat.log.");
        } else if (exitCode != 0 && what == QLatin1String("startup")) {
            m_error = tr("The start-up settings could not be changed. See /var/log/wildos/anticheat.log.");
        } else if (exitCode != 0 && what == QLatin1String("enrol")) {
            m_error = tr("The firmware could not be asked to trust the key. Try again after a restart.");
        } else if (exitCode != 0) {
            m_error = tr("The drivers could not be signed. See /var/log/wildos/anticheat.log.");
        }
        if (exitCode == 0 && what == QLatin1String("enrol")) {
            const QString code = QString::fromLatin1(input).trimmed();
            QFile file(stateFile());
            QVariantMap saved;
            if (file.open(QIODevice::ReadOnly)) {
                saved = QJsonDocument::fromJson(file.readAll()).object().toVariantMap();
                file.close();
            }
            saved.insert(QStringLiteral("code"), code);
            saved.insert(QStringLiteral("code_boot"), bootId());
            writeState(saved);
            m_skipped = false;
            m_approved = false;
            // Back to this page after the restart, to say how it went.
            resumeAfterRestart(QString());
        }
        Q_EMIT finished(what, exitCode == 0);
        Q_EMIT changed();
        refresh();
    });
    m_helper->start(QStringLiteral("pkexec"), {helper, what});
    if (!input.isEmpty()) {
        m_helper->write(input);
    }
    m_helper->closeWriteChannel();
    Q_EMIT changed();
}

void AntiCheat::resumeAfterRestart(const QString &view)
{
    QFile file(stateFile());
    QVariantMap saved;
    if (file.open(QIODevice::ReadOnly)) {
        saved = QJsonDocument::fromJson(file.readAll()).object().toVariantMap();
        file.close();
    }
    saved.insert(QStringLiteral("resume"), view);
    saved.insert(QStringLiteral("resume_boot"), bootId());
    writeState(saved);

    // Started once at the next sign-in, then removed by takeResume().
    const QString path = autostartFile();
    QDir().mkpath(QFileInfo(path).path());
    QSaveFile desktop(path);
    if (desktop.open(QIODevice::WriteOnly)) {
        desktop.write("[Desktop Entry]\n"
                      "Type=Application\n"
                      "Name=Settings\n"
                      "Exec=wildos-settings --page anticheat\n"
                      "NoDisplay=true\n"
                      "X-KDE-autostart-phase=2\n");
        desktop.commit();
    }
}

void AntiCheat::cancelResume()
{
    QFile file(stateFile());
    QVariantMap saved;
    if (file.open(QIODevice::ReadOnly)) {
        saved = QJsonDocument::fromJson(file.readAll()).object().toVariantMap();
        file.close();
    }
    saved.remove(QStringLiteral("resume"));
    saved.remove(QStringLiteral("resume_boot"));
    writeState(saved);
    QFile::remove(autostartFile());
}

QString AntiCheat::takeResume()
{
    QFile file(stateFile());
    QVariantMap saved;
    if (file.open(QIODevice::ReadOnly)) {
        saved = QJsonDocument::fromJson(file.readAll()).object().toVariantMap();
        file.close();
    }
    // Only once the restart has happened: opened before it, the page is
    // just the page, and the restart still has to bring it back.
    if (!saved.contains(QStringLiteral("resume")) || saved.value(QStringLiteral("resume_boot")).toString() == bootId()) {
        return {};
    }
    const QString view = saved.value(QStringLiteral("resume")).toString();
    cancelResume();
    return view;
}

void AntiCheat::dismissResult()
{
    m_approved = false;
    m_skipped = false;
    Q_EMIT changed();
}

void AntiCheat::copy(const QString &text) const
{
    QGuiApplication::clipboard()->setText(text);
}
