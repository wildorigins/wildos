#include "phone.h"

#include "calendar.h"
#include "datefinder.h"
#include "emoji.h"
#include "installer.h"
#include "source.h"
#include "whatsapp.h"

#include <QClipboard>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusError>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusServiceWatcher>
#include <QDBusUnixFileDescriptor>
#include <QDesktopServices>
#include <QDir>
#include <QGuiApplication>
#include <QImage>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMimeData>
#include <QProcess>
#include <QRegularExpression>
#include <QSaveFile>
#include <QSettings>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTemporaryFile>
#include <QUrl>

#include <algorithm>
#include <memory>

#include <fcntl.h>

using namespace Qt::StringLiterals;

namespace
{
// The most messages of one conversation that are shown.
constexpr int Most = 10000;
// Two messages by the same person closer than this share one time.
constexpr qint64 Together = 5 * 60 * 1000;
// Not one of the accounts service's: it is a page, with a tab of its own.
const QString WebChats = u"whatsapp"_s;

template<typename Then>
void when(const QDBusPendingCall &call, QObject *context, Then then)
{
    auto *watcher = new QDBusPendingCallWatcher(call, context);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, context, [then](QDBusPendingCallWatcher *done) {
        then(done);
        done->deleteLater();
    });
}

QVariantMap mapOf(const QString &json)
{
    return QJsonDocument::fromJson(json.toUtf8()).object().toVariantMap();
}

QVariantList listOf(const QString &json)
{
    return QJsonDocument::fromJson(json.toUtf8()).array().toVariantList();
}

QDate dayOf(const QVariantMap &message)
{
    return QDateTime::fromMSecsSinceEpoch(message.value(u"time"_s).toLongLong()).date();
}

// Its name, then with a number where one is there already.
QString freePath(const QString &folder, QString name)
{
    name = QFileInfo(name).fileName();
    const QFileInfo info(name);
    QString path = folder + u'/' + name;
    for (int i = 2; QFileInfo::exists(path); ++i) {
        path = folder + u'/' + info.completeBaseName() + u" ("_s + QString::number(i) + u')' + (info.suffix().isEmpty() ? QString() : u'.' + info.suffix());
    }
    return path;
}
}

Phone::Phone(QObject *parent)
    : QObject(parent)
    , m_installer(new Installer(this))
    , m_calendar(new Calendar(this))
{
    const QSettings settings;
    m_opens = settings.value("opens"_L1, u"last"_s).toString();
    const QStringList kept = settings.value("inCalendar"_L1).toStringList();
    m_inCalendar = QSet<QString>(kept.cbegin(), kept.cend());
    m_soon.setSingleShot(true);
    m_soon.setInterval(30);
    connect(&m_soon, &QTimer::timeout, this, &Phone::loadConversations);
    m_threadSoon.setSingleShot(true);
    m_threadSoon.setInterval(15);
    connect(&m_threadSoon, &QTimer::timeout, this, &Phone::loadThread);
    connect(m_calendar, &Calendar::added, this, [this](const QString &message, const QDateTime &start, bool ok) {
        if (ok) {
            Q_EMIT said(u"calendar"_s, start);
            m_inCalendar.insert(message);
            QSettings().setValue("inCalendar"_L1, QStringList(m_inCalendar.cbegin(), m_inCalendar.cend()));
            loadThread();
        } else {
            Q_EMIT said(u"calendar-failed"_s);
        }
    });
    connect(m_installer, &Installer::changed, this, &Phone::installingChanged);
    connect(m_installer, &Installer::finished, this, [this](const QString &service, bool ok) {
        if (ok) {
            when(ask(MessengerSource, u"Connect"_s, {service}, true), this, [this](QDBusPendingCall *) { loadServices(); });
        } else {
            Q_EMIT said(u"not-installed"_s);
        }
    });
    listen();
}

Phone *Phone::instance()
{
    static auto *phone = new Phone(qApp);
    return phone;
}

Phone *Phone::create(QQmlEngine *, QJSEngine *)
{
    QJSEngine::setObjectOwnership(instance(), QJSEngine::CppOwnership);
    return instance();
}

void Phone::listen()
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    for (const Source &source : {TextSource, MessengerSource}) {
        bus.connect(source.service, source.path, source.interface, u"ConversationsChanged"_s, &m_soon, SLOT(start()));
        bus.connect(source.service, source.path, source.interface, u"ThreadChanged"_s, this, SLOT(onThreadChanged(QString)));
        bus.connect(source.service, source.path, source.interface, u"Received"_s, this, SLOT(onReceived(QString, QString)));
    }
    bus.connect(TextSource.service, TextSource.path, TextSource.interface, u"PhonesChanged"_s, this, SLOT(loadPhones()));
    bus.connect(TextSource.service, TextSource.path, TextSource.interface, u"SettingsChanged"_s, this, SLOT(loadSettings()));
    bus.connect(MessengerSource.service, MessengerSource.path, MessengerSource.interface, u"ServicesChanged"_s, this, SLOT(loadServices()));
    bus.connect(MessengerSource.service, MessengerSource.path, MessengerSource.interface, u"Refused"_s, this, SLOT(onRefused(QString, QString)));
    // Either restarts with an update; everything is asked again.
    auto *watcher = new QDBusServiceWatcher(TextSource.service, bus, QDBusServiceWatcher::WatchForRegistration, this);
    watcher->addWatchedService(MessengerSource.service);
    connect(watcher, &QDBusServiceWatcher::serviceRegistered, this, &Phone::loadAll);
    m_again.setSingleShot(true);
    m_again.setInterval(2000);
    connect(&m_again, &QTimer::timeout, this, &Phone::loadAll);
    loadAll();
}

