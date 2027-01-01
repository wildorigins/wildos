#pragma once

#include "items.h"

#include <QHash>
#include <QDateTime>
#include <QDBusInterface>
#include <QElapsedTimer>
#include <QFile>
#include <QJSValue>
#include <QObject>
#include <QQmlEngine>
#include <QSet>
#include <QTimer>
#include <QVariantMap>

#include <functional>
#include <memory>

class Calendar;
class Installer;
struct Source;

// What the windows show and do: the linked phone's conversations, kept by
// wildos-link (org.wildos.Link.Messages), those of the messengers connected
// here (org.wildos.Messages.Accounts), and this app's own settings.
class Phone : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    // The first answer has come, so an empty list means there is nothing.
    Q_PROPERTY(bool ready READ ready NOTIFY phonesChanged)
    Q_PROPERTY(QVariantList phones READ phones NOTIFY phonesChanged)
    // The phone of the open conversation, else the one that is here.
    Q_PROPERTY(QVariantMap phone READ phone NOTIFY phonesChanged)
    // The person's other linked PCs: {id, name, connected, shared, offers}.
    Q_PROPERTY(QVariantList computers READ computers NOTIFY phonesChanged)
    Q_PROPERTY(Items *conversations READ conversations CONSTANT)
    // "all", "sms" or a messenger: which of them the list shows.
    Q_PROPERTY(QString filter READ filter WRITE setFilter NOTIFY filterChanged)
    // Whether the list shows the archived ones in place of the others, and
    // {count, unread} of those it could show.
    Q_PROPERTY(bool inArchive READ inArchive WRITE setInArchive NOTIFY conversationsChanged)
    Q_PROPERTY(QVariantMap archive READ archive NOTIFY conversationsChanged)
    // The messengers there are: {id, title, installed, connected, state...},
    // as docs/messages-engines.md has it.
    Q_PROPERTY(QVariantList services READ services NOTIFY servicesChanged)
    // At least one is connected, so the list needs telling apart.
    Q_PROPERTY(bool mixed READ mixed NOTIFY servicesChanged)
    // The one being installed, and how far it is: 0 to 100, or -1.
    Q_PROPERTY(QString installing READ installing NOTIFY installingChanged)
    Q_PROPERTY(int installed READ installed NOTIFY installingChanged)
    Q_PROPERTY(int unread READ unread NOTIFY conversationsChanged)
    Q_PROPERTY(QString open READ open WRITE setOpen NOTIFY openChanged)
    Q_PROPERTY(QVariantMap conversation READ conversation NOTIFY conversationChanged)
    // Newest first, as the chat is drawn from the bottom up.
    Q_PROPERTY(Items *messages READ messages CONSTANT)
    Q_PROPERTY(bool more READ more NOTIFY conversationChanged)
    Q_PROPERTY(QVariantList contacts READ contacts NOTIFY contactsChanged)
    Q_PROPERTY(QString show READ show NOTIFY settingsChanged)
    Q_PROPERTY(bool hideCodes READ hideCodes NOTIFY settingsChanged)
    Q_PROPERTY(bool fillCodes READ fillCodes NOTIFY settingsChanged)
    // An update was installed but the session still runs what came before it,
    // which neither keeps the choice nor fills anything in.
    Q_PROPERTY(bool fillWaits READ fillWaits NOTIFY settingsChanged)
    Q_PROPERTY(bool keep READ keep NOTIFY settingsChanged)
    // "slide", "window" or "last".
    Q_PROPERTY(QString opens READ opens WRITE setOpens NOTIFY opensChanged)
    // The conversation is on a screen the person is looking at.
    Q_PROPERTY(bool looking READ looking WRITE setLooking NOTIFY lookingChanged)

