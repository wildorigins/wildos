#pragma once

#include <QElapsedTimer>
#include <QObject>
#include <QPointer>
#include <QQmlEngine>
#include <QSize>
#include <QTimer>
#include <QVideoFrame>
#include <QVideoSink>

class QDBusPendingCallWatcher;
class Stream;

// A linked phone's screen for QML: asks for it, shows it on a VideoOutput's
// sink and passes on what the person does with it. The drawer and its own
// window share one, so moving between them needs no new question.
class PhoneScreen : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    // The linked phone's id.
    Q_PROPERTY(QString device READ device WRITE setDevice NOTIFY deviceChanged)
    // idle, asking or showing.
    Q_PROPERTY(QString state READ state NOTIFY stateChanged)
    // Why the last one ended, as the phone put it: locked, declined, idle...
    // Empty once asked again.
    Q_PROPERTY(QString reason READ reason NOTIFY stateChanged)
    // The phone's screen in its own pixels, as it is held now.
    Q_PROPERTY(QSize size READ size NOTIFY shapeChanged)
    // Quarter turns from upright.
    Q_PROPERTY(int rotation READ rotation NOTIFY shapeChanged)
    // There is a picture to show.
    Q_PROPERTY(bool hasPicture READ hasPicture NOTIFY pictureChanged)
    // The app in front hides its screen, so all that comes is black.
    Q_PROPERTY(bool hidden READ hidden NOTIFY hiddenChanged)
    // Somebody can see it. While false the phone encodes nothing.
    Q_PROPERTY(bool watched READ watched WRITE setWatched NOTIFY watchedChanged)
    Q_PROPERTY(QVideoSink *sink READ sink WRITE setSink NOTIFY sinkChanged)

public:
    explicit PhoneScreen(QObject *parent = nullptr);
    ~PhoneScreen() override;

    QString device() const { return m_device; }
    void setDevice(const QString &device);
    QString state() const { return m_state; }
    QString reason() const { return m_reason; }
    QSize size() const { return m_size; }
    int rotation() const { return m_rotation; }
    bool hasPicture() const { return m_last.isValid(); }
    bool hidden() const { return m_hidden; }
    bool watched() const { return m_watched; }
    void setWatched(bool watched);
    QVideoSink *sink() const { return m_sink; }
    void setSink(QVideoSink *sink);

    Q_INVOKABLE void ask();
    Q_INVOKABLE void stop();
    // The person did something with it; keeps the phone from ending it.
    Q_INVOKABLE void touched();
    // Puts text on the phone's clipboard, for what its keyboard cannot type.
    Q_INVOKABLE void clip(const QString &text);
    // Saves the picture as it is now; the path, or empty.
    Q_INVOKABLE QString screenshot();

Q_SIGNALS:
    void deviceChanged();
    void stateChanged();
    void shapeChanged();
    void pictureChanged();
    void hiddenChanged();
    void watchedChanged();
    void sinkChanged();

private Q_SLOTS:
    void onState(const QString &id, const QString &state);

private:
    void open();
    void show();
    void finish(const QString &reason);
    void set(const QString &state, const QString &reason);
    void setHidden(bool hidden);

    QString m_device;
    QString m_state = QStringLiteral("idle");
    QString m_reason;
    QSize m_size;
    int m_rotation = 0;
    bool m_hidden = false;
    bool m_watched = true;
    QPointer<QVideoSink> m_sink;
    QVideoFrame m_last;
    Stream *m_stream = nullptr;
    QTimer m_dark;
    QElapsedTimer m_told;
};