void Phone::loadAll()
{
    loadPhones();
    loadServices();
    loadConversations();
    loadSettings();
    loadThread();
    tellLooking();
}

QDBusPendingCall Phone::ask(const Source &source, const QString &method, const QVariantList &arguments, bool wake) const
{
    QDBusMessage call = QDBusMessage::createMethodCall(source.service, source.path, source.interface, method);
    call.setArguments(arguments);
    // With no messenger connected theirs is not running, and only what needs
    // it starts it.
    call.setAutoStartService(wake);
    return QDBusConnection::sessionBus().asyncCall(call, 70000);
}

QDBusPendingCall Phone::askLink(const QString &method, const QVariantList &arguments) const
{
    return ask(TextSource, method, arguments, true);
}

void Phone::loadComputers()
{
    when(askLink(u"Computers"_s), this, [this](QDBusPendingCall *call) {
        const QDBusPendingReply<QString> reply = *call;
        if (reply.isValid()) {
            m_computers = listOf(reply.value());
            Q_EMIT phonesChanged();
        }
    });
}

void Phone::shareWith(const QString &computer, bool on)
{
    askLink(u"ShareWith"_s, {computer, on});
}

void Phone::loadPhones()
{
    loadComputers();
    when(askLink(u"Phones"_s), this, [this](QDBusPendingCall *call) {
        const QDBusPendingReply<QString> reply = *call;
        if (!reply.isValid()) {
            // Not an answer that there is no phone.
            linkMissing(reply.error());
            return;
        }
        m_phones = listOf(reply.value());
        m_ready = true;
        Q_EMIT phonesChanged();
    });
}

void Phone::linkMissing(const QDBusError &error)
{
    // Since the update that brought Messages the link has not been started
    // again, and the one that runs does not know of it. Once is enough.
    if (!m_restarted && (error.type() == QDBusError::UnknownObject || error.type() == QDBusError::UnknownInterface || error.type() == QDBusError::UnknownMethod)) {
        m_restarted = true;
        QDBusMessage restart = QDBusMessage::createMethodCall(u"org.freedesktop.systemd1"_s, u"/org/freedesktop/systemd1"_s,
                                                              u"org.freedesktop.systemd1.Manager"_s, u"TryRestartUnit"_s);
        restart.setArguments({u"wildos-link.service"_s, u"replace"_s});
        QDBusConnection::sessionBus().asyncCall(restart);
    }
    m_again.start();
}

QVariantMap Phone::phone() const
{
    const QString wanted = m_conversation.value(u"device"_s).toString();
    QVariantMap best;
    for (const QVariant &value : m_phones) {
        const QVariantMap phone = value.toMap();
        if (phone.value(u"id"_s) == wanted) {
            return phone;
        }
        if (best.isEmpty() || (phone.value(u"connected"_s).toBool() && !best.value(u"connected"_s).toBool())) {
            best = phone;
        }
    }
    return best;
}

void Phone::loadServices()
{
    when(ask(MessengerSource, u"Services"_s, {}, true), this, [this](QDBusPendingCall *call) {
        const QDBusPendingReply<QString> reply = *call;
        if (!reply.isValid()) {
            return;
        }
        m_services = listOf(reply.value());
        const bool web = WhatsApp::instance()->connected();
        m_services.append(QVariantMap{{u"id"_s, WebChats}, {u"title"_s, u"WhatsApp"_s}, {u"installed"_s, true},
                                      {u"connected"_s, web}, {u"state"_s, web ? u"ready"_s : u"begin"_s}, {u"online"_s, true}, {u"web"_s, true}});
        if (m_open.contains(u':') && m_conversation.isEmpty()) {
            loadThread();
        }
        Q_EMIT servicesChanged();
        // The tab of one that is not connected has no chats to show.
        if (std::any_of(m_services.cbegin(), m_services.cend(), [this](const QVariant &value) {
                const QVariantMap service = value.toMap();
                return service.value(u"id"_s) == m_filter && !service.value(u"connected"_s).toBool();
            })) {
            setFilter(u"all"_s);
        }
    });
}

bool Phone::mixed() const
{
    return std::any_of(m_services.cbegin(), m_services.cend(), [](const QVariant &service) { return service.toMap().value(u"connected"_s).toBool(); });
}

