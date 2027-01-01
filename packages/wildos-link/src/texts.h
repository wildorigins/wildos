#pragma once

#include <QDBusContext>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QMap>
#include <QObject>
#include <QSet>
#include <QVariantMap>

class Clipboard;
class QTimer;
class Service;

// The texts on linked phones, for the Messages app and for the pop-ups a new
// one brings. On the session bus as org.wildos.Link.Messages at
// /org/wildos/Link/Messages (data/org.wildos.Link.Messages.xml).
//
// The phone stays in charge: it holds the conversations and sends what is
// written here. This keeps a copy, so they can be read and searched while
// the phone is away. The copy is sealed with a key made from the pair secret
// and goes when the phone is unlinked. The words of a sign-in code are never
// written to it.
//
// Packets are KDE Connect's kdeconnect.sms family, with a few of our own a
// phone may or may not have: wildos.sms.status says what it can do,
// wildos.sms.result how a message sent from here went.
//
// A phone that is linked to another of the person's PCs is here as well when
// that PC shares it (textsrelay.cpp).
class Texts : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.wildos.Link.Messages")

public:
    // directory is where the copy goes, one folder per phone.
    Texts(Service *service, Clipboard *clipboard, const QString &directory, const QString &settingsFile, bool onBus = true);
    ~Texts() override;

    // Which conversation a set of numbers is: the same whether a number has
    // its country code, spaces or neither.
    static QString conversationId(const QString &deviceId, const QStringList &addresses);

public Q_SLOTS:
    QString Phones();
    QString Conversations();
    QString Thread(const QString &conversation, qlonglong before, int count);
    QString Search(const QString &words);
    QString Contacts();
    QString StartConversation(const QString &deviceId, const QString &number, const QString &name);
    QString Send(const QString &conversation, const QString &text, const QStringList &files);
    void Retry(const QString &conversation, const QString &message);
    void MarkRead(const QString &conversation, bool read);
    void SetPinned(const QString &conversation, bool on);
    void SetMuted(const QString &conversation, bool on);
    void SetDraft(const QString &conversation, const QString &text);
    void DeleteConversation(const QString &conversation);
    void DeleteMessage(const QString &conversation, const QString &message);
    // The bytes of a picture or file, fetched from the phone the first time.
    QByteArray Attachment(const QString &conversation, const QString &message, const QString &part);
    void CopyCode(const QString &conversation, const QString &message);
    // For the messengers connected on this PC (wildos-messages-accounts).
    // A code onto the clipboard for half a minute, kept out of its history.
    void CopyHere(const QString &code);
    // Their unread messages, for the one number on the taskbar, and the names
    // of the apps whose notifications from a phone would be doubles.
    void SetMessengers(int unread, const QStringList &quiet);
    // The conversation on screen, which gets no pop-ups; empty for none.
    // Forgotten when the caller leaves the bus.
    void SetOpen(const QString &conversation);
    QVariantMap Settings();
    void SetSetting(const QString &name, const QString &value);
    // The linked PCs, and whether the texts of the phones here go to them.
    QString Computers();
    void ShareWith(const QString &computer, bool on);

Q_SIGNALS:
    void PhonesChanged();
    void ConversationsChanged();
    void ThreadChanged(const QString &conversation);
    // A message that just came in, for the one that is on screen.
    void Received(const QString &conversation, const QString &message);
    void SettingsChanged();
    void messengersChanged(const QStringList &quiet);

private Q_SLOTS:
    void onActionInvoked(uint id, const QString &key);
    void onActivationToken(uint id, const QString &token);
    void onReplied(uint id, const QString &text);
    void onClosed(uint id, uint reason);
    void onNameOwnerChanged(const QString &name, const QString &before, const QString &after);

