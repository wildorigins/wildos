#include "phonescreen.h"

#include "stream.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusUnixFileDescriptor>
#include <QDateTime>
#include <QDir>
#include <QImage>
#include <QStandardPaths>

#include <fcntl.h>

namespace
{
const QString Service = QStringLiteral("org.wildos.Link");
const QString Path = QStringLiteral("/org/wildos/Link/Live");
const QString Interface = QStringLiteral("org.wildos.Link.Live");

QDBusMessage to(const QString &method, const QString &device)
{
    QDBusMessage call = QDBusMessage::createMethodCall(Service, Path, Interface, method);
    call << device;
    return call;
}
}

PhoneScreen::PhoneScreen(QObject *parent)
    : QObject(parent)
{
    QDBusConnection::sessionBus().connect(Service, Path, Interface, QStringLiteral("StateChanged"), this, SLOT(onState(QString, QString)));
    // Apps go through black as they open.
    m_dark.setSingleShot(true);
    m_dark.setInterval(1000);
    connect(&m_dark, &QTimer::timeout, this, [this] {
        setHidden(true);
    });
}

PhoneScreen::~PhoneScreen()
{
    if (m_state != QLatin1String("idle")) {
        QDBusConnection::sessionBus().send(to(QStringLiteral("Stop"), m_device));
    }
    delete m_stream;
}

void PhoneScreen::setDevice(const QString &device)
{
    if (device == m_device) {
        return;
    }
    stop();
    m_device = device;
    m_reason.clear();
    Q_EMIT deviceChanged();
    Q_EMIT stateChanged();
}

void PhoneScreen::setWatched(bool watched)
{
    if (watched == m_watched) {
        return;
    }
    m_watched = watched;
    if (m_stream) {
        m_stream->tell(QStringLiteral("watch"), {{QStringLiteral("on"), watched}});
    }
    Q_EMIT watchedChanged();
}

void PhoneScreen::setSink(QVideoSink *sink)
{
    if (sink == m_sink) {
        return;
    }
    m_sink = sink;
    if (m_sink && m_last.isValid()) {
        m_sink->setVideoFrame(m_last);
    }
    Q_EMIT sinkChanged();
}

void PhoneScreen::ask()
{
    if (m_device.isEmpty() || m_state != QLatin1String("idle")) {
        return;
    }
    set(QStringLiteral("asking"), {});
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(to(QStringLiteral("Ask"), m_device)), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        if (w->isError() && m_state == QLatin1String("asking")) {
            finish(QStringLiteral("unreachable"));
        }
    });
}

void PhoneScreen::stop()
{
    if (m_state == QLatin1String("idle")) {
        return;
    }
    QDBusConnection::sessionBus().send(to(QStringLiteral("Stop"), m_device));
    finish({});
}

void PhoneScreen::touched()
{
    if (m_stream && (!m_told.isValid() || m_told.elapsed() > 5000)) {
        m_told.start();
        m_stream->tell(QStringLiteral("active"));
    }
}

void PhoneScreen::clip(const QString &text)
{
    if (m_stream) {
        m_stream->tell(QStringLiteral("clip"), {{QStringLiteral("text"), text}});
    }
}

QString PhoneScreen::screenshot()
{
    const QImage picture = m_last.isValid() ? m_last.toImage() : QImage();
    if (picture.isNull()) {
        return {};
    }
    const QDir folder(QStandardPaths::writableLocation(QStandardPaths::PicturesLocation) + QStringLiteral("/Screenshots"));
    folder.mkpath(QStringLiteral("."));
    const QString name = tr("Phone %1").arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH-mm-ss")));
    const QString path = folder.filePath(name + QStringLiteral(".png"));
    return picture.save(path) ? path : QString();
}

void PhoneScreen::onState(const QString &id, const QString &state)
{
    // Another program may ask too; what comes of that is not ours.
    if (id != m_device || m_state == QLatin1String("idle") || state == QLatin1String("asking")) {
        return;
    }
    if (state == QLatin1String("ready")) {
        open();
    } else {
        finish(state);
    }
}

void PhoneScreen::open()
{
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(to(QStringLiteral("Open"), m_device)), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        const QDBusPendingReply<QDBusUnixFileDescriptor> reply = *w;
        if (m_state != QLatin1String("asking")) {
            return;
        }
        const int fd = reply.isValid() ? ::fcntl(reply.value().fileDescriptor(), F_DUPFD_CLOEXEC, 0) : -1;
        if (fd < 0) {
            finish(QStringLiteral("failed"));
            return;
        }
        m_stream = new Stream(fd);
        connect(m_stream, &Stream::shape, this, [this](int width, int height, int rotation) {
            m_size = QSize(width, height);
            m_rotation = rotation;
            Q_EMIT shapeChanged();
        });
        connect(m_stream, &Stream::picture, this, &PhoneScreen::show);
        connect(m_stream, &Stream::black, this, [this](bool on) {
            if (on) {
                m_dark.start();
            } else {
                m_dark.stop();
                setHidden(false);
            }
        });
        connect(m_stream, &Stream::finished, this, [this, stream = m_stream] {
            // The phone's reason comes another way and may be a moment behind.
            QTimer::singleShot(1500, this, [this, stream] {
                if (m_stream == stream) {
                    finish(QStringLiteral("closed"));
                }
            });
        });
        if (!m_watched) {
            m_stream->tell(QStringLiteral("watch"), {{QStringLiteral("on"), false}});
        }
        m_stream->start(QThread::HighPriority);
    });
}

void PhoneScreen::show()
{
    if (!m_stream) {
        return;
    }
    const QVideoFrame next = m_stream->take();
    if (!next.isValid()) {
        return;
    }
    const bool first = !m_last.isValid();
    m_last = next;
    if (m_sink) {
        m_sink->setVideoFrame(next);
    }
    if (first) {
        Q_EMIT pictureChanged();
        set(QStringLiteral("showing"), {});
    }
}

void PhoneScreen::finish(const QString &reason)
{
    m_dark.stop();
    m_told.invalidate();
    if (m_stream) {
        m_stream->disconnect(this);
        connect(m_stream, &QThread::finished, m_stream, &QObject::deleteLater);
        m_stream->end();
        if (m_stream->isFinished()) {
            m_stream->deleteLater();
        }
        m_stream = nullptr;
    }
    if (m_last.isValid()) {
        m_last = {};
        if (m_sink) {
            m_sink->setVideoFrame({});
        }
        Q_EMIT pictureChanged();
    }
    setHidden(false);
    set(QStringLiteral("idle"), reason);
}

void PhoneScreen::set(const QString &state, const QString &reason)
{
    if (state == m_state && reason == m_reason) {
        return;
    }
    m_state = state;
    m_reason = reason;
    Q_EMIT stateChanged();
}

void PhoneScreen::setHidden(bool hidden)
{
    if (hidden != m_hidden) {
        m_hidden = hidden;
        Q_EMIT hiddenChanged();
    }
}
