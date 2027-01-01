#pragma once

#include <QElapsedTimer>
#include <QObject>
#include <QStringList>
#include <QTimer>

// Lookups go to the DNS provider over TLS on a port of its own (853), and
// never in plain text. Some networks, offices and schools mostly, let that
// port nowhere, and then no website would open. The same provider answers
// the same lookups over HTTPS, which looks like any website and gets
// through. systemd-resolved can't ask that way, so there wildos-dns does:
// it listens on this computer only, and runs only while a network needs it.
//
// Quad9 not answering at all, on either road, leaves a computer with no
// internet. On networks Wild OS looks after, Cloudflare then answers over
// HTTPS until Quad9 is back. A network whose provider somebody picked stays
// with that one.
class DnsRoad : public QObject
{
    Q_OBJECT

public:
    explicit DnsRoad(QObject *parent = nullptr);

public Q_SLOTS:
    void look();

private Q_SLOTS:
    void managerChanged(const QString &interface, const QVariantMap &changed, const QStringList &invalidated);

private:
    void tryDirect();
    void listen();
    void tryWeb(const QString &provider);
    bool takeWeb(const QString &provider);
    void putBack();
    void failed();
    QString backup() const;
    void giveBack();

    QString m_network;
    QString m_device;
    QString m_uuid;
    QString m_provider;
    QString m_server;
    QString m_serverName;
    // Every address the network's profile names, for putting them back.
    QStringList m_servers;
    // Who answers over HTTPS now, empty while the usual road is open.
    QString m_web;
    int m_tries = 0;
    int m_round = 0;
    QTimer m_soon;
    QTimer m_changed;
    QTimer m_again;
    // Notices lookups that hang, long before m_again comes round.
    QTimer m_listen;
    int m_hanging = 0;
    bool m_refused = false;
    quint64 m_asked = 0;
    quint64 m_cached = 0;
    QElapsedTimer m_looked;
};
