#pragma once

#include <KConfigWatcher>

#include <QObject>
#include <QQmlEngine>

// Turns the keyboard's backlight off after a while without typing or the
// pointer moving, and back on at the next key press or movement, as Windows
// laptops do. Settings > Devices > Keyboard picks how long: wildosrc
// [KeyboardLight] OffAfter, in seconds, 0 for never. Brightness itself stays
// Plasma's (PowerDevil, which the Fn keys change); this only borrows it.
//
// It lives in the shell, which the tray creates it in: KIdleTime needs the
// session's Wayland connection to see key presses, and wildos-access runs
// without one to save memory, so there it never fired (#153).
class KeyboardLight : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit KeyboardLight(QObject *parent = nullptr);

    // Until Settings has been changed: the same wait as Windows laptops
    // commonly ship with.
    static constexpr int defaultSeconds = 30;

private:
    void readSettings();
    void idle();
    void resumed();
    int brightness() const;
    void setBrightness(int value);

    KConfigWatcher::Ptr m_watcher;
    int m_timeout = -1;
    // What it was before going off, to put back; -1 while it is on.
    int m_saved = -1;
};
