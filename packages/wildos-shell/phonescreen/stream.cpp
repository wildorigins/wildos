#include "stream.h"

#include "decoder.h"

#include <QDateTime>
#include <QJsonDocument>
#include <QtEndian>

#include <cerrno>
#include <sys/socket.h>
#include <unistd.h>

namespace
{
constexpr quint32 Most = 16 * 1024 * 1024;
enum Kind : quint8 { Shape = 1, Setup = 2, Picture = 3 };
}

Stream::Stream(int fd, QObject *parent)
    : QThread(parent)
    , m_fd(fd)
{
}

Stream::~Stream()
{
    end();
    wait();
    ::close(m_fd);
}

void Stream::end()
{
    // Wakes the reading thread.
    ::shutdown(m_fd, SHUT_RDWR);
}

QVideoFrame Stream::take()
{
    const QMutexLocker lock(&m_lock);
    return std::exchange(m_latest, {});
}

void Stream::tell(const QString &type, const QJsonObject &body)
{
    const QByteArray line = QJsonDocument(QJsonObject{{QStringLiteral("id"), QDateTime::currentMSecsSinceEpoch()},
                                                      {QStringLiteral("type"), type},
                                                      {QStringLiteral("body"), body}})
                                .toJson(QJsonDocument::Compact)
        + '\n';
    const QMutexLocker lock(&m_writing);
    for (qsizetype sent = 0; sent < line.size();) {
        const ssize_t now = ::send(m_fd, line.constData() + sent, size_t(line.size() - sent), MSG_NOSIGNAL | MSG_DONTWAIT);
        if (now < 0 && errno == EINTR) {
            continue;
        }
        if (now < 0) {
            // Half a line would spoil the rest, and a phone that reads
            // nothing is gone.
            end();
            return;
        }
        sent += now;
    }
}

bool Stream::read(char *to, qint64 size)
{
    while (size > 0) {
        const ssize_t got = ::recv(m_fd, to, size_t(size), 0);
        if (got < 0 && errno == EINTR) {
            continue;
        }
        if (got <= 0) {
            return false;
        }
        to += got;
        size -= got;
    }
    return true;
}

void Stream::run()
{
    Decoder decoder;
    QString how;
    bool dark = false;
    bool lost = false;
    char head[5];
    while (read(head, sizeof(head))) {
        const auto size = qFromBigEndian<quint32>(head);
        if (size > Most) {
            break;
        }
        QByteArray body(size, Qt::Uninitialized);
        if (!read(body.data(), body.size())) {
            break;
        }
        const auto kind = quint8(head[4]);
        if (kind == Shape) {
            const QJsonObject said = QJsonDocument::fromJson(body).object();
            Q_EMIT shape(said.value(QStringLiteral("width")).toInt(), said.value(QStringLiteral("height")).toInt(),
                         said.value(QStringLiteral("rotation")).toInt());
            continue;
        }
        if ((kind != Setup && kind != Picture) || body.size() < 9) {
            continue;
        }
        const bool whole = body.at(0) & 1;
        const QByteArray data = body.sliced(9);
        if (kind == Setup) {
            decoder.setUp(data);
            continue;
        }
        if (lost && !whole) {
            continue;
        }
        lost = !decoder.decode(data, whole, [this, &dark](const QVideoFrame &frame, bool black) {
            bool waiting;
            {
                const QMutexLocker lock(&m_lock);
                waiting = m_latest.isValid();
                m_latest = frame;
            }
            if (!waiting) {
                Q_EMIT picture();
            }
            if (black != dark) {
                dark = black;
                Q_EMIT this->black(black);
            }
        });
        if (lost) {
            tell(QStringLiteral("key"));
        } else if (decoder.how() != how) {
            how = decoder.how();
            qInfo("wildos-phonescreen: decoding with %s", qPrintable(how));
        }
    }
}
