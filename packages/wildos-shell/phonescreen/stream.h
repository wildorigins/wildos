#pragma once

#include <QByteArray>
#include <QJsonObject>
#include <QMutex>
#include <QThread>
#include <QVideoFrame>

// One showing of a phone's screen: reads the daemon's stream and decodes it
// on a thread of its own. What it sends is described in wildos-link's
// src/livescreen.h. Signals come from that thread.
class Stream : public QThread
{
    Q_OBJECT

public:
    // Takes the descriptor.
    explicit Stream(int fd, QObject *parent = nullptr);
    ~Stream() override;

    void tell(const QString &type, const QJsonObject &body = {});
    void end();
    // The newest picture, once.
    QVideoFrame take();

Q_SIGNALS:
    void shape(int width, int height, int rotation);
    void picture();
    void black(bool on);

protected:
    void run() override;

private:
    bool read(char *to, qint64 size);

    const int m_fd;
    QMutex m_lock;
    QMutex m_writing;
    QVideoFrame m_latest;
};
