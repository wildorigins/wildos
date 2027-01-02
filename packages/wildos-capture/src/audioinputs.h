#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QVariantList>

// The microphones PipeWire has, for the Record toolbar's list. Asked for when
// the list is about to be needed rather than followed all the time.
class AudioInputs : public QObject
{
    Q_OBJECT
    QML_ANONYMOUS
    // [{ id, name, priority }], named as Settings > Sound's list names them.
    Q_PROPERTY(QVariantList list READ list NOTIFY changed)
    // The name of the one used when none is chosen; empty without any.
    Q_PROPERTY(QString usual READ usual NOTIFY changed)

public:
    using QObject::QObject;

    QVariantList list() const { return m_list; }
    QString usual() const { return m_usual; }
    Q_INVOKABLE void refresh();

    // What to record from with `chosen` picked, or with nothing picked: empty
    // for the one Settings > Sound has. PipeWire's own default can be what the
    // speakers play, which would record silence for a voice, so then it is
    // the microphone with the highest priority.
    QString target(const QString &chosen) const;

    // From what pw-cli and pw-metadata print.
    static QVariantList parseNodes(const QString &text);
    static QString parseDefault(const QString &text);

Q_SIGNALS:
    void changed();

private:
    void take(const QVariantList &list, const QString &defaultId);

    bool m_asking = false;
    QVariantList m_list;
    QString m_usual;
    QString m_instead;
};
