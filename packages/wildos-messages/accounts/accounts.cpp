#include "accounts.h"

#include "messenger.h"

#include <QDateTime>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusReply>
#include <QFile>
#include <QJsonDocument>
#include <QProcess>
#include <QSettings>
#include <QTimer>

#include <algorithm>
#include <memory>

using namespace Qt::StringLiterals;

namespace
{
const QString Server = u"org.freedesktop.Notifications"_s;
const QString ServerPath = u"/org/freedesktop/Notifications"_s;
const QString LinkService = u"org.wildos.Link"_s;
const QString LinkPath = u"/org/wildos/Link/Messages"_s;
const QString LinkInterface = u"org.wildos.Link.Messages"_s;
const QString App = u"org.wildos.messages"_s;
const QStringList Known{u"signal"_s, u"telegram"_s};
constexpr int CodeStays = 30000;
// What came while the PC was off counts as unread and pops up nothing.
constexpr qint64 Recent = 10 * 60 * 1000;
const QString NotReachable = u"org.wildos.Messages.Error.NotReachable"_s;
constexpr qint64 LargestFile = 200 * 1024 * 1024;

QString compact(const QJsonArray &list)
{
    return QString::fromUtf8(QJsonDocument(list).toJson(QJsonDocument::Compact));
}

QString compact(const QJsonObject &object)
{
    return QString::fromUtf8(QJsonDocument(object).toJson(QJsonDocument::Compact));
}

QString text(const QJsonObject &object, const char *key)
{
    return object.value(QLatin1String(key)).toString();
}

QString nameOf(const QString &service)
{
    return service == "signal"_L1 ? u"Signal"_s : service == "telegram"_L1 ? u"Telegram"_s : service;
}
}

Accounts::Accounts(const QString &data, const QString &settingsFile, QObject *parent)
    : QObject(parent)
    , m_settingsFile(settingsFile)
    , m_soon(new QTimer(this))
{
    m_soon->setSingleShot(true);
    m_soon->setInterval(30);
    connect(m_soon, &QTimer::timeout, this, [this] {
        count();
        Q_EMIT ConversationsChanged();
    });
    const QStringList connected = QSettings(m_settingsFile, QSettings::IniFormat).value("connected"_L1).toStringList();
    m_connected = QSet<QString>(connected.cbegin(), connected.cend());
    for (const QString &service : Known) {
        auto *messenger = new Messenger(service, data, this);
        m_messengers.insert(service, messenger);
        connect(messenger, &Messenger::event, this, [this, messenger](const QJsonObject &event) { onEvent(messenger, event); });
        connect(messenger, &Messenger::stateChanged, this, [this, messenger] { onState(messenger); });
    }
}

Accounts::~Accounts() = default;

bool Accounts::registerOn(const QString &path)
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.registerObject(path, this, QDBusConnection::ExportAllSlots | QDBusConnection::ExportAllSignals)) {
        return false;
    }
    bus.connect(Server, ServerPath, Server, u"ActionInvoked"_s, this, SLOT(onActionInvoked(uint, QString)));
    bus.connect(Server, ServerPath, Server, u"ActivationToken"_s, this, SLOT(onActivationToken(uint, QString)));
    bus.connect(Server, ServerPath, Server, u"NotificationReplied"_s, this, SLOT(onReplied(uint, QString)));
    bus.connect(Server, ServerPath, Server, u"NotificationClosed"_s, this, SLOT(onClosed(uint, uint)));
    bus.connect(u"org.freedesktop.DBus"_s, u"/org/freedesktop/DBus"_s, u"org.freedesktop.DBus"_s, u"NameOwnerChanged"_s, this,
                SLOT(onNameOwnerChanged(QString, QString, QString)));
    bus.connect(LinkService, LinkPath, LinkInterface, u"SettingsChanged"_s, this, SLOT(loadSettings()));
    loadSettings();
    for (const QString &service : std::as_const(m_connected)) {
        if (Messenger *messenger = m_messengers.value(service)) {
            messenger->start();
        }
    }
    return true;
}

