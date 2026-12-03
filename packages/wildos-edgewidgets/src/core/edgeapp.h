#pragma once

#include <QObject>
#include <QQmlEngine>

// The running app as QML and the rest of the session see it. On the
// session bus it is org.wildos.EdgeWidgets at /org/wildos/EdgeWidgets:
//
//   Edit()            show every display's edges and the tray (the
//                     desktop's and a widget's "Edit widgets")
//   Done()            leave edit mode
//   Editing() -> b    whether edit mode is showing
//
// A D-Bus activation file names the user service, so calling Edit starts
// the app when it is not running.
class EdgeApp : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.wildos.EdgeWidgets")
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool editing READ editing NOTIFY editingChanged)
    // The screen is locked (org.freedesktop.ScreenSaver): nothing moves.
    Q_PROPERTY(bool locked READ locked NOTIFY lockedChanged)

public:
    static EdgeApp *instance();
    static EdgeApp *create(QQmlEngine *, QJSEngine *);

    bool registerOnBus();
    void unregisterFromBus();

    bool editing() const { return m_editing; }
    bool locked() const { return m_locked; }

    Q_INVOKABLE void edit();
    Q_INVOKABLE void finishEditing();

public Q_SLOTS:
    Q_SCRIPTABLE void Edit();
    Q_SCRIPTABLE void Done();
    Q_SCRIPTABLE bool Editing() const;

Q_SIGNALS:
    void editingChanged();
    void lockedChanged();

private Q_SLOTS:
    void screenSaverChanged(bool active);

private:
    explicit EdgeApp(QObject *parent = nullptr);
    void setEditing(bool on);

    bool m_editing = false;
    bool m_locked = false;
};
