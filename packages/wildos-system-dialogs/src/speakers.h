#pragma once

#include <QDBusConnection>
#include <QDBusMessage>
#include <QMap>
#include <QObject>
#include <QString>
#include <QVariantMap>

// Connects the Bluetooth speaker or headphones used last, after signing in.
// BlueZ leaves that to the speaker: it answers one that calls, and only calls
// one itself after the connection was lost. Many speakers wait to be called,
// and stayed silent after every restart until connected by hand (#937, #1007).
class Speakers : public QObject
{
    Q_OBJECT

public:
    // stateFile keeps the last one's address. marker is a file that goes away
    // when the person signs out, so a restart of this service in the middle
    // of a session doesn't call anything.
    Speakers(const QDBusConnection &bus, const QString &stateFile, const QString &marker, QObject *parent = nullptr);

    void watch();

    // When to call, in ms after the service starts. The adapter takes a
    // moment to come on, and the sound server to offer itself to BlueZ.
    static inline QList<int> tries = {4000, 12000, 25000, 50000};

private Q_SLOTS:
    void changed(const QDBusMessage &message);

private:
    using Interfaces = QMap<QString, QVariantMap>;

    void call(int attempt);
    void remember(const QVariantMap &device);
    QString last() const;
    static bool isSpeaker(const QVariantMap &device);

    QDBusConnection m_bus;
    QString m_stateFile;
    QString m_marker;
    bool m_settled = false;
};