void Accounts::loadSettings()
{
    auto *watcher = new QDBusPendingCallWatcher(
        QDBusConnection::sessionBus().asyncCall(QDBusMessage::createMethodCall(LinkService, LinkPath, LinkInterface, u"Settings"_s)), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *done) {
        if (const QDBusPendingReply<QVariantMap> reply = *done; reply.isValid()) {
            m_show = reply.value().value(u"show"_s, m_show).toString();
            m_hideCodes = reply.value().value(u"hide"_s, m_hideCodes).toBool();
            m_fill = reply.value().value(u"fill"_s, m_fill).toBool();
        }
        done->deleteLater();
    });
}

bool Accounts::idle() const
{
    return m_connected.isEmpty() && std::none_of(m_messengers.cbegin(), m_messengers.cend(), [](const Messenger *m) { return m->running(); });
}

void Accounts::remember()
{
    QSettings(m_settingsFile, QSettings::IniFormat).setValue("connected"_L1, QStringList(m_connected.cbegin(), m_connected.cend()));
    // It starts with the session while there is something to keep signed in,
    // and is asked for by the app otherwise.
    const bool on = !m_connected.isEmpty();
    QDBusMessage call = QDBusMessage::createMethodCall(u"org.freedesktop.systemd1"_s, u"/org/freedesktop/systemd1"_s, u"org.freedesktop.systemd1.Manager"_s,
                                                       on ? u"EnableUnitFiles"_s : u"DisableUnitFiles"_s);
    const QStringList units{u"wildos-messages-accounts.service"_s};
    call.setArguments(on ? QVariantList{units, false, true} : QVariantList{units, false});
    QDBusConnection::sessionBus().asyncCall(call);
}

// Accounts

QString Accounts::Services()
{
    QJsonArray all;
    for (const Messenger *messenger : std::as_const(m_messengers)) {
        QJsonObject one = messenger->state();
        one.remove(u"type"_s);
        one.insert(u"id"_s, messenger->service());
        one.insert(u"title"_s, nameOf(messenger->service()));
        one.insert(u"installed"_s, messenger->installed());
        one.insert(u"connected"_s, m_connected.contains(messenger->service()));
        all.append(one);
    }
    return compact(all);
}

void Accounts::Connect(const QString &service)
{
    if (Messenger *messenger = m_messengers.value(service)) {
        messenger->start();
    }
}

void Accounts::SignIn(const QString &service, const QString &step, const QString &value)
{
    Messenger *messenger = m_messengers.value(service);
    if (!messenger) {
        return;
    }
    if (step == "cancel"_L1) {
        if (!m_connected.contains(service)) {
            messenger->forget();
            Q_EMIT ServicesChanged();
        }
        return;
    }
    messenger->send(u"sign-in"_s, {{u"step"_s, step}, {u"value"_s, value}});
}

void Accounts::Disconnect(const QString &service)
{
    Messenger *messenger = m_messengers.value(service);
    if (!messenger) {
        return;
    }
    if (messenger->ready()) {
        // onState takes the rest away when the service has said goodbye, and
        // this if it never does.
        messenger->send(u"sign-out"_s);
        QTimer::singleShot(8000, messenger, [this, messenger, service] {
            if (m_connected.contains(service) && messenger->state().value("state"_L1) != "signed-out"_L1) {
                messenger->forget();
                onState(messenger);
            }
        });
    } else {
        messenger->forget();
        onState(messenger);
    }
}

void Accounts::onState(Messenger *messenger)
{
    const QString service = messenger->service();
    const QString state = text(messenger->state(), "state");
    if (state == "ready"_L1 && !m_connected.contains(service)) {
        m_connected.insert(service);
        remember();
    } else if (state == "signed-out"_L1 || state.isEmpty()) {
        if (!state.isEmpty()) {
            messenger->forget(messenger->state());
        }
        if (m_connected.remove(service)) {
            remember();
        }
        for (auto it = m_chats.begin(); it != m_chats.end();) {
            if (it.key().startsWith(service + u':')) {
                closePopUps(it.key());
                it = m_chats.erase(it);
            } else {
                ++it;
            }
        }
        changedSoon();
    }
    tellLink();
    Q_EMIT ServicesChanged();
}

