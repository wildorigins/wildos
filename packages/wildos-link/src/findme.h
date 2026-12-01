#pragma once

#include <QObject>

class QProcess;
class QTimer;
class Service;

// The phone asking where this computer is (kdeconnect.findmyphone.request,
// the same packet either way round): the bell rings out loud, again and
// again, with a notification to stop it, for at most a minute.
class FindMe : public QObject
{
    Q_OBJECT

public:
    explicit FindMe(Service *service);

private Q_SLOTS:
    void onActionInvoked(uint id, const QString &key);
    void onClosed(uint id, uint reason);

private:
    void start(const QString &deviceId);
    void stop();
    void ringOnce();

    Service *m_service;
    QProcess *m_player = nullptr;
    QTimer *m_limit;
    uint m_notification = 0;
    bool m_ringing = false;
};
