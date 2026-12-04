#pragma once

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

public:
    explicit MediaKeys(QObject *parent = nullptr);

Q_SIGNALS:
    // kglobalaccel's name for the key: playpausemedia, nextmedia,
    // previousmedia, stopmedia, playmedia or pausemedia.
    void pressed(const QString &action);

private Q_SLOTS:
    void onShortcut(const QString &component, const QString &action, qlonglong timestamp);
};
