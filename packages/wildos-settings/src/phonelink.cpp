#include "phonelink.h"

#include <QCoreApplication>
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusReply>
#include <QDBusUnixFileDescriptor>
#include <QFile>
#include <QProcess>

#include <unistd.h>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>

namespace
{
const QString Service = QStringLiteral("org.wildos.Link");
const QString Path = QStringLiteral("/org/wildos/Link");
const QString Interface = QStringLiteral("org.wildos.Link");

QVariantMap unwrap(const QVariant &value)
{
    if (value.canConvert<QDBusArgument>()) {
        QVariantMap map;
        value.value<QDBusArgument>() >> map;
        return map;
    }
    return value.toMap();
}

// a{sv} values that are themselves maps (enabled) come back as
// QDBusArgument; QML needs plain maps.
QVariantMap tidy(const QVariantMap &device)
{
    QVariantMap out = device;
    out.insert(QStringLiteral("enabled"), unwrap(device.value(QStringLiteral("enabled"))));
    return out;
}

QString reasonText(const QString &reason)
{
    if (reason == QLatin1String("refused")) {
        return QCoreApplication::translate("PhoneLink", "Pairing was turned down on one of the screens.");
    }
    if (reason == QLatin1String("mismatch")) {
        return QCoreApplication::translate("PhoneLink", "The phone could not prove who it is, so it was not paired. Try again.");
    }
    if (reason == QLatin1String("timeout")) {
        return QCoreApplication::translate("PhoneLink", "No phone answered in two minutes. Try again when your phone is ready.");
    }
    if (reason == QLatin1String("cancelled")) {
        return {};
    }
    return QCoreApplication::translate("PhoneLink", "The connection to the phone dropped before pairing finished. Try again.");
}
}

PhoneLink::PhoneLink(QObject *parent)
    : QObject(parent)
    , m_installed(QFile::exists(QStringLiteral("/usr/libexec/wildos/wildos-link")))
{
}

QDBusInterface *PhoneLink::link()
{
    if (!m_installed) {
        return nullptr;
    }
    if (!m_link) {
        m_link = new QDBusInterface(Service, Path, Interface, QDBusConnection::sessionBus(), this);
        m_link->setTimeout(10000);
    }
    connectSignals();
    return m_link;
}

void PhoneLink::connectSignals()
{
    if (m_signalsConnected) {
        return;
    }
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.connect(Service, Path, Interface, QStringLiteral("DeviceChanged"), this, SLOT(onDeviceChanged(QString, QVariantMap)));
    bus.connect(Service, Path, Interface, QStringLiteral("DeviceRemoved"), this, SLOT(onDeviceRemoved(QString)));
    bus.connect(Service, Path, Interface, QStringLiteral("PairingCode"), this, SLOT(onPairingCode(QString, QString, QString, QString)));
    bus.connect(Service, Path, Interface, QStringLiteral("PairingFinished"), this, SLOT(onPairingFinished(QString, QString, QString)));
    bus.connect(Service, Path, Interface, QStringLiteral("PairingChanged"), this, SLOT(onPairingChanged(bool)));
    m_signalsConnected = true;
}

void PhoneLink::refresh()
{
    QDBusInterface *iface = link();
    if (!iface) {
        return;
    }
    auto *watcher = new QDBusPendingCallWatcher(iface->asyncCall(QStringLiteral("Devices")), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        const QDBusMessage reply = w->reply();
        QVariantList phones;
        if (reply.type() == QDBusMessage::ReplyMessage && !reply.arguments().isEmpty()) {
            const QDBusArgument arg = reply.arguments().first().value<QDBusArgument>();
            arg.beginArray();
            while (!arg.atEnd()) {
                QVariantMap device;
                arg >> device;
                if (device.value(QStringLiteral("type")).toString() == QLatin1String("phone")) {
                    phones.append(tidy(device));
                }
            }
            arg.endArray();
        }
        m_phones = phones;
        m_loaded = true;
        Q_EMIT changed();
    });
}

