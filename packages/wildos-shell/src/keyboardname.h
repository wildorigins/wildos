#pragma once

#include <QObject>
#include <QQmlEngine>

// The name the switch pop-up shows for the keyboard Win+Space just chose.
// KWin knows only the layout underneath, so a Vietnamese keyboard, which is
// a US layout with Lotus on top (kxkbrc [Layout] WildOSInputMethods, which
// Settings writes beside LayoutList), would read "English (US)", or nothing
// at all when two layouts are the same. It follows KWin's own switch
// signal, because the words KWin sends can be the same for two layouts and
// would not tell the pop-up anything changed.
class KeyboardName : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(QString name READ name NOTIFY nameChanged)

public:
    explicit KeyboardName(QObject *parent = nullptr);

    QString name() const { return m_name; }

Q_SIGNALS:
    void nameChanged();

private Q_SLOTS:
    void update();

private:
    QString m_name;
};
