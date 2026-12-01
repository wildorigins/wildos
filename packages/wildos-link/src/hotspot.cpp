#include "hotspot.h"

#include "packet.h"
#include "service.h"

#include <QDateTime>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QProcess>
#include <QStandardPaths>

#include <functional>
#include <memory>

namespace
{
const QString Server = QStringLiteral("org.freedesktop.Notifications");
const QString ServerPath = QStringLiteral("/org/freedesktop/Notifications");
}

Hotspot::Hotspot(Service *service)
    : QObject(service)
    , m_service(service)
{
    connect(service, &Service::PacketReceived, this, [this](const QString &type, const QString &id, const QString &body) {
        onPacket(type, id, body);
    });
    service->addSendObserver([this](const QString &deviceId, const Packet &packet) {
        if (packet.type == QLatin1String("wildos.hotspot.request") && packet.body.value(QStringLiteral("enable")).toBool()) {
            requested(deviceId);
        }
    });
}

void Hotspot::onPacket(const QString &type, const QString &deviceId, const QString &body)
{
    if (type != QLatin1String("wildos.hotspot.state")) {
        return;
    }
    const QJsonObject state = QJsonDocument::fromJson(body.toUtf8()).object();
    // Only an answer to this computer's own request is joined; a phone
    // cannot make the computer change networks by itself.
    if (deviceId != m_asked || !state.value(QStringLiteral("enabled")).toBool()) {
        return;
    }
    m_asked.clear();
    const QString ssid = state.value(QStringLiteral("ssid")).toString().left(32);
    if (ssid.isEmpty()) {
        return;
    }
    join(deviceId, ssid, state.value(QStringLiteral("password")).toString().left(63), state.value(QStringLiteral("security")).toString());
}

void Hotspot::join(const QString &deviceId, const QString &ssid, const QString &password, const QString &security)
{
    if (m_nmcli && m_nmcli->state() != QProcess::NotRunning) {
        return;
    }
    const DeviceRecord *device = m_service->store()->device(deviceId);
    const QString name = device ? device->name : tr("Your phone");
    // An in-memory profile (save no) that never joins by itself, so the
    // computer only uses the phone's data when asked to, and nothing about
    // it outlives a restart. The password is marked not-saved and handed
    // to NetworkManager for this one connection through a file only this
    // account can read, deleted at once: never on a command line, where
    // any program could see it.
    const bool secured = !password.isEmpty() && security != QLatin1String("open");
    const QString profile = QStringLiteral("wildos-hotspot-") + deviceId.left(8);
    QStringList add{QStringLiteral("connection"), QStringLiteral("add"), QStringLiteral("save"), QStringLiteral("no"),
                    QStringLiteral("type"), QStringLiteral("wifi"), QStringLiteral("con-name"), profile,
                    QStringLiteral("ifname"), QStringLiteral("*"), QStringLiteral("ssid"), ssid,
                    QStringLiteral("connection.autoconnect"), QStringLiteral("no")};
    if (secured) {
        add << QStringLiteral("wifi-sec.key-mgmt") << (security == QLatin1String("sae") ? QStringLiteral("sae") : QStringLiteral("wpa-psk"))
            << QStringLiteral("wifi-sec.psk-flags") << QStringLiteral("2");
    }
    QString secrets;
    if (secured) {
        secrets = QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation) + QStringLiteral("/wildos-hotspot-") + deviceId.left(8);
        QFile file(secrets);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            return;
        }
        file.setPermissions(QFile::ReadOwner | QFile::WriteOwner);
        file.write("802-11-wireless-security.psk:" + password.toUtf8() + QByteArrayLiteral("\n"));
    }
    QStringList up{QStringLiteral("--wait"), QStringLiteral("30"), QStringLiteral("connection"), QStringLiteral("up"), QStringLiteral("id"), profile};
    if (secured) {
        up << QStringLiteral("passwd-file") << secrets;
    }
    if (!m_nmcli) {
        m_nmcli = new QProcess(this);
    }
    m_nmcli->disconnect(this);
    // Any earlier profile for this phone goes first, then add, then up.
    auto steps = std::make_shared<QList<QStringList>>(QList<QStringList>{
        {QStringLiteral("connection"), QStringLiteral("delete"), QStringLiteral("id"), profile}, add, up});
    connect(m_nmcli, &QProcess::finished, this, [this, name, steps, secrets](int code) {
        // The delete may find nothing to delete; the other steps must work.
        const bool lastStep = steps->isEmpty();
        const bool deleting = steps->size() == 2;
        if (!lastStep && (code == 0 || deleting)) {
            m_nmcli->start(QStringLiteral("nmcli"), steps->takeFirst());
            return;
        }
        if (!secrets.isEmpty()) {
            QFile::remove(secrets);
        }
        m_nmcli->disconnect(this);
        QDBusInterface server(Server, ServerPath, Server);
        server.call(QDBus::NoBlock, QStringLiteral("Notify"), tr("Phone"), 0u, QStringLiteral("phone"),
                    code == 0 ? tr("Connected through %1").arg(name) : tr("Could not connect through %1").arg(name),
                    code == 0 ? QString() : tr("Check the phone's hotspot is on, then try again."), QStringList(),
                    QVariantMap{{QStringLiteral("desktop-entry"), QStringLiteral("org.wildos.Settings")}}, -1);
    });
    m_nmcli->start(QStringLiteral("nmcli"), steps->takeFirst());
}