void PhoneLink::onDeviceChanged(const QString &id, const QVariantMap &device)
{
    if (device.value(QStringLiteral("type")).toString() != QLatin1String("phone")) {
        return;
    }
    const QVariantMap clean = tidy(device);
    for (int i = 0; i < m_phones.size(); ++i) {
        if (m_phones.at(i).toMap().value(QStringLiteral("id")).toString() == id) {
            m_phones[i] = clean;
            Q_EMIT changed();
            return;
        }
    }
    m_phones.prepend(clean);
    Q_EMIT changed();
}

void PhoneLink::onDeviceRemoved(const QString &id)
{
    for (int i = 0; i < m_phones.size(); ++i) {
        if (m_phones.at(i).toMap().value(QStringLiteral("id")).toString() == id) {
            m_phones.removeAt(i);
            Q_EMIT changed();
            return;
        }
    }
}

void PhoneLink::setPairing(const QString &state)
{
    m_pairingState = state;
    Q_EMIT pairingChanged();
}

void PhoneLink::startPairing()
{
    QDBusInterface *iface = link();
    if (!iface) {
        return;
    }
    m_pairingCode.clear();
    m_pairingPeer.clear();
    m_pairingError.clear();
    setPairing(QStringLiteral("waiting"));
    auto *watcher = new QDBusPendingCallWatcher(iface->asyncCall(QStringLiteral("Pair"), QStringLiteral("usb")), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        QDBusPendingReply<QString> reply = *w;
        if (reply.isError()) {
            m_pairingError = tr("Pairing could not start: %1").arg(reply.error().message());
            setPairing(QStringLiteral("failed"));
            return;
        }
        m_pairingId = reply.value();
    });
}

void PhoneLink::confirmPairing(bool accept)
{
    if (m_pairingId.isEmpty() || m_pairingState != QLatin1String("code")) {
        return;
    }
    call(QStringLiteral("ConfirmPairing"), {m_pairingId, accept}, tr("The answer did not reach the phone link."));
    if (accept) {
        setPairing(QStringLiteral("confirming"));
    }
}

void PhoneLink::cancelPairing()
{
    if (m_pairingState.isEmpty()) {
        return;
    }
    if (m_pairingState == QLatin1String("code")) {
        call(QStringLiteral("ConfirmPairing"), {m_pairingId, false}, QString());
    }
    call(QStringLiteral("CancelPairing"), {}, QString());
    m_pairingId.clear();
    setPairing(QString());
}

void PhoneLink::onPairingCode(const QString &pairingId, const QString &code, const QString &peerName, const QString &peerType)
{
    if (peerType != QLatin1String("phone") || (!m_pairingId.isEmpty() && pairingId != m_pairingId)) {
        return;
    }
    m_pairingId = pairingId;
    m_pairingCode = code;
    m_pairingPeer = peerName;
    setPairing(QStringLiteral("code"));
}

void PhoneLink::onPairingFinished(const QString &pairingId, const QString &id, const QString &reason)
{
    if (pairingId != m_pairingId || m_pairingState.isEmpty()) {
        return;
    }
    if (!id.isEmpty()) {
        setPairing(QStringLiteral("done"));
        refresh();
        return;
    }
    m_pairingError = reasonText(reason);
    setPairing(m_pairingError.isEmpty() ? QString() : QStringLiteral("failed"));
}

void PhoneLink::onPairingChanged(bool open)
{
    // Closed without a result, for instance on the two-minute limit, which
    // reports itself through PairingFinished only once a phone had connected.
    if (!open && (m_pairingState == QLatin1String("waiting"))) {
        m_pairingError = reasonText(QStringLiteral("timeout"));
        setPairing(QStringLiteral("failed"));
    }
}

void PhoneLink::unpair(const QString &id)
{
    call(QStringLiteral("Unpair"), {id}, tr("The phone could not be unpaired. Try again."));
}