public:
    static Phone *create(QQmlEngine *, QJSEngine *);
    static Phone *instance();

    bool ready() const { return m_ready; }
    QVariantList phones() const { return m_phones; }
    QVariantMap phone() const;
    QVariantList computers() const { return m_computers; }
    Items *conversations() { return &m_conversations; }
    QString filter() const { return m_filter; }
    void setFilter(const QString &filter);
    bool inArchive() const { return m_inArchive; }
    void setInArchive(bool on);
    QVariantMap archive() const { return m_archive; }
    QVariantList services() const { return m_services; }
    bool mixed() const;
    QString installing() const;
    int installed() const;
    int unread() const;
    QString open() const { return m_open; }
    void setOpen(const QString &conversation);
    QVariantMap conversation() const { return m_conversation; }
    Items *messages() { return &m_messages; }
    bool more() const { return m_conversation.value(QStringLiteral("more")).toBool(); }
    QVariantList contacts() const { return m_contacts; }
    QString show() const { return m_settings.value(QStringLiteral("show"), QStringLiteral("all")).toString(); }
    bool hideCodes() const { return m_settings.value(QStringLiteral("hide"), true).toBool(); }
    bool fillWaits() const { return m_fillWaits; }
    bool fillCodes() const { return m_settings.value(QStringLiteral("fill"), false).toBool(); }
    bool keep() const { return m_settings.value(QStringLiteral("keep"), true).toBool(); }
    QString opens() const { return m_opens; }
    void setOpens(const QString &opens);
    bool looking() const { return m_looking; }
    void setLooking(bool looking);

    Q_INVOKABLE void loadMore();
    // Loads back to a message, for a search result. found(row) follows.
    Q_INVOKABLE void reach(const QString &message);
    // more: "reply", "voice", "gif" and "sticker", for a messenger.
    Q_INVOKABLE void send(const QString &text, const QStringList &files, const QVariantMap &more = {});
    Q_INVOKABLE void edit(const QString &message, const QString &text);
    Q_INVOKABLE void react(const QString &message, const QString &emoji, bool on);
    // Somebody here writes: "text" or "voice", empty when they stop.
    Q_INVOKABLE void typing(const QString &what);
    // answer(what may be done with it), or of a text answer({}).
    Q_INVOKABLE void can(const QString &message, const QJSValue &answer);
    Q_INVOKABLE void gifs(const QString &words, const QJSValue &answer);
    Q_INVOKABLE void stickers(const QJSValue &answer);
    // Where an address the app shows a picture from begins.
    Q_INVOKABLE static QString picture(const QString &conversation, const QString &message, const QString &part, bool round = false);
    // answer(address of the file), empty when it did not come.
    Q_INVOKABLE void film(const QString &conversation, const QString &message, const QString &part, const QJSValue &answer);
    // Where a voice message is recorded to.
    Q_INVOKABLE QString recordingPath(const QString &ending) const;
    Q_INVOKABLE void dropRecording(const QUrl &file) const;
    // Makes what the microphone wrote into what the service plays, and says
    // so in packed(), with no address when that did not work.
    Q_INVOKABLE void packRecording(const QUrl &file, const QString &ending);
    Q_INVOKABLE static QVariantList emoji();
    Q_INVOKABLE static QStringList findEmoji(const QString &words);
    Q_INVOKABLE QStringList recentEmoji() const;
    Q_INVOKABLE void usedEmoji(const QString &emoji) const;
    Q_INVOKABLE void retry(const QString &message);
    Q_INVOKABLE void markRead(const QString &conversation, bool read);
    Q_INVOKABLE void setPinned(const QString &conversation, bool on);
    Q_INVOKABLE void setMuted(const QString &conversation, bool on);
    Q_INVOKABLE void setArchived(const QString &conversation, bool on);
    Q_INVOKABLE void fetchAgain(const QString &message);
    // Those the filter lets through, archived or not.
    Q_INVOKABLE QVariantList everyConversation() const;
    Q_INVOKABLE void setDraft(const QString &conversation, const QString &text);
    Q_INVOKABLE void removeConversation(const QString &conversation);
    Q_INVOKABLE void removeMessage(const QString &message, bool everywhere = false);
    Q_INVOKABLE void copyCode(const QString &message);
    Q_INVOKABLE void copyText(const QString &text);
    Q_INVOKABLE void setSetting(const QString &name, const QString &value);
    // answer(list) is called with what was found.
    Q_INVOKABLE void search(const QString &words, const QJSValue &answer);
    Q_INVOKABLE void refreshContacts();
    // Opens the conversation with a number.
    Q_INVOKABLE void writeTo(const QString &number, const QString &name);
    Q_INVOKABLE void writeToPerson(const QString &service, const QString &person, const QString &name);
    // Gets it first where it is not on this PC yet.
    Q_INVOKABLE void connectService(const QString &service);
    Q_INVOKABLE void signIn(const QString &service, const QString &step, const QString &value = {});
    Q_INVOKABLE void disconnectService(const QString &service);
    Q_INVOKABLE void sponsor(const QString &message, bool opened);
    // "save" to Pictures (Downloads for other files), "copy",
    // "open", or "play" which says heard(message, file).
    Q_INVOKABLE void attachment(const QString &message, const QVariantMap &part, const QString &what);
    // A picture on the clipboard as a file to send, or nothing.
    Q_INVOKABLE QString pastedPicture() const;
    Q_INVOKABLE void addToCalendar(const QVariantMap &message);
    Q_INVOKABLE void openPhoneSettings() const;
    // Whether the texts of the phone linked here show on that PC too.
    Q_INVOKABLE void shareWith(const QString &computer, bool on);
    // The letters in a round picture: M, or MR for Maya Rossi.
    Q_INVOKABLE static QString initials(const QString &name);
    // One of eight colours, the same for a name every time.
    Q_INVOKABLE static int colourOf(const QString &name);
    Q_INVOKABLE static bool looksLikeNumber(const QString &text);

