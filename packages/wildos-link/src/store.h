#pragma once

#include "crypto.h"

#include <QHash>
#include <QMap>
#include <QObject>
#include <QStringList>

// One paired device as kept between runs. The pair secret is kept in the
// secret store with the identity key, never in the device file.
struct DeviceRecord {
    QString id;
    QString name;
    QString type;
    QByteArray identityKey;
    QByteArray pairSecret;
    QString address;
    // Everywhere it last said it can be reached, best first.
    QStringList addresses;
    // It has Ganger, as it last said. A phone says so with its switch.
    bool ganger = false;
    QMap<QString, bool> enabled;
    qint64 lastSeen = 0;
    // A PC's own word for what it is, "laptop" or "desktop", once it has
    // connected; empty for a phone.
    QString formFactor;
};

// This device's identity key and the paired devices. Secrets (the identity
// key, each pair secret) are files only their owner can read, beside
// devices.json. Keys an older version kept in the system secret store are
// moved out of it the first time they are read.
class Store : public QObject
{
    Q_OBJECT

public:
    // useKeychain false never looks in the secret store (wildos-link-peer).
    explicit Store(const QString &directory, bool useKeychain = true, QObject *parent = nullptr);

    // This is a phone, where a few features wait for its own switch. Before
    // load().
    void setPhone(bool phone) { m_phone = phone; }

    // Loads or makes the identity key, then the paired devices.
    bool load();

    EVP_PKEY *identity() const { return m_identity.get(); }
    QByteArray identityPublic() const;
    QString deviceId() const;

    QList<DeviceRecord> devices() const { return m_devices.values(); }
    const DeviceRecord *device(const QString &id) const;
    // The device whose identity key this is, for a TLS peer.
    const DeviceRecord *deviceByKey(const QByteArray &identityKey) const;

    void add(const DeviceRecord &record);
    void remove(const QString &id);
    void setEnabled(const QString &id, const QString &feature, bool on);
    void setAddress(const QString &id, const QString &address);
    void setAddresses(const QString &id, const QStringList &addresses);
    void setGanger(const QString &id, bool ganger);
    void setLastSeen(const QString &id, qint64 when);
    void setFormFactor(const QString &id, const QString &formFactor);

    // Every feature module and its default. With a phone everything is on
    // except the camera (phone as webcam), as drawn on the canvas. With
    // another PC only what two PCs share is on: the clipboard, files,
    // presence, mirrored folders (sync) and Ganger; notifications and the
    // texts of a phone linked here (messages) start off.
    static const QStringList &features();
    static bool defaultEnabled(const QString &feature, const QString &peerType = QStringLiteral("phone"));

private:
    bool startsOn(const QString &feature, const QString &peerType) const;
    QByteArray readSecret(const QString &key) const;
    bool writeSecret(const QString &key, const QByteArray &value) const;
    void deleteSecret(const QString &key) const;
    void saveDevices() const;

    QString m_directory;
    bool m_useKeychain;
    bool m_phone = false;
    Crypto::Key m_identity;
    QHash<QString, DeviceRecord> m_devices;
};