void PhoneLink::setFeature(const QString &id, const QString &feature, bool on)
{
    call(QStringLiteral("SetFeature"), {id, feature, on}, tr("That setting could not be changed. Try again."));
}

void PhoneLink::ring(const QString &id)
{
    call(QStringLiteral("Send"), {id, QStringLiteral("kdeconnect.findmyphone.request"), QStringLiteral("{}")},
         tr("Your phone is not connected, so it could not ring."));
}

void PhoneLink::sendFiles(const QString &id, const QList<QUrl> &urls)
{
    QDBusInterface *iface = link();
    if (!iface) {
        return;
    }
    int failures = 0;
    for (const QUrl &url : urls) {
        QFile file(url.toLocalFile());
        if (!url.isLocalFile() || !QFileInfo(file).isFile() || !file.open(QIODevice::ReadOnly)) {
            ++failures;
            continue;
        }
        const QString body = QString::fromUtf8(
            QJsonDocument(QJsonObject{{QStringLiteral("filename"), QFileInfo(file).fileName()}}).toJson(QJsonDocument::Compact));
        // The service takes its own copy of the descriptor before the
        // call returns, so the file can close here.
        const QDBusMessage reply = iface->call(QStringLiteral("SendPayload"), id, QStringLiteral("kdeconnect.share.request"), body,
                                               QVariant::fromValue(QDBusUnixFileDescriptor(file.handle())), qint64(file.size()));
        if (reply.type() != QDBusMessage::ReplyMessage) {
            ++failures;
        }
    }
    if (failures > 0) {
        Q_EMIT failed(failures == urls.size() ? tr("The files did not go. Check your phone is in reach with Files and photos on.")
                                              : tr("Some files did not go. Check your phone is in reach and send those again."));
    }
}

bool PhoneLink::approver(const QString &id) const
{
    return QFile::exists(QStringLiteral("/etc/wildos/link-approvers/%1/%2.pub").arg(::getuid()).arg(id));
}

void PhoneLink::setApprover(const QString &id, bool on)
{
    QString key;
    for (const QVariant &value : std::as_const(m_phones)) {
        const QVariantMap phone = value.toMap();
        if (phone.value(QStringLiteral("id")).toString() == id) {
            key = phone.value(QStringLiteral("identityKey")).toString();
        }
    }
    if (on && key.isEmpty()) {
        Q_EMIT approverChanged();
        return;
    }
    auto *process = new QProcess(this);
    const QStringList args = on ? QStringList{QStringLiteral("/usr/libexec/wildos/wildos-link-approvers-add"), id, key}
                                : QStringList{QStringLiteral("/usr/libexec/wildos/wildos-link-approvers-remove"), id};
    connect(process, &QProcess::finished, this, [this, process, id, on] {
        process->deleteLater();
        // The phone answers approval requests only with approve switched on
        // there too.
        if (approver(id) == on) {
            setFeature(id, QStringLiteral("approve"), on);
        }
        Q_EMIT approverChanged();
    });
    process->start(QStringLiteral("pkexec"), args);
}

bool PhoneLink::enabled(const QString &id, const QString &feature) const
{
    for (const QVariant &value : m_phones) {
        const QVariantMap phone = value.toMap();
        if (phone.value(QStringLiteral("id")).toString() == id) {
            return phone.value(QStringLiteral("enabled")).toMap().value(feature).toBool();
        }
    }
    return false;
}

void PhoneLink::call(const QString &method, const QVariantList &args, const QString &failure)
{
    QDBusInterface *iface = link();
    if (!iface) {
        return;
    }
    auto *watcher = new QDBusPendingCallWatcher(iface->asyncCallWithArgumentList(method, args), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, failure](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        QDBusPendingReply<> reply = *w;
        if (reply.isError() && !failure.isEmpty()) {
            Q_EMIT failed(failure);
        }
    });
}