void Phone::setFilter(const QString &filter)
{
    if (m_filter != filter) {
        m_filter = filter;
        Q_EMIT filterChanged();
        list();
    }
}

QString Phone::installing() const
{
    return m_installer->service();
}

int Phone::installed() const
{
    return m_installer->percent();
}

void Phone::loadConversations()
{
    const auto into = [this](const Source &source, QList<QVariantMap> Phone::*where, bool texts) {
        when(ask(source, u"Conversations"_s, {}, texts), this, [this, where, texts](QDBusPendingCall *call) {
            const QDBusPendingReply<QString> reply = *call;
            // No answer from the messengers' service is that there are none.
            if (!reply.isValid() && texts) {
                return;
            }
            QList<QVariantMap> items;
            const QVariantList all = listOf(reply.isValid() ? reply.value() : QString());
            for (const QVariant &value : all) {
                items.append(value.toMap());
            }
            this->*where = items;
            list();
        });
    };
    into(TextSource, &Phone::m_texts, true);
    into(MessengerSource, &Phone::m_chats, false);
}

QVariantList Phone::everyConversation() const
{
    QVariantList items;
    for (const QList<QVariantMap> *from : {&m_texts, &m_chats}) {
        for (const QVariantMap &conversation : *from) {
            if (m_filter == "all"_L1 || m_filter == conversation.value(u"service"_s, u"sms"_s).toString()) {
                items.append(conversation);
            }
        }
    }
    return items;
}

void Phone::setInArchive(bool on)
{
    if (m_inArchive != on) {
        m_inArchive = on;
        list();
    }
}

void Phone::list()
{
    QList<QVariantMap> items;
    QList<QVariantMap> archived;
    int unread = 0;
    const QVariantList all = everyConversation();
    for (const QVariant &value : all) {
        const QVariantMap conversation = value.toMap();
        const bool away = conversation.value(u"archived"_s).toBool();
        (away ? archived : items).append(conversation);
        unread += away ? conversation.value(u"unread"_s).toInt() : 0;
    }
    m_archive = {{u"count"_s, archived.size()}, {u"unread"_s, unread}};
    m_inArchive = m_inArchive && !archived.isEmpty();
    if (m_inArchive) {
        items = archived;
    }
    std::stable_sort(items.begin(), items.end(), [](const QVariantMap &a, const QVariantMap &b) {
        const bool above = a.value(u"pinned"_s).toBool();
        return above != b.value(u"pinned"_s).toBool() ? above : a.value(u"time"_s).toLongLong() > b.value(u"time"_s).toLongLong();
    });
    m_conversations.set(items);
    // Who is there and who writes, which comes without a message.
    if (const QVariantMap *now = known(m_open)) {
        bool changed = false;
        for (const QString &live : {u"typing"_s, u"here"_s, u"seen"_s, u"photo"_s, u"muted"_s, u"pinned"_s, u"archived"_s}) {
            if (now->contains(live) && m_conversation.value(live) != now->value(live)) {
                m_conversation.insert(live, now->value(live));
                changed = true;
            }
        }
        if (changed) {
            Q_EMIT conversationChanged();
        }
    }
    Q_EMIT conversationsChanged();
}

const QVariantMap *Phone::known(const QString &conversation) const
{
    for (const QList<QVariantMap> *from : {&m_texts, &m_chats}) {
        for (const QVariantMap &one : *from) {
            if (one.value(u"id"_s) == conversation) {
                return &one;
            }
        }
    }
    return nullptr;
}

int Phone::unread() const
{
    int total = 0;
    for (const QList<QVariantMap> *from : {&m_texts, &m_chats}) {
        for (const QVariantMap &conversation : *from) {
            total += conversation.value(u"muted"_s).toBool() || conversation.value(u"archived"_s).toBool() ? 0 : conversation.value(u"unread"_s).toInt();
        }
    }
    return total;
}

void Phone::setOpen(const QString &conversation)
{
    if (m_open == conversation) {
        return;
    }
    m_open = conversation;
    m_count = 50;
    m_loading.clear();
    m_loadAgain = false;
    m_dates.clear();
    m_reach.clear();
    // What the list knows of it, so its name is there at once.
    const QVariantMap *about = known(conversation);
    m_conversation = about ? *about : QVariantMap();
    m_messages.set({});
    Q_EMIT openChanged();
    Q_EMIT conversationChanged();
    Q_EMIT phonesChanged();
    loadThread();
    tellLooking();
}

void Phone::setLooking(bool looking)
{
    if (m_looking != looking) {
        m_looking = looking;
        Q_EMIT lookingChanged();
        tellLooking();
    }
}

void Phone::tellLooking()
{
    // The one that does not have it hears that nothing of its own is open.
    for (const Source &source : {TextSource, MessengerSource}) {
        const bool its = m_looking && !m_open.isEmpty() && sourceOf(m_open).service == source.service;
        ask(source, u"SetOpen"_s, {its ? m_open : QString()});
    }
    if (m_looking && !m_open.isEmpty()) {
        markRead(m_open, true);
    }
}

