#pragma once

#include <KConfigWatcher>

#include <QObject>
#include <QQmlEngine>

// The media keys (play or pause, next, previous, stop), for the media card
// the on-screen display shows as Windows does. Plasma's media controller
// (the mprisservice kded module) owns the keys through kglobalaccel; this
// only listens to kglobalaccel's broadcast of each press, so the keys keep
// working exactly as before and nothing else has to know about the card.
class MediaKeys : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    // Settings > Sound > Show media controls with the volume: wildosrc
    // [Sound] MediaWithVolume, on unless turned off (#148). Only the volume
    // keys' card follows it; the media keys still show what is playing.
    Q_PROPERTY(bool withVolume READ withVolume NOTIFY withVolumeChanged)

public:
    explicit MediaKeys(QObject *parent = nullptr);
    bool withVolume() const { return m_withVolume; }

Q_SIGNALS:
    // kglobalaccel's name for the key: playpausemedia, nextmedia,
    // previousmedia, stopmedia, playmedia or pausemedia.
    void pressed(const QString &action);
    void withVolumeChanged();

private Q_SLOTS:
    void onShortcut(const QString &component, const QString &action, qlonglong timestamp);

private:
    void readSettings();

    KConfigWatcher::Ptr m_watcher;
    bool m_withVolume = true;
};