// What an engine says

Messenger *Accounts::of(const QString &conversation, QString *chat) const
{
    const qsizetype colon = conversation.indexOf(u':');
    if (colon < 1) {
        return nullptr;
    }
    *chat = conversation.sliced(colon + 1);
    return m_messengers.value(conversation.first(colon));
}

QJsonObject Accounts::dressed(const QString &service, QJsonObject chat) const
{
    const QString id = service + u':' + text(chat, "id");
    chat.insert(u"id"_s, id);
    chat.insert(u"service"_s, service);
    chat.insert(u"name"_s, titled(chat));
    chat.insert(u"draft"_s, m_drafts.value(id));
    return chat;
}

QString Accounts::titled(const QJsonObject &chat) const
{
    if (text(chat, "kind") == "self"_L1) {
        return tr("Notes to yourself");
    }
    const QString name = text(chat, "name");
    return name.isEmpty() ? tr("Deleted account") : name;
}

void Accounts::changedSoon()
{
    if (!m_soon->isActive()) {
        m_soon->start();
    }
}

void Accounts::count()
{
    int unread = 0;
    for (const QJsonObject &chat : std::as_const(m_chats)) {
        unread += chat.value("muted"_L1).toBool() || chat.value("archived"_L1).toBool() ? 0 : chat.value("unread"_L1).toInt();
    }
    if (unread != m_unread) {
        m_unread = unread;
        Q_EMIT UnreadChanged(unread);
        tellLink();
    }
}

void Accounts::tellLink()
{
    // Without a connection here the phone's notifications are all there is.
    QStringList quiet;
    for (const Messenger *messenger : std::as_const(m_messengers)) {
        if (messenger->ready() && messenger->state().value("online"_L1).toBool()) {
            quiet.append(nameOf(messenger->service()));
        }
    }
    QDBusMessage call = QDBusMessage::createMethodCall(LinkService, LinkPath, LinkInterface, u"SetMessengers"_s);
    call.setArguments({m_unread, quiet});
    call.setAutoStartService(false);
    QDBusConnection::sessionBus().asyncCall(call);
}

void Accounts::onEvent(Messenger *messenger, const QJsonObject &event)
{
    const QString service = messenger->service();
    const QString type = text(event, "type");
    const QString conversation = service + u':' + text(event, "chat");
    const QJsonObject message = event.value("message"_L1).toObject();
    if (type == "chats"_L1) {
        for (const QJsonValue &value : event.value("chats"_L1).toArray()) {
            const QJsonObject chat = dressed(service, value.toObject());
            const QString id = text(chat, "id");
            // Read on another device: the pop-up goes here too.
            if (m_chats.value(id).value("unread"_L1).toInt() > 0 && chat.value("unread"_L1).toInt() == 0) {
                closePopUps(id);
            }
            m_chats.insert(id, chat);
        }
        for (const QJsonValue &value : event.value("gone"_L1).toArray()) {
            m_chats.remove(service + u':' + value.toString());
        }
        changedSoon();
    } else if (type == "changed"_L1) {
        Q_EMIT ThreadChanged(conversation);
    } else if (type == "received"_L1) {
        Q_EMIT Received(conversation, text(message, "id"));
        const qint64 age = QDateTime::currentMSecsSinceEpoch() - qint64(message.value("time"_L1).toDouble());
        const bool open = std::any_of(m_open.cbegin(), m_open.cend(), [&conversation](const QString &one) { return one == conversation; });
        // Before the pop-up, which waits for the desktop to draw it.
        if (m_fill && age < Recent && !text(message, "code").isEmpty()) {
            fillIn(conversation, text(message, "code"));
        }
        if (!event.value("quiet"_L1).toBool() && !text(message, "kind").startsWith("note-"_L1) && m_show != "none"_L1 && !open && age < Recent) {
            popUp(conversation, message);
        }
    } else if (type == "failed"_L1) {
        const bool open = std::any_of(m_open.cbegin(), m_open.cend(), [&conversation](const QString &one) { return one == conversation; });
        if (!open) {
            popUpFailed(conversation, message);
        }
    } else if (type == "refused"_L1) {
        Q_EMIT Refused(conversation, text(event, "error"));
    }
}

