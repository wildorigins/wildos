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
    QMap<QString, bool> enabled;
    qint64 lastSeen = 0;
};

// This device's identity key and the paired devices. Secrets (the identity
// key, each pair secret) go to the system secret store through QtKeychain;
// where there is none (Wild OS Mobile's system service) they go to files
// only root can read. Everything else is devices.json beside them.
class Store : public QObject
{
    Q_OBJECT

public:
    // useKeychain false keeps every secret in the directory (wildos-link-peer).
    explicit Store(const QString &directory, bool useKeychain = true, QObject *parent = nullptr);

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
    void setLastSeen(const QString &id, qint64 when);

    // Every feature module and its default: on, except the camera
    // (phone as webcam), as drawn on the canvas.
    static const QStringList &features();
    static bool defaultEnabled(const QString &feature);

private:
    QByteArray readSecret(const QString &key) const;
    bool writeSecret(const QString &key, const QByteArray &value) const;
    void deleteSecret(const QString &key) const;
    void saveDevices() const;

    QString m_directory;
    bool m_useKeychain;
    Crypto::Key m_identity;
    QHash<QString, DeviceRecord> m_devices;
};