// A messenger's chat that will not come: its account is not connected, or is
// and does not have it. One still signing in may have it in a moment.
bool Phone::gone(const QString &conversation) const
{
    for (const QVariant &value : m_services) {
        const QVariantMap service = value.toMap();
        if (conversation.startsWith(service.value(u"id"_s).toString() + u':')) {
            return !service.value(u"connected"_s).toBool() || service.value(u"state"_s) == u"ready"_s;
        }
    }
    return false;
}

void Phone::loadThread()
{
    if (m_open.isEmpty()) {
        return;
    }
    // One at a time. Asking again while the first is on its way would throw
    // its answer away, for as long as someone keeps scrolling.
    if (m_loading == m_open) {
        m_loadAgain = true;
        return;
    }
    m_loading = m_open;
    m_loadAgain = false;
    const int asked = ++m_asked;
    when(ask(sourceOf(m_open), u"Thread"_s, {m_open, qlonglong(0), m_count}), this, [this, asked](QDBusPendingCall *call) {
        const QDBusPendingReply<QString> reply = *call;
        if (asked != m_asked) {
            return;
        }
        m_loading.clear();
        if (m_loadAgain) {
            QMetaObject::invokeMethod(this, &Phone::loadThread, Qt::QueuedConnection);
        }
        if (!reply.isValid()) {
            return;
        }
        QVariantMap thread = mapOf(reply.value());
        if (thread.isEmpty() && gone(m_open)) {
            // From an old pop-up, of an account that is not connected any more.
            setOpen({});
            return;
        }
        const QVariantList messages = thread.take(u"messages"_s).toList();
        QList<QVariantMap> items;
        for (qsizetype i = 0; i < messages.size(); ++i) {
            QVariantMap message = messages.at(i).toMap();
            const QVariantMap before = i > 0 ? messages.at(i - 1).toMap() : QVariantMap();
            const QVariantMap after = i + 1 < messages.size() ? messages.at(i + 1).toMap() : QVariantMap();
            const auto apart = [](const QVariantMap &one, const QVariantMap &two) {
                return one.isEmpty() || two.isEmpty() || one.value(u"out"_s) != two.value(u"out"_s) || one.value(u"by"_s) != two.value(u"by"_s)
                    || two.value(u"time"_s).toLongLong() - one.value(u"time"_s).toLongLong() > Together || dayOf(one) != dayOf(two);
            };
            message.insert(u"newDay"_s, before.isEmpty() || dayOf(before) != dayOf(message));
            message.insert(u"first"_s, apart(before, message));
            // Each message still under way, or that failed, says so itself.
            const QString state = message.value(u"state"_s).toString();
            message.insert(u"last"_s, apart(message, after) || (!state.isEmpty() && state != after.value(u"state"_s).toString()));
            if (!message.value(u"out"_s).toBool() && !message.value(u"sensitive"_s).toBool()) {
                const QString text = message.value(u"text"_s).toString();
                const QString key = message.value(u"id"_s).toString() + u'\n' + text;
                auto found = m_dates.constFind(key);
                if (found == m_dates.constEnd()) {
                    found = m_dates.insert(key, DateFinder::find(text, QDateTime::fromMSecsSinceEpoch(message.value(u"time"_s).toLongLong()), QLocale()));
                }
                const QDateTime when = *found;
                message.insert(u"when"_s, when);
                message.insert(u"inCalendar"_s, m_inCalendar.contains(message.value(u"id"_s).toString()));
            }
            items.prepend(message);
        }
        m_messages.set(items);
        m_conversation = thread;
        Q_EMIT conversationChanged();
        if (!m_reach.isEmpty()) {
            const int row = m_messages.rowOf(m_reach);
            if (row >= 0 || !more() || m_count >= Most) {
                m_reach.clear();
                if (row >= 0) {
                    Q_EMIT found(row);
                }
            } else {
                m_count = Most;
                loadThread();
            }
        }
    });
}

void Phone::onThreadChanged(const QString &conversation)
{
    if (conversation == m_open) {
        m_threadSoon.start();
    }
}

void Phone::onReceived(const QString &conversation, const QString &message)
{
    if (conversation == m_open) {
        Q_EMIT arrived(message);
        if (m_looking) {
            markRead(conversation, true);
        }
    }
}

void Phone::loadMore()
{
    if (m_loading == m_open) {
        return;
    }
    if (more() && m_messages.count() >= m_count && m_count < Most) {
        // Twice as far each time: the old end of a long one is not a
        // hundred steps away.
        m_count = std::min(Most, m_count + std::max(100, m_count));
        loadThread();
    } else if (more() && m_count < Most) {
        // Short of what was asked for: the phone has been asked for the
        // rest, which comes as a change.
        loadThread();
    }
}