// Conversations

QString Accounts::Conversations()
{
    QList<QJsonObject> sorted = m_chats.values();
    std::sort(sorted.begin(), sorted.end(), [](const QJsonObject &a, const QJsonObject &b) {
        const bool above = a.value("pinned"_L1).toBool();
        return above != b.value("pinned"_L1).toBool() ? above : a.value("time"_L1).toDouble() > b.value("time"_L1).toDouble();
    });
    QJsonArray list;
    for (const QJsonObject &chat : std::as_const(sorted)) {
        list.append(chat);
    }
    return compact(list);
}

QString Accounts::Thread(const QString &conversation, qlonglong, int count)
{
    QString chat;
    Messenger *messenger = of(conversation, &chat);
    if (!messenger) {
        return compact(QJsonObject());
    }
    setDelayedReply(true);
    const QDBusMessage call = message();
    const QDBusConnection bus = connection();
    messenger->ask(u"history"_s, {{u"chat"_s, chat}, {u"count"_s, count}}, [this, call, bus, messenger, conversation](const QJsonObject &answer) {
        QJsonObject thread = answer.value("thread"_L1).toObject();
        // Not there yet, just after signing in: what the list knows of it.
        thread = thread.isEmpty() ? m_chats.value(conversation) : dressed(messenger->service(), thread);
        bus.send(call.createReply(compact(thread)));
    });
    return {};
}

QString Accounts::Search(const QString &words)
{
    QList<Messenger *> asked;
    for (Messenger *messenger : std::as_const(m_messengers)) {
        if (messenger->ready()) {
            asked.append(messenger);
        }
    }
    if (asked.isEmpty() || words.trimmed().isEmpty()) {
        return compact(QJsonArray());
    }
    setDelayedReply(true);
    const QDBusMessage call = message();
    const QDBusConnection bus = connection();
    const auto left = std::make_shared<qsizetype>(asked.size());
    const auto found = std::make_shared<QJsonArray>();
    for (Messenger *messenger : std::as_const(asked)) {
        messenger->ask(u"search"_s, {{u"words"_s, words.trimmed()}}, [call, bus, left, found, service = messenger->service()](const QJsonObject &answer) {
            for (const QJsonValue &value : answer.value("found"_L1).toArray()) {
                QJsonObject hit = value.toObject();
                hit.insert(u"conversation"_s, QString(service + u':' + text(hit, "chat")));
                hit.insert(u"service"_s, service);
                found->append(hit);
            }
            if (--*left == 0) {
                bus.send(call.createReply(compact(*found)));
            }
        });
    }
    return {};
}

QString Accounts::Contacts()
{
    QList<Messenger *> asked;
    for (Messenger *messenger : std::as_const(m_messengers)) {
        if (messenger->ready()) {
            asked.append(messenger);
        }
    }
    if (asked.isEmpty()) {
        return compact(QJsonArray());
    }
    setDelayedReply(true);
    const QDBusMessage call = message();
    const QDBusConnection bus = connection();
    const auto left = std::make_shared<qsizetype>(asked.size());
    const auto people = std::make_shared<QJsonArray>();
    for (Messenger *messenger : std::as_const(asked)) {
        messenger->ask(u"contacts"_s, {}, [call, bus, left, people, service = messenger->service()](const QJsonObject &answer) {
            for (const QJsonValue &value : answer.value("people"_L1).toArray()) {
                QJsonObject person = value.toObject();
                person.insert(u"service"_s, service);
                people->append(person);
            }
            if (--*left == 0) {
                bus.send(call.createReply(compact(*people)));
            }
        });
    }
    return {};
}

