#pragma once

#include <QDBusContext>
#include <QDBusUnixFileDescriptor>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QMap>
#include <QObject>
#include <QSet>
#include <QVariantMap>

class Messenger;
class QTimer;

// The messengers someone has connected on this PC, for the Messages app and
// for the pop-ups a new message brings. On the session bus as
// org.wildos.Messages.Accounts at /org/wildos/Messages/Accounts.
//
// Conversations look the way wildos-link describes those of a phone, with
// "service" beside them and ids that begin with it ("telegram:4711"), so the
// app shows both in one list. Each service's engine keeps its own encrypted
// store; nothing of a message is written here.
class Accounts : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.wildos.Messages.Accounts")

public:
    Accounts(const QString &data, const QString &settingsFile, QObject *parent = nullptr);
    ~Accounts() override;

    bool registerOn(const QString &path);
    // Nothing is connected or being connected.
    bool idle() const;

public Q_SLOTS:
    // [{id, installed, connected, state, name, number, online, ...}]; what a
    // state can be is in docs/messages-engines.md.
    QString Services();
    void Connect(const QString &service);
    void SignIn(const QString &service, const QString &step, const QString &value);
    // Signs out and deletes what is kept here.
    void Disconnect(const QString &service);

    QString Conversations();
    QString Thread(const QString &conversation, qlonglong before, int count);
    QString Search(const QString &words);
    QString Contacts();
    QString StartConversation(const QString &service, const QString &person, const QString &name);
    QString Send(const QString &conversation, const QString &text, const QStringList &files);
    // One with more to it than words and files: "text", "files", and "reply",
    // "voice" (its length), "gif" or "sticker", as docs/messages-engines.md
    // has them.
    void SendMore(const QString &conversation, const QString &message);
    void Edit(const QString &conversation, const QString &message, const QString &text);
    void React(const QString &conversation, const QString &message, const QString &emoji, bool on);
    // "text" or "voice" while someone here writes, empty when they stop.
    void Typing(const QString &conversation, const QString &what);
    // {reply, edit, delete, everyone, reactions}: what may be done with one.
    QString Can(const QString &conversation, const QString &message);
    QString Gifs(const QString &conversation, const QString &words);
    QString Stickers(const QString &service);
    void Retry(const QString &conversation, const QString &message);
    void MarkRead(const QString &conversation, bool read);
    void SetPinned(const QString &conversation, bool on);
    void SetMuted(const QString &conversation, bool on);
    void SetArchived(const QString &conversation, bool on);
    // Asks the phone for a message's files, for parts that are "gone".
    void FetchAgain(const QString &conversation, const QString &message);
    void SetDraft(const QString &conversation, const QString &text);
    void DeleteMessage(const QString &conversation, const QString &message);
    void DeleteForEveryone(const QString &conversation, const QString &message);
    // A file as itself, to play or copy without reading it all first.
    QDBusUnixFileDescriptor File(const QString &conversation, const QString &message, const QString &part);
    QByteArray Attachment(const QString &conversation, const QString &message, const QString &part);
    void CopyCode(const QString &conversation, const QString &message);
    void SetOpen(const QString &conversation);
    void SponsorSeen(const QString &conversation, const QString &message, bool opened);

Q_SIGNALS:
    void ServicesChanged();
    void ConversationsChanged();
    void ThreadChanged(const QString &conversation);
    void Received(const QString &conversation, const QString &message);
    // Unread in all of them, which wildos-link adds to its own for the
    // number on the taskbar.
    void UnreadChanged(int count);
    void Refused(const QString &conversation, const QString &error);

public Q_SLOTS:
    int Unread() const { return m_unread; }

private Q_SLOTS:
    void onActionInvoked(uint id, const QString &key);
    void onActivationToken(uint id, const QString &token);
    void onReplied(uint id, const QString &text);
    void onClosed(uint id, uint reason);
    void onNameOwnerChanged(const QString &name, const QString &before, const QString &after);
    void loadSettings();

private:
    struct Shown {
        QString conversation;
        QJsonObject message;
        QString kind; // "text", "code" or "failed"
        QString token;
    };

    // The service and the engine's own id in one of ours.
    Messenger *of(const QString &conversation, QString *chat) const;
    void onEvent(Messenger *messenger, const QJsonObject &event);
    // Asks an engine and answers the call being handled with what it says.
    QString passOn(Messenger *messenger, const QString &op, const QJsonObject &request);
    void onState(Messenger *messenger);
    void remember();
    QJsonObject dressed(const QString &service, QJsonObject chat) const;
    void changedSoon();
    void tellLink();
    void count();
    QString titled(const QJsonObject &chat) const;
    QString worded(const QJsonObject &message) const;

    void popUp(const QString &conversation, const QJsonObject &message, bool reveal = false, uint replaces = 0);
    void popUpFailed(const QString &conversation, const QJsonObject &message);
    void closePopUps(const QString &conversation);
    void fillIn(const QString &conversation, const QString &code);
    void openApp(const QString &conversation, const QString &token) const;

    QString m_settingsFile;
    QMap<QString, Messenger *> m_messengers;
    QSet<QString> m_connected;
    QMap<QString, QJsonObject> m_chats;
    QHash<QString, QString> m_drafts;
    QHash<QString, QString> m_open; // bus name -> conversation
    QHash<uint, Shown> m_shown;
    QTimer *m_soon;
    int m_unread = 0;
    // The person's choices for pop-ups, which are wildos-link's to keep.
    QString m_show = QStringLiteral("all");
    bool m_hideCodes = true;
    bool m_fill = false;
};