void Phone::reach(const QString &message)
{
    m_reach = message;
    loadThread();
}

void Phone::send(const QString &text, const QStringList &files, const QVariantMap &more)
{
    if (m_open.isEmpty()) {
        return;
    }
    QStringList paths;
    for (const QString &file : files) {
        paths.append(file.startsWith("file:"_L1) ? QUrl(file).toLocalFile() : file);
    }
    if (!more.isEmpty() && m_open.contains(u':')) {
        QJsonObject message = QJsonObject::fromVariantMap(more);
        message.insert(u"text"_s, text);
        message.insert(u"files"_s, QJsonArray::fromStringList(paths));
        ask(MessengerSource, u"SendMore"_s, {m_open, QString::fromUtf8(QJsonDocument(message).toJson(QJsonDocument::Compact))});
    } else {
        ask(sourceOf(m_open), u"Send"_s, {m_open, text, paths});
    }
    // A message that arrives ends it for the others by itself.
    m_typing.clear();
}

void Phone::edit(const QString &message, const QString &text)
{
    ask(MessengerSource, u"Edit"_s, {m_open, message, text});
    m_typing.clear();
}

void Phone::react(const QString &message, const QString &emoji, bool on)
{
    ask(MessengerSource, u"React"_s, {m_open, message, emoji, on});
}

void Phone::typing(const QString &what)
{
    // The others see it for a few seconds each time it is said.
    if (!m_open.contains(u':') || (what == m_typing && (what.isEmpty() || (m_typed.isValid() && m_typed.elapsed() < 4000)))) {
        return;
    }
    m_typing = what;
    m_typed.start();
    ask(MessengerSource, u"Typing"_s, {m_open, what});
}

void Phone::answerWith(const QDBusPendingCall &call, const QJSValue &answer)
{
    when(call, this, [this, answer](QDBusPendingCall *done) {
        const QDBusPendingReply<QString> reply = *done;
        if (QJSEngine *engine = qjsEngine(this); engine && answer.isCallable()) {
            answer.call({engine->toScriptValue(reply.isValid() ? mapOf(reply.value()) : QVariantMap())});
        }
    });
}

void Phone::can(const QString &message, const QJSValue &answer)
{
    if (m_open.contains(u':')) {
        answerWith(ask(MessengerSource, u"Can"_s, {m_open, message}), answer);
    } else if (QJSEngine *engine = qjsEngine(this)) {
        answer.call({engine->toScriptValue(QVariantMap())});
    }
}

void Phone::gifs(const QString &words, const QJSValue &answer)
{
    answerWith(ask(MessengerSource, u"Gifs"_s, {m_open, words}), answer);
}

void Phone::stickers(const QJSValue &answer)
{
    answerWith(ask(MessengerSource, u"Stickers"_s, {m_open.section(u':', 0, 0)}), answer);
}

QString Phone::picture(const QString &conversation, const QString &message, const QString &part, bool round)
{
    if (conversation.isEmpty() || part.isEmpty()) {
        return {};
    }
    QStringList ids{conversation, message.isEmpty() ? u"-"_s : message, part};
    if (round) {
        ids.append(u"round"_s);
    }
    for (QString &id : ids) {
        id = QString::fromLatin1(QUrl::toPercentEncoding(id));
    }
    return u"image://phone/"_s + ids.join(u'/');
}

void Phone::openFile(const QString &conversation, const QString &message, const QString &part, const Opened &then)
{
    const QVariantList ids{conversation, message.isEmpty() ? u"-"_s : message, part};
    if (conversation.contains(u':')) {
        // Opened by the service, so nothing of it is copied on the way.
        when(ask(MessengerSource, u"File"_s, ids), this, [then](QDBusPendingCall *call) {
            const QDBusPendingReply<QDBusUnixFileDescriptor> reply = *call;
            auto file = std::make_shared<QFile>();
            const int own = reply.isValid() ? ::fcntl(reply.value().fileDescriptor(), F_DUPFD_CLOEXEC, 3) : -1;
            const bool there = own >= 0 && file->open(own, QIODevice::ReadOnly, QFileDevice::AutoCloseHandle);
            then(there ? file : nullptr);
        });
        return;
    }
    when(ask(TextSource, u"Attachment"_s, ids), this, [then](QDBusPendingCall *call) {
        const QDBusPendingReply<QByteArray> reply = *call;
        auto file = std::make_shared<QTemporaryFile>();
        const bool there = reply.isValid() && !reply.value().isEmpty() && file->open() && file->write(reply.value()) == reply.value().size() && file->flush();
        file->seek(0);
        then(there ? std::shared_ptr<QFile>(file) : nullptr);
    });
}