QString Accounts::StartConversation(const QString &service, const QString &person, const QString &)
{
    Messenger *messenger = m_messengers.value(service);
    if (!messenger) {
        return {};
    }
    setDelayedReply(true);
    const QDBusMessage call = message();
    const QDBusConnection bus = connection();
    messenger->ask(u"write-to"_s, {{u"person"_s, person}}, [this, call, bus, service](const QJsonObject &answer) {
        const QJsonObject chat = answer.value("chat"_L1).toObject();
        QString id;
        if (!chat.isEmpty()) {
            const QJsonObject added = dressed(service, chat);
            id = text(added, "id");
            if (!m_chats.contains(id)) {
                m_chats.insert(id, added);
                changedSoon();
            }
        }
        bus.send(call.createReply(id));
    });
    return {};
}

QString Accounts::Send(const QString &conversation, const QString &words, const QStringList &files)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        QJsonArray paths;
        for (const QString &file : files) {
            paths.append(file);
        }
        m_drafts.remove(conversation);
        messenger->send(u"send"_s, {{u"chat"_s, chat}, {u"text"_s, words}, {u"files"_s, paths}});
    }
    return {};
}

void Accounts::SendMore(const QString &conversation, const QString &message)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        QJsonObject request = QJsonDocument::fromJson(message.toUtf8()).object();
        request.insert(u"chat"_s, chat);
        // Something picked goes by itself, and leaves what was being written.
        if (!request.contains("gif"_L1) && !request.contains("sticker"_L1)) {
            m_drafts.remove(conversation);
        }
        messenger->send(u"send"_s, request);
    }
}

void Accounts::Edit(const QString &conversation, const QString &message, const QString &words)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(u"edit"_s, {{u"chat"_s, chat}, {u"message"_s, message}, {u"text"_s, words}});
    }
}

void Accounts::React(const QString &conversation, const QString &message, const QString &emoji, bool on)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(u"react"_s, {{u"chat"_s, chat}, {u"message"_s, message}, {u"emoji"_s, emoji}, {u"on"_s, on}});
    }
}

void Accounts::Typing(const QString &conversation, const QString &what)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(u"typing"_s, {{u"chat"_s, chat}, {u"on"_s, !what.isEmpty()}, {u"voice"_s, what == "voice"_L1}});
    }
}

QString Accounts::passOn(Messenger *messenger, const QString &op, const QJsonObject &request)
{
    if (!messenger || !messenger->ready()) {
        return compact(QJsonObject());
    }
    setDelayedReply(true);
    const QDBusMessage call = message();
    const QDBusConnection bus = connection();
    messenger->ask(op, request, [call, bus](QJsonObject answer) {
        answer.remove("type"_L1);
        answer.remove("n"_L1);
        bus.send(call.createReply(compact(answer)));
    });
    return {};
}

QString Accounts::Can(const QString &conversation, const QString &message)
{
    QString chat;
    Messenger *messenger = of(conversation, &chat);
    return passOn(messenger, u"can"_s, {{u"chat"_s, chat}, {u"message"_s, message}});
}

QString Accounts::Gifs(const QString &conversation, const QString &words)
{
    QString chat;
    Messenger *messenger = of(conversation, &chat);
    return passOn(messenger, u"gifs"_s, {{u"chat"_s, chat}, {u"words"_s, words}});
}

QString Accounts::Stickers(const QString &service)
{
    return passOn(m_messengers.value(service), u"stickers"_s, {});
}

void Accounts::Retry(const QString &conversation, const QString &message)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(u"retry"_s, {{u"chat"_s, chat}, {u"message"_s, message}});
    }
}

void Accounts::MarkRead(const QString &conversation, bool read)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(u"read"_s, {{u"chat"_s, chat}, {u"on"_s, read}});
        if (read) {
            closePopUps(conversation);
        }
    }
}

