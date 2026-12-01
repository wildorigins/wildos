#pragma once

#include <QObject>

class QProcess;
class Service;

// Instant hotspot: the computer asks the phone to share its connection
// (wildos.hotspot.request {enable}), the phone turns its hotspot on and
// answers once with wildos.hotspot.state {enabled, ssid, password,
// security}, and the computer joins it through NetworkManager with an
// in-memory profile that never joins by itself (see join()).
class Hotspot : public QObject
{
    Q_OBJECT

public:
    explicit Hotspot(Service *service);

    // From org.wildos.Link's Send with wildos.hotspot.request: remembers
    // that the next state packet from that phone is one this side asked for.
    void requested(const QString &deviceId) { m_asked = deviceId; }

private:
    void onPacket(const QString &type, const QString &deviceId, const QString &body);
    void join(const QString &deviceId, const QString &ssid, const QString &password, const QString &security);

    Service *m_service;
    QString m_asked;
    QProcess *m_nmcli = nullptr;
};
