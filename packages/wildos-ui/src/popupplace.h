#pragma once

#include <QObject>
#include <QPointer>
#include <QQuickItem>
#include <QQuickWindow>
#include <QQmlEngine>

#include <QtQuickTemplates2/private/qquickpopup_p.h>

// Puts a pop-up that opens in a window of its own (`popupType: Popup.Window`)
// at its own x and y. Since Qt 6.12 Wayland places such a window against the
// edges of the item it belongs to and never looks at x and y, so the
// desktop's menu, which belongs to the whole desktop, opened in the bottom
// left corner of the screen instead of at the pointer.
//
//     T.Menu {
//         id: control
//         readonly property PopupPlace place: PopupPlace {
//             popup: control
//             item: control.background
//             active: control.popupType === T.Popup.Window
//         }
//     }
class PopupPlace : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QQuickPopup *popup READ popup WRITE setPopup NOTIFY popupChanged FINAL)
    // Something drawn in the pop-up, which is how its window is found.
    Q_PROPERTY(QQuickItem *item READ item WRITE setItem NOTIFY itemChanged FINAL)
    // Where it last asked to be, in its parent's window.
    Q_PROPERTY(QPoint at READ at NOTIFY placed FINAL)
    Q_PROPERTY(bool active MEMBER m_active NOTIFY activeChanged FINAL)

public:
    using QObject::QObject;

    QQuickPopup *popup() const;
    void setPopup(QQuickPopup *popup);
    QQuickItem *item() const { return m_item; }
    void setItem(QQuickItem *item);
    QPoint at() const { return m_at; }

Q_SIGNALS:
    void popupChanged();
    void itemChanged();
    void activeChanged();
    // The last moment to change the pop-up's x and y: aboutToShow comes after
    // the window is already on its way to the screen.
    void placing();
    void placed();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void watch(QQuickWindow *window);
    void place(QQuickWindow *window);

    QPointer<QQuickPopup> m_popup;
    QPointer<QQuickItem> m_item;
    QPointer<QQuickWindow> m_window;
    QPoint m_at;
    bool m_active = true;
};