void Accounts::SetPinned(const QString &conversation, bool on)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(u"pin"_s, {{u"chat"_s, chat}, {u"on"_s, on}});
    }
}

void Accounts::SetMuted(const QString &conversation, bool on)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(u"mute"_s, {{u"chat"_s, chat}, {u"on"_s, on}});
    }
}

void Accounts::SetArchived(const QString &conversation, bool on)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(u"archive"_s, {{u"chat"_s, chat}, {u"on"_s, on}});
    }
}

void Accounts::FetchAgain(const QString &conversation, const QString &message)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(u"again"_s, {{u"chat"_s, chat}, {u"message"_s, message}});
    }
}

void Accounts::SetDraft(const QString &conversation, const QString &words)
{
    if (!m_chats.contains(conversation) || m_drafts.value(conversation) == words) {
        return;
    }
    if (words.isEmpty()) {
        m_drafts.remove(conversation);
    } else {
        m_drafts.insert(conversation, words);
    }
    m_chats[conversation].insert(u"draft"_s, words);
    changedSoon();
}

void Accounts::DeleteMessage(const QString &conversation, const QString &message)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(u"delete"_s, {{u"chat"_s, chat}, {u"message"_s, message}});
    }
}

void Accounts::DeleteForEveryone(const QString &conversation, const QString &message)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(u"delete"_s, {{u"chat"_s, chat}, {u"message"_s, message}, {u"everyone"_s, true}});
    }
}

QDBusUnixFileDescriptor Accounts::File(const QString &conversation, const QString &message, const QString &part)
{
    QString chat;
    Messenger *messenger = of(conversation, &chat);
    if (!messenger) {
        sendErrorReply(NotReachable, u"No such service"_s);
        return {};
    }
    setDelayedReply(true);
    const QDBusMessage call = this->message();
    const QDBusConnection bus = connection();
    messenger->ask(u"file"_s, {{u"chat"_s, chat}, {u"message"_s, message}, {u"part"_s, part}}, [call, bus](const QJsonObject &answer) {
        QFile file(text(answer, "path"));
        const bool there = !file.fileName().isEmpty() && file.open(QIODevice::ReadOnly);
        bus.send(there ? call.createReply(QVariant::fromValue(QDBusUnixFileDescriptor(file.handle()))) : call.createErrorReply(NotReachable, u"Could not fetch it"_s));
    });
    return {};
}

QByteArray Accounts::Attachment(const QString &conversation, const QString &message, const QString &part)
{
    QString chat;
    Messenger *messenger = of(conversation, &chat);
    if (!messenger) {
        return {};
    }
    setDelayedReply(true);
    const QDBusMessage call = this->message();
    const QDBusConnection bus = connection();
    messenger->ask(u"file"_s, {{u"chat"_s, chat}, {u"message"_s, message}, {u"part"_s, part}}, [call, bus](const QJsonObject &answer) {
        QFile file(text(answer, "path"));
        const bool there = !file.fileName().isEmpty() && file.size() <= LargestFile && file.open(QIODevice::ReadOnly);
        bus.send(there ? call.createReply(file.readAll()) : call.createErrorReply(NotReachable, u"Could not fetch it"_s));
    });
    return {};
}

void Accounts::CopyCode(const QString &conversation, const QString &message)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->ask(u"history"_s, {{u"chat"_s, chat}, {u"count"_s, 50}}, [message](const QJsonObject &answer) {
            for (const QJsonValue &value : answer.value("thread"_L1).toObject().value("messages"_L1).toArray()) {
                const QJsonObject one = value.toObject();
                if (text(one, "id") != message || text(one, "code").isEmpty()) {
                    continue;
                }
                // wildos-link's clipboard, which leaves it out of the history
                // and clears it after half a minute.
                QDBusMessage copy = QDBusMessage::createMethodCall(LinkService, LinkPath, LinkInterface, u"CopyHere"_s);
                copy.setArguments({text(one, "code")});
                QDBusConnection::sessionBus().asyncCall(copy);
            }
        });
    }
}

