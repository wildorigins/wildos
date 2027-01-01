#pragma once

#include <QHash>
#include <QJSValue>
#include <QPointer>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWebEngineProfile>
#include <QWebEngineUrlRequestInterceptor>
#include <QWebEngineUrlSchemeHandler>

class PageSource;
class QQmlComponent;
class QWebEngineProfile;

// The browser engine as Mail uses it: no scripts from the message, no
// cookies, nothing kept on disk, and no way to the web. Every request ends
// here, and is answered by the message's MailPage or not at all.
class MailWeb : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(QQuickWebEngineProfile *profile READ profile CONSTANT)

public:
    explicit MailWeb(QObject *parent = nullptr);

    QQuickWebEngineProfile *profile() const
    {
        return m_profile;
    }
    // Says which MailPage answers for the addresses on its host.
    Q_INVOKABLE void attach(QObject *page, const QString &host);
    // Mail's own script, run apart from the message. What it says carries
    // the word, so nothing else on the console is taken for it.
    Q_INVOKABLE QString script(const QString &word) const;

    // A view of the engine's in an item, and the end of it.
    Q_INVOKABLE QQuickItem *makeView(QQuickItem *parent);
    Q_INVOKABLE void leave(QQuickItem *view);
    // Lays a message out for paper and hands over the PDF, or nothing.
    Q_INVOKABLE void paper(const QUrl &address, int pageSize, bool landscape, const QJSValue &done);

    PageSource *sourceFor(const QString &host) const;

private:
    QQuickWebEngineProfile *m_profile;
    QWebEngineProfile *m_paperProfile = nullptr;
    QQmlComponent *m_view = nullptr;
    QHash<QString, QPointer<QObject>> m_pages;
};

// Hands the mouse wheel, fingers and keys that belong to the pane past the
// page, which would otherwise keep them.
class PageInput : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QQuickItem *page READ page WRITE setPage NOTIFY pageChanged)

public:
    using QObject::QObject;
    QQuickItem *page() const
    {
        return m_page;
    }
    void setPage(QQuickItem *page);

Q_SIGNALS:
    void pageChanged();
    void copyPressed();
    void selectAllPressed();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void watch(QQuickItem *item);
    QPointer<QQuickItem> m_page;
};