void Phone::film(const QString &conversation, const QString &message, const QString &part, const QJSValue &answer)
{
    const QString key = conversation + u'/' + message + u'/' + part;
    const auto tell = [this, answer](const std::shared_ptr<QFile> &file) {
        const QUrl address = file ? QUrl::fromLocalFile(u"/proc/self/fd/"_s + QString::number(file->handle())) : QUrl();
        if (QJSEngine *engine = qjsEngine(this); engine && answer.isCallable()) {
            answer.call({engine->toScriptValue(address)});
        }
    };
    for (const auto &[known, file] : std::as_const(m_films)) {
        if (known == key) {
            tell(file);
            return;
        }
    }
    openFile(conversation, message, part, [this, key, tell](const std::shared_ptr<QFile> &file) {
        if (file) {
            m_films.append({key, file});
            // What plays has it open for itself by then.
            while (m_films.size() > 64) {
                m_films.removeFirst();
            }
        }
        tell(file);
    });
}

void Phone::packRecording(const QUrl &file, const QString &ending)
{
    const QString from = file.toLocalFile();
    const QString to = from.section(u'.', 0, -2) + u'.' + ending;
    const QStringList kind = ending == "ogg"_L1 ? QStringList{u"-c:a"_s, u"libopus"_s, u"-application"_s, u"voip"_s}
                                                : QStringList{u"-c:a"_s, u"aac"_s, u"-movflags"_s, u"+faststart"_s};
    auto *ffmpeg = new QProcess(this);
    const auto over = [this, ffmpeg, file, to](bool well) {
        ffmpeg->deleteLater();
        dropRecording(file);
        const QUrl made = QUrl::fromLocalFile(to);
        if (!well) {
            dropRecording(made);
        }
        Q_EMIT packed(well ? made : QUrl(), file);
    };
    connect(ffmpeg, &QProcess::finished, this, [over](int code, QProcess::ExitStatus status) {
        over(code == 0 && status == QProcess::NormalExit);
    });
    connect(ffmpeg, &QProcess::errorOccurred, this, [over](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            over(false);
        }
    });
    ffmpeg->start(u"ffmpeg"_s, QStringList{u"-nostdin"_s, u"-v"_s, u"error"_s, u"-y"_s, u"-i"_s, from} + kind + QStringList{u"-b:a"_s, u"32k"_s, u"-ac"_s, u"1"_s, to});
}

QString Phone::recordingPath(const QString &ending) const
{
    // Kept until the engine has sent it, which can be once back online.
    const QString folder = QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + u"/voice"_s;
    QDir().mkpath(folder);
    QFile::setPermissions(folder, QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner);
    const QDateTime old = QDateTime::currentDateTime().addDays(-7);
    for (const QFileInfo &file : QDir(folder).entryInfoList(QDir::Files)) {
        if (file.lastModified() < old) {
            QFile::remove(file.filePath());
        }
    }
    return folder + u'/' + QString::number(QDateTime::currentMSecsSinceEpoch()) + u'.' + ending;
}

void Phone::dropRecording(const QUrl &file) const
{
    if (file.toLocalFile().startsWith(QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + u"/voice/"_s)) {
        QFile::remove(file.toLocalFile());
    }
}

QVariantList Phone::emoji()
{
    return Emoji::groups();
}

QStringList Phone::findEmoji(const QString &words)
{
    return Emoji::find(words);
}

QStringList Phone::recentEmoji() const
{
    return QSettings().value("emoji"_L1, QStringList{u"😀"_s, u"😂"_s, u"😍"_s, u"👍"_s, u"👏"_s, u"🙏"_s, u"🎉"_s, u"❤️"_s, u"🔥"_s}).toStringList();
}

void Phone::usedEmoji(const QString &emoji) const
{
    QStringList recent = recentEmoji();
    recent.removeAll(emoji);
    recent.prepend(emoji);
    QSettings().setValue("emoji"_L1, recent.first(std::min<qsizetype>(recent.size(), 27)));
}

void Phone::retry(const QString &message)
{
    ask(sourceOf(m_open), u"Retry"_s, {m_open, message});
}

void Phone::markRead(const QString &conversation, bool read)
{
    ask(sourceOf(conversation), u"MarkRead"_s, {conversation, read});
}

void Phone::setPinned(const QString &conversation, bool on)
{
    ask(sourceOf(conversation), u"SetPinned"_s, {conversation, on});
}

void Phone::setMuted(const QString &conversation, bool on)
{
    ask(sourceOf(conversation), u"SetMuted"_s, {conversation, on});
}

void Phone::setArchived(const QString &conversation, bool on)
{
    ask(sourceOf(conversation), u"SetArchived"_s, {conversation, on});
}

void Phone::fetchAgain(const QString &message)
{
    ask(sourceOf(m_open), u"FetchAgain"_s, {m_open, message});
}

void Phone::setDraft(const QString &conversation, const QString &text)
{
    ask(sourceOf(conversation), u"SetDraft"_s, {conversation, text});
}

void Phone::removeConversation(const QString &conversation)
{
    if (conversation == m_open) {
        setOpen({});
    }
    ask(sourceOf(conversation), u"DeleteConversation"_s, {conversation});
    Q_EMIT said(u"deleted"_s);
}

