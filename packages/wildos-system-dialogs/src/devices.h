#pragma once

#include <QDBusMessage>
#include <QHash>
#include <QObject>
#include <QString>
#include <QStringList>

#include <functional>

struct udev;
struct udev_device;
struct udev_monitor;
class Prompts;

// Devices as they are plugged in, greeted the way Windows 11 does, in the
// session service:
//
//   setting up  a mouse, keyboard, headset, webcam or game controller on
//               USB, or a Bluetooth device just paired, the first time it
//               is seen: "Setting up <name>", then "<name> is ready" once
//               its driver has it. Devices already there when this first
//               ran count as seen.
//   AutoPlay    a USB stick, memory card, phone or camera: the AutoPlay
//               toast, whose chooser is the "autoplay" prompt card, or
//               what Settings > AutoPlay says to do for that kind.
//   printers    printer-driver (wildos-settings) runs as root and asks for
//               its setting-up toasts through the session service, so
//               they are in the language chosen in Settings.
class Devices : public QObject
{
    Q_OBJECT

public:
    explicit Devices(Prompts *prompts, QObject *parent = nullptr);
    ~Devices() override;

    void watch();
    // stage: setting-up, ready, has-driver or failed
    void printerNotice(const QString &tag, const QString &stage, const QString &name);

    // Where Settings keeps the AutoPlay choices.
    static QString autoPlayFile() { return QStringLiteral("wildos-autoplayrc"); }

private Q_SLOTS:
    void bluezChanged(const QDBusMessage &message);
    void notificationAction(uint id, const QString &key);
    void notificationClosed(uint id, uint reason);

private:
    // A drive, card or phone AutoPlay offers.
    struct Media {
        QString kind; // removable, card or phone
        QString name;
        QString block; // the volume's kernel name, for udisks
        QString url; // a phone's address for KIO
        QString syspath;
        QString mountPath;
        uint notice = 0;
    };
    struct Volume {
        QString sysname;
        QString syspath;
        QString name;
        qint64 size = 0;
        bool card = false;
    };

    void readUdev();
    void usbAdded(udev_device *device);
    void blockAdded(udev_device *device);
    void removed(const QString &syspath);
    void checkUsb(const QString &syspath, const QString &key, int tries);
    void seed();
    bool seen(const QString &key) const;
    void remember(const QString &key);

    void notify(const QString &tag, const QString &icon, const QString &title, const QString &body, const QStringList &actions = {});
    void closeNotice(uint id);

    void offer(const Media &media);
    void autoPlayChosen(int token, const QString &choice, bool always);
    void act(const Media &media, const QString &choice);
    void mount(const QString &block, std::function<void(const QString &)> done);
    void bluezDevice(const QString &path, const QVariantMap &properties);

    Prompts *m_prompts;
    struct udev *m_udev = nullptr;
    struct udev_monitor *m_monitor = nullptr;

    QHash<QString, uint> m_notices; // tag to notification id
    QHash<int, Media> m_media;
    int m_nextToken = 1;
    // Volumes of one disk gathered for a moment, so a stick with several
    // partitions gets one toast, for the largest.
    QHash<QString, QList<Volume>> m_disks;
    // Bluetooth devices paired this session, waiting to be ready.
    QHash<QString, QString> m_pairing;
};