Q_SIGNALS:
    void packed(const QUrl &file, const QUrl &from);
    void phonesChanged();
    void conversationsChanged();
    void openChanged();
    void conversationChanged();
    void contactsChanged();
    void settingsChanged();
    void opensChanged();
    void lookingChanged();
    void filterChanged();
    void servicesChanged();
    void installingChanged();
    void found(int row);
    void heard(const QString &message, const QUrl &file);
    void arrived(const QString &message);
    // For the note at the bottom of the window. what is a word QML has the
    // sentence for.
    void said(const QString &what, const QVariant &about = {});

private Q_SLOTS:
    void loadPhones();
    void loadComputers();
    void loadAll();
    void linkMissing(const QDBusError &error);
    void loadConversations();
    void onThreadChanged(const QString &conversation);
    void onRefused(const QString &conversation, const QString &error);
    void loadServices();
    void onReceived(const QString &conversation, const QString &message);
    void loadSettings();

private:
    // Not public, or QML makes one of its own instead of asking create().
    explicit Phone(QObject *parent);
    bool gone(const QString &conversation) const;
    void loadThread();
    void tellLooking();
    QDBusPendingCall ask(const Source &source, const QString &method, const QVariantList &arguments = {}, bool wake = false) const;
    QDBusPendingCall askLink(const QString &method, const QVariantList &arguments = {}) const;
    void list();
    void answerWith(const QDBusPendingCall &call, const QJSValue &answer);
    using Opened = std::function<void(std::shared_ptr<QFile>)>;
    void openFile(const QString &conversation, const QString &message, const QString &part, const Opened &then);
    const QVariantMap *known(const QString &conversation) const;
    void listen();

    bool m_ready = false;
    QVariantList m_phones;
    QVariantList m_computers;
    QList<QVariantMap> m_texts;
    QList<QVariantMap> m_chats;
    Items m_conversations;
    QString m_filter = QStringLiteral("all");
    bool m_inArchive = false;
    QVariantMap m_archive;
    QVariantList m_services;
    Installer *m_installer;
    QString m_open;
    QVariantMap m_conversation;
    Items m_messages;
    int m_count = 50;
    int m_asked = 0;
    QString m_reach;
    QVariantList m_contacts;
    int m_contactsAsked = 0;
    QVariantMap m_settings;
    bool m_fillWaits = false;
    QString m_opens;
    bool m_looking = false;
    // The conversation whose messages are on their way.
    QString m_loading;
    bool m_loadAgain = false;
    QHash<QString, QDateTime> m_dates;
    // Files being shown, newest last, and where each is.
    QList<std::pair<QString, std::shared_ptr<QFile>>> m_films;
    QElapsedTimer m_typed;
    QString m_typing;
    Calendar *m_calendar;
    QSet<QString> m_inCalendar;
    QTimer m_soon;
    QTimer m_again;
    bool m_restarted = false;
    QTimer m_threadSoon;
};