void Phone::removeMessage(const QString &message, bool everywhere)
{
    ask(sourceOf(m_open), everywhere ? u"DeleteForEveryone"_s : u"DeleteMessage"_s, {m_open, message});
    Q_EMIT said(m_open.contains(u':') ? u"deleted-there"_s : u"deleted"_s);
}

void Phone::copyCode(const QString &message)
{
    ask(sourceOf(m_open), u"CopyCode"_s, {m_open, message});
    Q_EMIT said(u"code"_s);
}

void Phone::copyText(const QString &text)
{
    QGuiApplication::clipboard()->setText(text);
    Q_EMIT said(u"copied"_s);
}

void Phone::loadSettings()
{
    when(askLink(u"Settings"_s), this, [this](QDBusPendingCall *call) {
        const QDBusPendingReply<QVariantMap> reply = *call;
        if (reply.isValid()) {
            m_settings = reply.value();
            const QDBusConnectionInterface *names = QDBusConnection::sessionBus().interface();
            m_fillWaits = !m_settings.contains(u"fill"_s) || !names || !names->isServiceRegistered(u"org.wildos.CodeFill"_s);
            Q_EMIT settingsChanged();
        }
    });
}

void Phone::setSetting(const QString &name, const QString &value)
{
    askLink(u"SetSetting"_s, {name, value});
}

void Phone::setOpens(const QString &opens)
{
    if (m_opens != opens) {
        m_opens = opens;
        QSettings().setValue("opens"_L1, opens);
        Q_EMIT opensChanged();
    }
}

void Phone::search(const QString &words, const QJSValue &answer)
{
    const auto found = std::make_shared<QVariantList>();
    const auto left = std::make_shared<int>(2);
    for (const Source &source : {TextSource, MessengerSource}) {
        when(ask(source, u"Search"_s, {words}), this, [this, answer, found, left](QDBusPendingCall *call) {
            const QDBusPendingReply<QString> reply = *call;
            const QVariantList hits = listOf(reply.isValid() ? reply.value() : QString());
            for (const QVariant &hit : hits) {
                if (m_filter == "all"_L1 || m_filter == hit.toMap().value(u"service"_s, u"sms"_s).toString()) {
                    found->append(hit);
                }
            }
            if (--*left > 0) {
                return;
            }
            std::stable_sort(found->begin(), found->end(), [](const QVariant &a, const QVariant &b) {
                return a.toMap().value(u"time"_s).toLongLong() > b.toMap().value(u"time"_s).toLongLong();
            });
            if (QJSEngine *engine = qjsEngine(this); engine && answer.isCallable()) {
                answer.call({engine->toScriptValue(*found)});
            }
        });
    }
}

void Phone::refreshContacts()
{
    const int asked = ++m_contactsAsked;
    const auto people = std::make_shared<QVariantList>();
    // The texts' own do not wait for the messengers'.
    for (const Source &source : {TextSource, MessengerSource}) {
        when(ask(source, u"Contacts"_s), this, [this, asked, people](QDBusPendingCall *call) {
            const QDBusPendingReply<QString> reply = *call;
            if (asked != m_contactsAsked) {
                return;
            }
            people->append(listOf(reply.isValid() ? reply.value() : QString()));
            std::stable_sort(people->begin(), people->end(), [](const QVariant &a, const QVariant &b) {
                return a.toMap().value(u"name"_s).toString().localeAwareCompare(b.toMap().value(u"name"_s).toString()) < 0;
            });
            m_contacts = *people;
            Q_EMIT contactsChanged();
        });
    }
}

void Phone::writeTo(const QString &number, const QString &name)
{
    when(askLink(u"StartConversation"_s, {phone().value(u"id"_s).toString(), number, name}), this, [this](QDBusPendingCall *call) {
        const QDBusPendingReply<QString> reply = *call;
        if (reply.isValid() && !reply.value().isEmpty()) {
            setOpen(reply.value());
        }
    });
}

void Phone::writeToPerson(const QString &service, const QString &person, const QString &name)
{
    when(ask(MessengerSource, u"StartConversation"_s, {service, person, name}), this, [this](QDBusPendingCall *call) {
        const QDBusPendingReply<QString> reply = *call;
        if (reply.isValid() && !reply.value().isEmpty()) {
            setOpen(reply.value());
        }
    });
}

void Phone::connectService(const QString &service)
{
    for (const QVariant &value : std::as_const(m_services)) {
        const QVariantMap one = value.toMap();
        if (one.value(u"id"_s) != service) {
            continue;
        }
        if (service == WebChats) {
            WhatsApp::instance()->setConnected(true);
            loadServices();
        } else if (one.value(u"installed"_s).toBool()) {
            ask(MessengerSource, u"Connect"_s, {service}, true);
        } else {
            m_installer->install(service, u"wildos-messages-"_s + service);
        }
    }
}

void Phone::signIn(const QString &service, const QString &step, const QString &value)
{
    ask(MessengerSource, u"SignIn"_s, {service, step, value});
}