void Accounts::SetOpen(const QString &conversation)
{
    const QString who = calledFromDBus() ? message().service() : QString();
    QString chat;
    Messenger *messenger = of(conversation, &chat);
    for (Messenger *one : std::as_const(m_messengers)) {
        one->send(u"open"_s, {{u"chat"_s, one == messenger ? chat : QString()}});
    }
    if (messenger) {
        m_open.insert(who, conversation);
        closePopUps(conversation);
    } else {
        m_open.remove(who);
    }
}

void Accounts::onNameOwnerChanged(const QString &name, const QString &, const QString &after)
{
    if (name == LinkService && !after.isEmpty()) {
        tellLink();
        loadSettings();
    }
    if (after.isEmpty() && m_open.remove(name)) {
        for (Messenger *one : std::as_const(m_messengers)) {
            one->send(u"open"_s, {{u"chat"_s, QString()}});
        }
    }
}

void Accounts::SponsorSeen(const QString &conversation, const QString &message, bool opened)
{
    QString chat;
    if (Messenger *messenger = of(conversation, &chat)) {
        messenger->send(opened ? u"sponsor-open"_s : u"sponsor-seen"_s, {{u"chat"_s, chat}, {u"message"_s, message}});
    }
}

// Pop-ups

QString Accounts::worded(const QJsonObject &message) const
{
    const QString words = text(message, "text");
    const QString kind = text(message, "kind");
    if (!words.isEmpty() && kind != "sticker"_L1) {
        return words;
    }
    return kind == "picture"_L1 ? tr("Picture")
        : kind == "video"_L1    ? tr("Video")
        : kind == "voice"_L1    ? tr("Voice message")
        : kind == "gif"_L1      ? tr("GIF")
        : kind == "sticker"_L1  ? (words.isEmpty() ? tr("Sticker") : tr("%1 Sticker", "an emoji, then the word").arg(words))
        : kind == "place"_L1    ? tr("Location")
        : kind == "contact"_L1  ? tr("Contact")
        : kind == "poll"_L1     ? tr("Poll")
        : kind == "call"_L1     ? tr("Call")
        : kind == "file"_L1     ? tr("File")
                                : tr("New message");
}

void Accounts::popUp(const QString &conversation, const QJsonObject &message, bool reveal, uint replaces)
{
    const QJsonObject chat = m_chats.value(conversation);
    const bool code = message.value("sensitive"_L1).toBool();
    const QString name = text(chat, "name");
    QString body = worded(message);
    if (const QString by = text(message, "by"); !by.isEmpty()) {
        body = tr("%1: %2", "who wrote it in a group, and the message").arg(by, body);
    }
    if (m_show == "name"_L1 && !reveal) {
        body = tr("New message");
    } else if (code && m_hideCodes && !reveal) {
        body = tr("Your sign-in code is hidden");
    }
    QStringList actions{u"default"_s, tr("Open")};
    QVariantMap hints{
        {u"desktop-entry"_s, App},
        {u"x-kde-origin-name"_s, nameOf(text(chat, "service"))},
        {u"category"_s, u"im.received"_s},
        // Never sent on to another linked PC, which has its own account.
        {u"x-wildos-link"_s, true},
    };
    if (code) {
        if (m_hideCodes && !reveal) {
            actions << u"show"_s << tr("Show");
        }
        actions << u"copy"_s << tr("Copy code");
        hints.insert(u"resident"_s, true);
    } else {
        actions << u"read"_s << tr("Mark as read");
        if (!chat.value("locked"_L1).toBool()) {
            actions << u"inline-reply"_s << tr("Reply");
            hints.insert(u"x-kde-reply-placeholder-text"_s, tr("Reply to %1").arg(name));
            hints.insert(u"x-kde-reply-submit-button-text"_s, tr("Send"));
        }
    }
    QDBusInterface server(Server, ServerPath, Server);
    const QDBusReply<uint> reply = server.call(u"Notify"_s, tr("Messages"), replaces, u"wildos-messages"_s, name, body.toHtmlEscaped(), actions, hints, code ? CodeStays : -1);
    if (reply.isValid() && reply.value()) {
        m_shown.insert(reply.value(), {conversation, message, code ? u"code"_s : u"text"_s, {}});
    }
}