private:
    struct Conversation {
        QString id;
        QString deviceId;
        qint64 thread = -1;
        QJsonArray people; // {address, name}
        QList<QJsonObject> messages; // oldest first
        bool loaded = false; // messages were read from the disk
        QJsonObject last;
        bool pinned = false;
        bool muted = false;
        QString draft;
        qint64 readUpTo = 0;
        qint64 hiddenUpTo = 0; // deleted here, up to then
        QStringList hidden; // single messages deleted here
        bool complete = false; // nothing older on the phone
        int unread = 0;
        bool markedUnread = false;
        qint64 stateAt = 0; // when pinned, muted or markedUnread last changed
    };
    struct Phone {
        bool connected = false;
        bool loaded = false;
        // From wildos.sms.status.
        bool results = false;
        bool pictures = false;
        bool history = false;
        bool answered = false; // has sent a conversation this session
        qint64 since = 0; // older unread texts count as seen
        QJsonArray contacts;
        QHash<QString, QString> names;
        QStringList toFetch;
        // Linked to that PC and not to this one.
        QString through;
        QString name;
        bool android = false;
    };
    struct Shown {
        QString conversation;
        QString message;
        QString kind; // "text", "code" or "failed"
        QString token;
    };
    struct Waiting {
        QDBusMessage call;
        QDBusConnection bus = QDBusConnection(QString());
        QString file;
        QByteArray key;
    };
    struct Arrived {
        QJsonObject body;
        qint64 packetId = 0;
        bool payload = false;
    };

    // Phones
    void onDevice(const QString &deviceId);
    void onRemoved(const QString &deviceId);
    void onPacket(const QString &type, const QString &deviceId, const QString &body, qint64 packetId, bool hasPayload);
    void onMessages(const QString &deviceId, const QJsonObject &body);
    void onResult(const QString &deviceId, const QJsonObject &body);
    void onContacts(const QString &deviceId, const QJsonObject &body);
    void fetchNext(const QString &deviceId);
    void flush(const QString &deviceId);
    void tellRead(const Conversation &conversation);
    bool transmit(Conversation &conversation, QJsonObject &message);
    void requestThread(const Conversation &conversation, qint64 before, int count);
    QString phoneName(const QString &deviceId) const;
    void setConnected(const QString &deviceId, bool on);
    void forgetPhone(const QString &deviceId);
    void gotPart(const QString &deviceId, const QString &part, bool ok, const QByteArray &data, const QString &error);
    QString partFile(const QString &deviceId, const QString &part) const;

    // Phones linked to another PC (textsrelay.cpp)
    bool direct(const QString &phone) const;
    bool sharesWith(const QString &pc) const;
    QStringList sharing(const QString &except = {}) const;
    bool tell(const QString &phone, const QString &type, const QJsonObject &body = {});
    bool tellWithPayload(const QString &phone, const QString &type, const QJsonObject &body, const QByteArray &data);
    void handOn(const QString &phone, const QString &type, const QJsonObject &body, const QString &except = {});
    void tellPhones();
    void onPc(const QString &pc);
    QStringList phonesThrough(const QString &pc) const;
    void onRelay(const QString &pc, const QString &type, const QJsonObject &body, qint64 packetId, bool hasPayload);
    void nextArrived(const QString &pc);
    void forPhone(const QString &pc, const QString &phone, const QString &type, const QJsonObject &body);
    void fromPhone(const QString &phone, const QString &type, const QJsonObject &body);
    Conversation *adopt(const QString &phone, const QJsonObject &body);
    void givePart(const QString &pc, const QString &phone, const QString &part, const QByteArray &data);
    void onPhones(const QString &pc, const QJsonArray &list);
    void saveRelayed() const;
    void loadRelayed();
    QJsonObject stateOf(const Conversation &conversation) const;
    void sendStates(const QString &pc, const QString &phone);
    void shareState(const Conversation &conversation, const QString &except = {});
    void onStates(const QString &pc, const QString &phone, const QJsonArray &list);

    // Conversations
    Conversation *find(const QString &id);
    Conversation &obtain(const QString &deviceId, const QJsonArray &people, qint64 thread);
    // Merges one message of the phone's. Returns its id here, empty when it
    // changed nothing; fresh says it is new to this computer.
    QString merge(Conversation &conversation, const QJsonObject &message, bool *fresh);
    int indexOf(const Conversation &conversation, const QString &message) const;
    void recount(Conversation &conversation);
    void setState(Conversation &conversation, int index, const QString &state, const QString &error = {});
    QString nameOf(const Conversation &conversation) const;
    QString nameFor(const QString &deviceId, const QJsonObject &person) const;
    QJsonObject describe(const Conversation &conversation) const;
    QJsonObject shownMessage(const Conversation &conversation, const QJsonObject &message) const;

    // The copy on disk
    QByteArray keyFor(const QString &deviceId) const;
    QString folder(const QString &deviceId) const;
    void loadPhone(const QString &deviceId);
    void loadMessages(Conversation &conversation);
    void save(const QString &conversation);
    void saveNow();
    bool writeSealed(const QString &path, const QByteArray &key, const QByteArray &data) const;
    QByteArray readSealed(const QString &path, const QByteArray &key) const;

    // Pop-ups and the count on the taskbar
    void popUp(const Conversation &conversation, const QJsonObject &message, bool reveal = false, uint replaces = 0);
    void popUpFailed(const Conversation &conversation, const QJsonObject &message);
    void closePopUps(const QString &conversation);
    // A code that just came, into the box that waits for it (wildos-shell's
    // codefill). The message counts as read once it is there.
    void fillIn(const QString &conversation, const QString &code);
    void openApp(const QString &conversation, const QString &token);
    void changed(const QString &conversation);
    void sendCount(bool always = false);

    Service *m_service;
    Clipboard *m_clipboard;
    QString m_messengers;
    int m_messengersUnread = 0;
    QString m_directory;
    QString m_settingsFile;
    QMap<QString, Conversation> m_conversations;
    QHash<QString, Phone> m_phones;
    QHash<uint, Shown> m_shown;
    QHash<QString, Waiting> m_waiting;
    QHash<QString, QSet<QString>> m_wanted; // phone:part -> PCs that asked
    QHash<QString, QJsonArray> m_told; // PC -> the phones it was told of
    QSet<QString> m_offering; // PCs that share their phones
    QHash<QString, QList<Arrived>> m_arrived;
    QHash<QString, QString> m_open; // bus name -> conversation
    QSet<QString> m_dirty;
    QSet<QString> m_dirtyPhones;
    QTimer *m_saveTimer;
    QTimer *m_overdue;
    int m_count = -1;
    bool m_onBus;
    QString m_show;
    bool m_hideCodes = true;
    bool m_keep = true;
    bool m_fill = false;
};
