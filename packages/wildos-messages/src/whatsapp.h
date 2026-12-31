#pragma once

#include <QHash>
#include <QObject>
#include <QQmlEngine>
#include <QUrl>

// WhatsApp, which shows as its own web page in a tab. The page itself is in
// web/; what is here is all that is kept about it.
class WhatsApp : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(bool connected READ connected NOTIFY changed)
    // Stays open with Messages put away, and opens when the PC starts.
    Q_PROPERTY(bool keep READ keep WRITE setKeep NOTIFY changed)
    // The note on why its chats are in no other list was read.
    Q_PROPERTY(bool noted READ noted WRITE setNoted NOTIFY changed)
    Q_PROPERTY(QUrl page READ page CONSTANT)
    Q_PROPERTY(QString folder READ folder CONSTANT)

public:
    static WhatsApp *create(QQmlEngine *, QJSEngine *);
    static WhatsApp *instance();

    bool connected() const;
    void setConnected(bool on);
    bool keep() const;
    void setKeep(bool on);
    // Pop-ups need it running, so it stays from the first sign-in unless the
    // person has said otherwise.
    Q_INVOKABLE void signedIn();
    bool noted() const;
    void setNoted(bool on);
    QUrl page() const;
    QString folder() const;

    // As the person has pop-ups set: "all", "name" or "none".
    Q_INVOKABLE void popUp(const QString &title, const QString &body, const QString &show, const QString &plain);
    Q_INVOKABLE void openLink(const QUrl &address) const;

Q_SIGNALS:
    void changed();
    void popUpClicked(const QString &title);

private Q_SLOTS:
    void onActionInvoked(uint id, const QString &action);
    void onActivationToken(uint id, const QString &token);
    void onClosed(uint id);

private:
    explicit WhatsApp(QObject *parent);
    // The pop-ups on screen, one for each chat, and what each is called.
    QHash<uint, QString> m_popUps;
};