void Accounts::popUpFailed(const QString &conversation, const QJsonObject &message)
{
    QDBusInterface server(Server, ServerPath, Server);
    const QDBusReply<uint> reply = server.call(u"Notify"_s, tr("Messages"), 0u, u"wildos-messages"_s, text(m_chats.value(conversation), "name"),
                                               tr("Your message was not sent"), QStringList{u"default"_s, tr("Open"), u"retry"_s, tr("Try again")},
                                               QVariantMap{{u"desktop-entry"_s, App}, {u"x-wildos-link"_s, true}}, -1);
    if (reply.isValid() && reply.value()) {
        m_shown.insert(reply.value(), {conversation, message, u"failed"_s, {}});
    }
}

// Into the box that waits for it (wildos-shell's codefill). The message
// counts as read once it is there.
void Accounts::fillIn(const QString &conversation, const QString &code)
{
    QDBusMessage call = QDBusMessage::createMethodCall(u"org.wildos.CodeFill"_s, u"/org/wildos/CodeFill"_s, u"org.wildos.CodeFill"_s, u"Fill"_s);
    call.setArguments({code});
    call.setAutoStartService(false);
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(call, 90 * 1000), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, conversation](QDBusPendingCallWatcher *done) {
        if (const QDBusPendingReply<bool> reply = *done; reply.isValid() && reply.value()) {
            MarkRead(conversation, true);
        }
        done->deleteLater();
    });
}

void Accounts::closePopUps(const QString &conversation)
{
    for (auto it = m_shown.begin(); it != m_shown.end();) {
        if (it->conversation == conversation) {
            const uint id = it.key();
            it = m_shown.erase(it);
            QDBusInterface(Server, ServerPath, Server).call(QDBus::NoBlock, u"CloseNotification"_s, id);
        } else {
            ++it;
        }
    }
}

void Accounts::onActivationToken(uint id, const QString &token)
{
    if (const auto it = m_shown.find(id); it != m_shown.end()) {
        it->token = token;
    }
}

void Accounts::onActionInvoked(uint id, const QString &key)
{
    const auto it = m_shown.constFind(id);
    if (it == m_shown.cend()) {
        return;
    }
    const Shown shown = it.value();
    if (key == "default"_L1) {
        openApp(shown.conversation, shown.token);
        closePopUps(shown.conversation);
    } else if (key == "read"_L1) {
        MarkRead(shown.conversation, true);
    } else if (key == "copy"_L1) {
        CopyCode(shown.conversation, text(shown.message, "id"));
        MarkRead(shown.conversation, true);
    } else if (key == "show"_L1) {
        popUp(shown.conversation, shown.message, true, id);
    } else if (key == "retry"_L1) {
        Retry(shown.conversation, text(shown.message, "id"));
    }
}

void Accounts::onReplied(uint id, const QString &words)
{
    const auto it = m_shown.constFind(id);
    if (it == m_shown.cend() || it->kind != "text"_L1 || words.trimmed().isEmpty()) {
        return;
    }
    const QString conversation = it->conversation;
    Send(conversation, words.trimmed(), {});
    MarkRead(conversation, true);
}

void Accounts::onClosed(uint id, uint)
{
    m_shown.remove(id);
}

void Accounts::openApp(const QString &conversation, const QString &token) const
{
    QProcess app;
    app.setProgram(u"wildos-messages"_s);
    app.setArguments({u"--open"_s, conversation});
    QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
    if (!token.isEmpty()) {
        environment.insert(u"XDG_ACTIVATION_TOKEN"_s, token);
    }
    app.setProcessEnvironment(environment);
    app.startDetached();
}