void Phone::disconnectService(const QString &service)
{
    if (service == WebChats) {
        WhatsApp::instance()->setConnected(false);
        loadServices();
        return;
    }
    if (m_open.startsWith(service + u':')) {
        setOpen({});
    }
    ask(MessengerSource, u"Disconnect"_s, {service});
}

void Phone::sponsor(const QString &message, bool opened)
{
    ask(sourceOf(m_open), u"SponsorSeen"_s, {m_open, message, opened});
}

void Phone::onRefused(const QString &conversation, const QString &error)
{
    if (conversation == m_open) {
        Q_EMIT said(error == "edit"_L1 || error == "reaction"_L1 ? u"refused-"_s + error : u"refused"_s);
    }
}

void Phone::attachment(const QString &message, const QVariantMap &part, const QString &what)
{
    if (what == "play"_L1) {
        const QString conversation = m_open;
        openFile(conversation, message, part.value(u"id"_s).toString(), [this, message, conversation](const std::shared_ptr<QFile> &file) {
            if (file) {
                m_films.append({QString(), file});
                Q_EMIT heard(message, QUrl::fromLocalFile(u"/proc/self/fd/"_s + QString::number(file->handle())));
            } else {
                Q_EMIT said(conversation.contains(u':') ? u"not-fetched"_s : u"unreachable"_s);
            }
        });
        return;
    }
    const QString conversation = m_open;
    openFile(conversation, message, part.value(u"id"_s).toString(), [this, part, what, conversation](const std::shared_ptr<QFile> &from) {
        if (!from) {
            Q_EMIT said(conversation.contains(u':') ? u"not-fetched"_s : u"unreachable"_s);
            return;
        }
        const QString mime = part.value(u"mime"_s).toString();
        const bool picture = mime.startsWith("image/"_L1);
        if (what == "copy"_L1) {
            QGuiApplication::clipboard()->setImage(QImage::fromData(from->readAll()));
            Q_EMIT said(u"copied"_s);
            return;
        }
        QString name = part.value(u"name"_s).toString();
        if (name.isEmpty()) {
            name = (picture ? tr("Picture") : mime.startsWith("video/"_L1) ? tr("Video") : tr("File")) + u'.' + (mime == "image/jpeg"_L1 ? u"jpg"_s : mime.section(u'/', 1).section(u'+', 0, 0));
        }
        const QString folder = QStandardPaths::writableLocation(picture ? QStandardPaths::PicturesLocation : QStandardPaths::DownloadLocation);
        QDir().mkpath(folder);
        const QString path = freePath(folder, name);
        QSaveFile file(path);
        bool good = file.open(QIODevice::WriteOnly);
        while (good && !from->atEnd()) {
            const QByteArray some = from->read(4 << 20);
            good = !some.isEmpty() && file.write(some) == some.size();
        }
        if (!good || !file.commit()) {
            Q_EMIT said(u"not-saved"_s);
        } else if (what == "open"_L1) {
            QDesktopServices::openUrl(QUrl::fromLocalFile(path));
        } else {
            Q_EMIT said(picture ? u"saved-picture"_s : u"saved"_s);
        }
    });
}

QString Phone::pastedPicture() const
{
    const QMimeData *data = QGuiApplication::clipboard()->mimeData();
    if (!data || !data->hasImage() || data->hasText()) {
        return {};
    }
    // Goes with the app.
    static QTemporaryDir folder;
    static int made = 0;
    const QString path = folder.filePath(tr("Picture") + u' ' + QString::number(++made) + u".png"_s);
    return qvariant_cast<QImage>(data->imageData()).save(path) ? QUrl::fromLocalFile(path).toString() : QString();
}

void Phone::addToCalendar(const QVariantMap &message)
{
    const QString name = message.value(u"by"_s).toString();
    m_calendar->add(message.value(u"id"_s).toString(), name.isEmpty() ? m_conversation.value(u"name"_s).toString() : name, message.value(u"text"_s).toString(),
                    message.value(u"when"_s).toDateTime());
}

void Phone::openPhoneSettings() const
{
    QProcess::startDetached(u"wildos-settings"_s, {u"--page"_s, u"phone"_s});
}

QString Phone::initials(const QString &name)
{
    QString out;
    for (const QString &word : name.split(u' ', Qt::SkipEmptyParts)) {
        if (word.at(0).isLetter() && out.size() < 2) {
            out += word.at(0).toUpper();
        }
    }
    return out;
}

int Phone::colourOf(const QString &name)
{
    uint sum = 0;
    for (const QChar c : name) {
        sum = sum * 31 + c.unicode();
    }
    return initials(name).isEmpty() ? 7 : int(sum % 7);
}

bool Phone::looksLikeNumber(const QString &text)
{
    static const QRegularExpression number(u"^\\+?[\\d\\s().-]{3,24}$"_s);
    return number.match(text.trimmed()).hasMatch();
}
