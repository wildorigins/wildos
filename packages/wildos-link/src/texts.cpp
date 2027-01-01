#include "texts.h"

#include "clipboard.h"
#include "onetimecode.h"
#include "packet.h"
#include "service.h"

#include <QBuffer>
#include <QDBusInterface>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusReply>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QMimeDatabase>
#include <QProcess>
#include <QSaveFile>
#include <QSettings>
#include <QStandardPaths>
#include <QTimer>
#include <QUuid>

#include <algorithm>

using namespace Qt::StringLiterals;

namespace
{
const QString Server = u"org.freedesktop.Notifications"_s;
const QString ServerPath = u"/org/freedesktop/Notifications"_s;
const QString Path = u"/org/wildos/Link/Messages"_s;
const QString App = u"org.wildos.messages"_s;
// Long enough to go from the sign-in page to the button.
constexpr int CodeStays = 30000;
// A text the phone sends as part of its history only pops up when it is
// newer than this; the rest just count as unread.
constexpr qint64 Recent = 10 * 60 * 1000;
// Unread texts older than this when a phone is first read are old news.
constexpr qint64 FirstUnread = 24 * 60 * 60 * 1000;
constexpr qint64 Overdue = 3 * 60 * 1000;
// Android goes on trying a picture message for minutes before it says no.
constexpr qint64 OverduePicture = 10 * 60 * 1000;
constexpr int FirstFetch = 50;
constexpr int FetchedThreads = 40;
constexpr qint64 LargestFile = 25 * 1024 * 1024;

qint64 now()
{
    return QDateTime::currentMSecsSinceEpoch();
}

QString text(const QJsonObject &object, const char *key)
{
    return object.value(QLatin1String(key)).toString();
}

qint64 number(const QJsonObject &object, const char *key)
{
    return qint64(object.value(QLatin1String(key)).toDouble());
}

// What two ways of writing one phone number have in common.
QString normalised(const QString &address)
{
    QString digits;
    bool letters = false;
    for (const QChar c : address) {
        if (c.isDigit()) {
            digits += QChar(u'0' + c.digitValue());
        } else if (c.isLetter() || c == u'@') {
            letters = true;
        }
    }
    if (letters || digits.isEmpty()) {
        return address.trimmed().toLower();
    }
    return digits.size() > 9 ? digits.last(9) : digits;
}

QJsonArray array(const QByteArray &json)
{
    return QJsonDocument::fromJson(json).array();
}

QString compact(const QJsonArray &list)
{
    return QString::fromUtf8(QJsonDocument(list).toJson(QJsonDocument::Compact));
}

QString compact(const QJsonObject &object)
{
    return QString::fromUtf8(QJsonDocument(object).toJson(QJsonDocument::Compact));
}

bool incoming(const QJsonObject &message)
{
    return !message.value("out"_L1).toBool();
}

bool older(const QJsonObject &a, const QJsonObject &b)
{
    return number(a, "time") < number(b, "time");
}
}

Texts::Texts(Service *service, Clipboard *clipboard, const QString &directory, const QString &settingsFile, bool onBus)
    : QObject(service)
    , m_service(service)
    , m_clipboard(clipboard)
    , m_directory(directory)
    , m_settingsFile(settingsFile)
    , m_onBus(onBus)
{
    const QSettings settings(m_settingsFile, QSettings::IniFormat);
    m_show = settings.value("show"_L1, u"all"_s).toString();
    m_hideCodes = settings.value("hide"_L1, true).toBool();
    m_keep = settings.value("keep"_L1, true).toBool();
    m_fill = settings.value("fill"_L1, false).toBool();

    m_saveTimer = new QTimer(this);
    m_saveTimer->setSingleShot(true);
    m_saveTimer->setInterval(500);
    connect(m_saveTimer, &QTimer::timeout, this, &Texts::saveNow);
    m_overdue = new QTimer(this);
    m_overdue->setInterval(30 * 1000);
    connect(m_overdue, &QTimer::timeout, this, [this] {
        bool waiting = false;
        for (Conversation &c : m_conversations) {
            for (int i = 0; i < c.messages.size(); ++i) {
                const QJsonObject m = c.messages.at(i);
                if (text(m, "state") != "sending"_L1) {
                    continue;
                }
                if (now() - number(m, "handed") > (c.people.size() > 1 || !m.value("parts"_L1).toArray().isEmpty() ? OverduePicture : Overdue)) {
                    setState(c, i, u"failed"_s, u"no-answer"_s);
                } else {
                    waiting = true;
                }
            }
        }
        if (!waiting) {
            m_overdue->stop();
        }
    });

    connect(service, &Service::PacketReceived, this, &Texts::onPacket);
    connect(service, &Service::DeviceChanged, this, &Texts::onDevice);
    connect(service, &Service::DeviceRemoved, this, &Texts::onRemoved);
    for (const DeviceRecord &record : service->store()->devices()) {
        if (record.type == "phone"_L1) {
            loadPhone(record.id);
        }
    }
    loadRelayed();
    if (!m_onBus) {
        return;
    }
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.registerObject(Path, this, QDBusConnection::ExportAllSlots | QDBusConnection::ExportAllSignals);
    bus.connect(Server, ServerPath, Server, u"ActionInvoked"_s, this, SLOT(onActionInvoked(uint, QString)));
    bus.connect(Server, ServerPath, Server, u"ActivationToken"_s, this, SLOT(onActivationToken(uint, QString)));
    bus.connect(Server, ServerPath, Server, u"NotificationReplied"_s, this, SLOT(onReplied(uint, QString)));
    bus.connect(Server, ServerPath, Server, u"NotificationClosed"_s, this, SLOT(onClosed(uint, uint)));
    bus.connect(u"org.freedesktop.DBus"_s, u"/org/freedesktop/DBus"_s, u"org.freedesktop.DBus"_s, u"NameOwnerChanged"_s, this,
                SLOT(onNameOwnerChanged(QString, QString, QString)));
    sendCount(true);
}

Texts::~Texts()
{
    saveNow();
}

QString Texts::conversationId(const QString &deviceId, const QStringList &addresses)
{
    QStringList who;
    for (const QString &address : addresses) {
        who.append(normalised(address));
    }
    who.sort();
    who.removeDuplicates();
    return QString::fromLatin1(Crypto::sha256((deviceId + u'\n' + who.join(u'\n')).toUtf8()).first(10).toHex());
}

// The phones

QString Texts::phoneName(const QString &deviceId) const
{
    const DeviceRecord *device = m_service->store()->device(deviceId);
    const QString name = device ? device->name : m_phones.value(deviceId).name;
    return name.isEmpty() ? tr("your phone") : name;
}

void Texts::onDevice(const QString &deviceId)
{
    const DeviceRecord *record = m_service->store()->device(deviceId);
    if (record && record->type == "desktop"_L1) {
        onPc(deviceId);
    }
    if (!record || record->type != "phone"_L1) {
        return;
    }
    if (!m_phones.value(deviceId).through.isEmpty()) {
        // Linked here as well now, and read from itself.
        forgetPhone(deviceId);
        saveRelayed();
    }
    if (!m_phones.value(deviceId).loaded) {
        loadPhone(deviceId);
    }
    setConnected(deviceId, m_service->usable(deviceId, u"sms"_s));
    tellPhones();
}

void Texts::setConnected(const QString &deviceId, bool usable)
{
    Phone &phone = m_phones[deviceId];
    if (usable == phone.connected) {
        return;
    }
    phone.connected = usable;
    if (usable) {
        tell(deviceId, u"kdeconnect.sms.request_conversations"_s);
        tell(deviceId, u"wildos.sms.contacts.request"_s);
        // A phone that says what it can do says it first. One that does not
        // is an older app or Wild OS Mobile, and gets what waited anyway.
        QTimer::singleShot(3000, this, [this, deviceId] {
            if (m_phones.contains(deviceId)) {
                flush(deviceId);
            }
        });
    } else {
        phone.results = phone.pictures = phone.history = phone.answered = false;
        phone.toFetch.clear();
        for (Conversation &c : m_conversations) {
            if (c.deviceId != deviceId) {
                continue;
            }
            for (int i = 0; i < c.messages.size(); ++i) {
                // Only a phone that answers is left "sending". It knows the
                // message again by its id, so asking twice sends it once.
                if (text(c.messages.at(i), "state") == "sending"_L1) {
                    setState(c, i, u"waiting"_s);
                }
            }
        }
    }
    Q_EMIT PhonesChanged();
}

void Texts::onRemoved(const QString &deviceId)
{
    const bool phone = m_phones.contains(deviceId);
    for (const QString &through : phonesThrough(deviceId)) {
        forgetPhone(through);
    }
    forgetPhone(deviceId);
    m_told.remove(deviceId);
    m_offering.remove(deviceId);
    m_arrived.remove(deviceId);
    saveRelayed();
    if (phone) {
        tellPhones();
        // It may still be linked to a PC that shares it.
        for (const QString &pc : std::as_const(m_offering)) {
            m_service->sendPacket(pc, Packet::make(u"wildos.messages.ask"_s));
        }
    }
    Q_EMIT PhonesChanged();
    Q_EMIT ConversationsChanged();
    sendCount();
}

void Texts::forgetPhone(const QString &deviceId)
{
    m_phones.remove(deviceId);
    for (auto it = m_conversations.begin(); it != m_conversations.end();) {
        if (it->deviceId == deviceId) {
            closePopUps(it->id);
            m_dirty.remove(it->id);
            it = m_conversations.erase(it);
        } else {
            ++it;
        }
    }
    m_dirtyPhones.remove(deviceId);
    QDir(folder(deviceId)).removeRecursively();
}

void Texts::onPacket(const QString &type, const QString &deviceId, const QString &body, qint64 packetId, bool hasPayload)
{
    if (type.startsWith("wildos.messages."_L1)) {
        onRelay(deviceId, type, QJsonDocument::fromJson(body.toUtf8()).object(), packetId, hasPayload);
        return;
    }
    if (!type.startsWith("kdeconnect.sms."_L1) && !type.startsWith("wildos.sms."_L1)) {
        return;
    }
    if (!m_phones.contains(deviceId)) {
        onDevice(deviceId);
    }
    if (!m_phones.contains(deviceId)) {
        return;
    }
    const QJsonObject object = QJsonDocument::fromJson(body.toUtf8()).object();
    if (type == "kdeconnect.sms.messages"_L1) {
        const bool answered = m_phones.value(deviceId).answered;
        handOn(deviceId, type, object);
        onMessages(deviceId, object);
        if (!answered) {
            tellPhones();
        }
    } else if (type == "wildos.sms.status"_L1) {
        Phone &phone = m_phones[deviceId];
        const bool couldRead = phone.history;
        phone.results = object.value("results"_L1).toBool();
        phone.pictures = object.value("pictures"_L1).toBool();
        phone.history = object.value("history"_L1).toBool();
        if (phone.history && !couldRead) {
            tell(deviceId, u"kdeconnect.sms.request_conversations"_s);
        }
        Q_EMIT PhonesChanged();
        tellPhones();
        flush(deviceId);
    } else if (type == "wildos.sms.result"_L1) {
        handOn(deviceId, type, object);
        onResult(deviceId, object);
    } else if (type == "wildos.sms.contacts"_L1) {
        handOn(deviceId, type, object);
        onContacts(deviceId, object);
    } else if (type == "kdeconnect.sms.attachment_file"_L1 && hasPayload) {
        const QString part = text(object, "filename");
        const QString key = deviceId + u':' + part;
        if (!m_waiting.contains(key) && !m_wanted.contains(key)) {
            return;
        }
        auto *buffer = new QBuffer(this);
        buffer->open(QIODevice::WriteOnly);
        m_service->fetchPayload(deviceId, packetId, buffer, [this, deviceId, part, buffer](bool ok, const QString &message) {
            gotPart(deviceId, part, ok, buffer->data(), message);
            buffer->deleteLater();
        });
    }
}

// A picture or file came from the phone, or did not.
void Texts::gotPart(const QString &deviceId, const QString &part, bool ok, const QByteArray &data, const QString &error)
{
    const QString key = deviceId + u':' + part;
    const Waiting waiting = m_waiting.take(key);
    const QSet<QString> pcs = m_wanted.take(key);
    if (waiting.call.type() == QDBusMessage::MethodCallMessage) {
        if (ok && m_keep) {
            writeSealed(waiting.file, waiting.key, data);
        }
        waiting.bus.send(ok ? waiting.call.createReply(data) : waiting.call.createErrorReply(u"org.wildos.Link.Error.NotReachable"_s, error));
    }
    for (const QString &pc : pcs) {
        if (ok && sharesWith(pc)) {
            givePart(pc, deviceId, part, data);
        }
    }
}

void Texts::onContacts(const QString &deviceId, const QJsonObject &body)
{
    Phone &phone = m_phones[deviceId];
    // In parts when there are many; the first replaces what was known.
    if (body.value("first"_L1).toBool(true)) {
        phone.contacts = {};
        phone.names.clear();
    }
    for (const QJsonValue &value : body.value("contacts"_L1).toArray()) {
        const QJsonObject contact = value.toObject();
        const QString name = text(contact, "name").left(100);
        QJsonArray numbers;
        for (const QJsonValue &n : contact.value("numbers"_L1).toArray()) {
            const QString address = n.toString().left(64);
            if (!address.isEmpty()) {
                numbers.append(address);
                phone.names.insert(normalised(address), name);
            }
        }
        if (!name.isEmpty() && !numbers.isEmpty() && phone.contacts.size() < 10000) {
            phone.contacts.append(QJsonObject{{u"name"_s, name}, {u"numbers"_s, numbers}});
        }
    }
    m_dirtyPhones.insert(deviceId);
    m_saveTimer->start();
    Q_EMIT ConversationsChanged();
}

void Texts::onMessages(const QString &deviceId, const QJsonObject &body)
{
    QSet<QString> touched;
    QMap<QString, int> perThread;
    qint64 oldest = 0;
    for (const QJsonValue &value : body.value("messages"_L1).toArray()) {
        const QJsonObject message = value.toObject();
        QJsonArray people;
        for (const QJsonValue &p : message.value("addresses"_L1).toArray()) {
            const QJsonObject person = p.toObject();
            const QString address = text(person, "address").trimmed().left(64);
            if (!address.isEmpty() && people.size() < 100) {
                people.append(QJsonObject{{u"address"_s, address}, {u"name"_s, text(person, "name").left(100)}});
            }
        }
        if (people.isEmpty()) {
            continue;
        }
        const bool fromPhone = message.contains("thread_id"_L1);
        if (fromPhone) {
            m_phones[deviceId].answered = true;
        }
        Conversation &c = obtain(deviceId, people, fromPhone ? number(message, "thread_id") : -1);
        loadMessages(c);
        bool fresh = false;
        const QString id = merge(c, message, &fresh);
        ++perThread[c.id];
        const qint64 date = number(message, "date");
        oldest = oldest == 0 ? date : std::min(oldest, date);
        if (id.isEmpty()) {
            continue;
        }
        touched.insert(c.id);
        const int at = indexOf(c, id);
        if (!fresh || at < 0) {
            continue;
        }
        const QJsonObject merged = c.messages.at(at);
        if (!incoming(merged) || message.value("read"_L1).toVariant().toBool()) {
            continue;
        }
        const bool live = !message.contains("_id"_L1);
        if (!live && now() - date > Recent) {
            continue;
        }
        recount(c);
        Q_EMIT Received(c.id, id);
        // Before the pop-up, which waits for the desktop to draw it.
        if (m_fill && !text(merged, "code").isEmpty()) {
            qInfo("wildos-link: a sign-in code came %.1f s after it was sent, %s", double(now() - date) / 1000, live ? "as it arrived" : "from the phone's list");
            fillIn(c.id, text(merged, "code"));
        }
        if (!c.muted && m_show != "none"_L1 && !m_open.values().contains(c.id)) {
            popUp(c, merged);
        }
    }
    // The end of what was asked for, said by the phone or told by it having
    // nothing older.
    if (const QJsonObject range = body.value("range"_L1).toObject(); !range.isEmpty()) {
        for (Conversation &c : m_conversations) {
            if (c.deviceId == deviceId && c.thread == number(range, "threadID")) {
                if (range.value("end"_L1).toBool() && !c.complete) {
                    c.complete = true;
                    touched.insert(c.id);
                }
            }
        }
    }
    for (const QString &id : std::as_const(touched)) {
        if (Conversation *c = find(id)) {
            // A text read on the phone takes its pop-up here with it.
            const int before = c->unread;
            recount(*c);
            if (before > 0 && c->unread == 0) {
                closePopUps(id);
            }
        }
        changed(id);
    }

    Phone &phone = m_phones[deviceId];
    if (perThread.size() > 1) {
        // The list of conversations: read the newest ones ahead, so they
        // open at once and can be searched.
        QList<const Conversation *> newest;
        for (const Conversation &c : std::as_const(m_conversations)) {
            if (c.deviceId == deviceId && c.thread >= 0 && c.messages.size() < 2 && !c.complete) {
                newest.append(&c);
            }
        }
        std::sort(newest.begin(), newest.end(), [](const Conversation *a, const Conversation *b) {
            return number(a->last, "time") > number(b->last, "time");
        });
        phone.toFetch.clear();
        for (const Conversation *c : newest.first(std::min<qsizetype>(newest.size(), FetchedThreads))) {
            phone.toFetch.append(c->id);
        }
        Q_EMIT PhonesChanged();
    }
    if (!phone.toFetch.isEmpty()) {
        QTimer::singleShot(150, this, [this, deviceId] {
            fetchNext(deviceId);
        });
    }
}

void Texts::fetchNext(const QString &deviceId)
{
    const auto it = m_phones.find(deviceId);
    if (it == m_phones.end() || !it->connected || it->toFetch.isEmpty()) {
        return;
    }
    if (const Conversation *c = find(it->toFetch.takeFirst())) {
        requestThread(*c, 0, FirstFetch);
    }
}

void Texts::requestThread(const Conversation &conversation, qint64 before, int count)
{
    if (conversation.thread < 0) {
        return;
    }
    QJsonObject body{{u"threadID"_s, conversation.thread}, {u"numberToRequest"_s, count}};
    if (before > 0) {
        body.insert(u"rangeStartTimestamp"_s, before);
    }
    tell(conversation.deviceId, u"kdeconnect.sms.request_conversation"_s, body);
}

// The conversations

Texts::Conversation *Texts::find(const QString &id)
{
    const auto it = m_conversations.find(id);
    return it == m_conversations.end() ? nullptr : &it.value();
}

Texts::Conversation &Texts::obtain(const QString &deviceId, const QJsonArray &people, qint64 thread)
{
    QStringList addresses;
    for (const QJsonValue &p : people) {
        addresses.append(text(p.toObject(), "address"));
    }
    const QString id = conversationId(deviceId, addresses);
    auto it = m_conversations.find(id);
    if (it == m_conversations.end()) {
        Conversation c;
        c.id = id;
        c.deviceId = deviceId;
        c.people = people;
        c.loaded = true;
        c.readUpTo = m_phones.value(deviceId).since;
        it = m_conversations.insert(id, c);
    }
    if (thread >= 0) {
        it->thread = thread;
    }
    // A group's messages start with whoever sent them, so only names that
    // were missing are taken.
    for (const QJsonValue &p : people) {
        const QJsonObject person = p.toObject();
        for (qsizetype i = 0; i < it->people.size() && !text(person, "name").isEmpty(); ++i) {
            QJsonObject known = it->people.at(i).toObject();
            if (normalised(text(known, "address")) == normalised(text(person, "address")) && text(known, "name") != text(person, "name")) {
                known.insert(u"name"_s, text(person, "name"));
                it->people.replace(i, known);
            }
        }
    }
    return it.value();
}

QString Texts::merge(Conversation &c, const QJsonObject &message, bool *fresh)
{
    *fresh = false;
    const bool out = message.value("type"_L1).toInt(1) != 1;
    const qint64 date = number(message, "date") > 0 ? number(message, "date") : now();
    const QString body = text(message, "body").left(20000);
    const QString phoneId = !text(message, "uid").isEmpty() ? text(message, "uid").left(64)
        : message.contains("_id"_L1)                          ? QString::number(number(message, "_id"))
                                                              : QString();
    QJsonArray parts;
    for (const QJsonValue &value : message.value("attachments"_L1).toArray()) {
        const QJsonObject part = value.toObject();
        if (parts.size() < 20) {
            parts.append(QJsonObject{
                {u"id"_s, text(part, "unique_identifier").left(200)},
                {u"part"_s, part.value("part_id"_L1)},
                {u"mime"_s, text(part, "mime_type").left(100)},
                {u"name"_s, text(part, "name").left(200)},
                {u"thumbnail"_s, text(part, "encoded_thumbnail").left(400000)},
            });
        }
    }
    if (date <= c.hiddenUpTo || (!phoneId.isEmpty() && c.hidden.contains(phoneId))) {
        return {};
    }

    int at = -1;
    if (!phoneId.isEmpty()) {
        for (int i = 0; i < c.messages.size() && at < 0; ++i) {
            if (text(c.messages.at(i), "phone") == phoneId) {
                at = i;
            }
        }
    }
    // The same message another way: one that came in live and is now in the
    // phone's own list, or one written here that the phone has sent. The
    // network's time on a live one can be hours off.
    for (int i = int(c.messages.size()) - 1; i >= 0 && at < 0; --i) {
        const QJsonObject known = c.messages.at(i);
        if (known.value("out"_L1).toBool() != out || text(known, "text") != body
            || (known.value("parts"_L1).toArray().isEmpty() != parts.isEmpty())) {
            continue;
        }
        const qint64 apart = std::abs(number(known, "seen") - now());
        if (phoneId.isEmpty() ? (!text(known, "phone").isEmpty() && apart < Recent)
                              : (text(known, "phone").isEmpty() && (apart < Recent || std::abs(number(known, "time") - date) < Recent))) {
            at = i;
        }
    }

    const bool sensitive = !out && parts.isEmpty()
        && (message.value("sensitive"_L1).toBool() || !OneTimeCode::find(body).isEmpty());
    const QString code = sensitive ? OneTimeCode::find(body) : QString();
    if (at >= 0) {
        QJsonObject known = c.messages.at(at);
        const QJsonObject was = known;
        if (!phoneId.isEmpty()) {
            known.insert(u"phone"_s, phoneId);
            if (known.value("out"_L1).toBool() && text(known, "id").startsWith("pc-"_L1) && text(known, "state") != "failed"_L1) {
                // In the phone's list is not always sent: a phone that says
                // how it went is left to say it.
                if (!m_phones.value(c.deviceId).results) {
                    known.insert(u"state"_s, u"sent"_s);
                }
            }
            if (!known.value("out"_L1).toBool()) {
                known.insert(u"time"_s, date);
                known.insert(u"read"_s, known.value("read"_L1).toBool() || message.value("read"_L1).toVariant().toBool());
            }
            // The words of a code come back from the phone, not the disk.
            if (known.value("sensitive"_L1).toBool() && text(known, "text").isEmpty()) {
                known.insert(u"text"_s, body);
                known.insert(u"code"_s, code);
            }
            if (!parts.isEmpty() && !text(known, "id").startsWith("pc-"_L1)) {
                known.insert(u"parts"_s, parts);
            }
        }
        if (known == was) {
            return {};
        }
        c.messages[at] = known;
        std::stable_sort(c.messages.begin(), c.messages.end(), older);
        save(c.id);
        return text(known, "id");
    }
    if (body.isEmpty() && parts.isEmpty()) {
        return {};
    }

    QJsonObject added{
        {u"id"_s, phoneId.isEmpty() ? u"live-"_s + QUuid::createUuid().toString(QUuid::WithoutBraces) : u"phone-"_s + phoneId},
        {u"phone"_s, phoneId},
        {u"out"_s, out},
        {u"text"_s, body},
        {u"time"_s, date},
        {u"seen"_s, now()},
    };
    if (!parts.isEmpty()) {
        added.insert(u"parts"_s, parts);
    }
    if (!out) {
        added.insert(u"read"_s, message.value("read"_L1).toVariant().toBool());
        if (c.people.size() > 1) {
            added.insert(u"from"_s, text(message.value("addresses"_L1).toArray().first().toObject(), "address"));
        }
    } else {
        // Android's own words for a text that never left: 5 is failed.
        added.insert(u"state"_s, message.value("type"_L1).toInt() == 5 ? u"failed"_s : u"sent"_s);
    }
    if (sensitive) {
        added.insert(u"sensitive"_s, true);
        added.insert(u"code"_s, code);
    }
    c.messages.insert(std::upper_bound(c.messages.begin(), c.messages.end(), added, older), added);
    *fresh = true;
    save(c.id);
    return text(added, "id");
}

int Texts::indexOf(const Conversation &conversation, const QString &message) const
{
    for (int i = int(conversation.messages.size()) - 1; i >= 0; --i) {
        if (text(conversation.messages.at(i), "id") == message) {
            return i;
        }
    }
    return -1;
}

void Texts::recount(Conversation &c)
{
    if (!c.loaded) {
        return;
    }
    c.unread = 0;
    for (const QJsonObject &m : std::as_const(c.messages)) {
        if (incoming(m) && !m.value("read"_L1).toBool() && number(m, "time") > c.readUpTo) {
            ++c.unread;
        }
    }
    if (c.markedUnread) {
        c.unread = std::max(1, c.unread);
    }
    c.last = c.messages.isEmpty() ? QJsonObject() : c.messages.last();
}

QString Texts::nameFor(const QString &deviceId, const QJsonObject &person) const
{
    const QString address = text(person, "address");
    const QString contact = m_phones.value(deviceId).names.value(normalised(address));
    const QString name = contact.isEmpty() ? text(person, "name") : contact;
    return name.isEmpty() ? address : name;
}

QString Texts::nameOf(const Conversation &c) const
{
    QStringList names;
    for (const QJsonValue &person : c.people) {
        names.append(nameFor(c.deviceId, person.toObject()));
    }
    // By name: the phone puts whoever wrote last first.
    std::sort(names.begin(), names.end(), [](const QString &a, const QString &b) {
        return a.localeAwareCompare(b) < 0;
    });
    return names.join(u", "_s);
}

QJsonObject Texts::describe(const Conversation &c) const
{
    QJsonArray numbers;
    for (const QJsonValue &person : c.people) {
        numbers.append(text(person.toObject(), "address"));
    }
    QJsonObject out{
        {u"id"_s, c.id},
        {u"device"_s, c.deviceId},
        {u"name"_s, nameOf(c)},
        {u"numbers"_s, numbers},
        {u"group"_s, c.people.size() > 1},
        {u"unread"_s, c.unread},
        {u"pinned"_s, c.pinned},
        {u"muted"_s, c.muted},
        {u"draft"_s, c.draft},
        {u"time"_s, number(c.last, "time")},
    };
    if (!c.last.isEmpty()) {
        const QJsonObject shown = shownMessage(c, c.last);
        const QJsonArray parts = shown.value("parts"_L1).toArray();
        out.insert(u"last"_s, QJsonObject{
                                  {u"out"_s, shown.value("out"_L1)},
                                  {u"by"_s, shown.value("by"_L1)},
                                  {u"text"_s, shown.value("text"_L1)},
                                  {u"picture"_s, !parts.isEmpty() && text(parts.first().toObject(), "mime").startsWith("image/"_L1)},
                                  {u"file"_s, !parts.isEmpty()},
                                  {u"code"_s, shown.value("sensitive"_L1)},
                                  {u"state"_s, shown.value("state"_L1)},
                              });
    }
    return out;
}

QJsonObject Texts::shownMessage(const Conversation &c, const QJsonObject &message) const
{
    QJsonObject out{
        {u"id"_s, message.value("id"_L1)},     {u"out"_s, message.value("out"_L1).toBool()},
        {u"text"_s, text(message, "text")},    {u"time"_s, message.value("time"_L1)},
        {u"state"_s, text(message, "state")},  {u"error"_s, text(message, "error")},
        {u"parts"_s, message.value("parts"_L1).toArray()},
        {u"sensitive"_s, message.value("sensitive"_L1).toBool()},
        {u"code"_s, text(message, "code")},
        {u"by"_s, QString()},
    };
    if (const QString from = text(message, "from"); !from.isEmpty()) {
        QJsonObject person{{u"address"_s, from}};
        for (const QJsonValue &p : c.people) {
            if (normalised(text(p.toObject(), "address")) == normalised(from)) {
                person = p.toObject();
            }
        }
        out.insert(u"by"_s, nameFor(c.deviceId, person));
    }
    return out;
}

void Texts::changed(const QString &conversation)
{
    save(conversation);
    Q_EMIT ThreadChanged(conversation);
    Q_EMIT ConversationsChanged();
    sendCount();
}

// What the app asks

QString Texts::Phones()
{
    QJsonArray list;
    for (const DeviceRecord &record : m_service->store()->devices()) {
        if (record.type != "phone"_L1) {
            continue;
        }
        const QVariantMap device = m_service->Device(record.id);
        const Phone phone = m_phones.value(record.id);
        const bool known = std::any_of(m_conversations.cbegin(), m_conversations.cend(), [&](const Conversation &c) {
            return c.deviceId == record.id;
        });
        list.append(QJsonObject{
            {u"id"_s, record.id},
            {u"name"_s, record.name},
            {u"android"_s, record.formFactor == "android"_L1},
            {u"connected"_s, device.value(u"reachable"_s).toBool()},
            {u"on"_s, m_service->usable(record.id, u"sms"_s)},
            {u"enabled"_s, record.enabled.value(u"sms"_s)},
            {u"history"_s, phone.history || phone.answered},
            {u"pictures"_s, phone.pictures},
            {u"known"_s, known},
        });
    }
    for (auto it = m_phones.cbegin(); it != m_phones.cend(); ++it) {
        if (it->through.isEmpty()) {
            continue;
        }
        const DeviceRecord *pc = m_service->store()->device(it->through);
        list.append(QJsonObject{
            {u"id"_s, it.key()},
            {u"name"_s, it->name},
            {u"android"_s, it->android},
            {u"connected"_s, it->connected},
            {u"on"_s, it->connected},
            {u"enabled"_s, true},
            {u"history"_s, it->history || it->answered},
            {u"pictures"_s, it->pictures},
            {u"known"_s, true},
            {u"through"_s, pc ? pc->name : QString()},
        });
    }
    return compact(list);
}

QString Texts::Conversations()
{
    QList<const Conversation *> sorted;
    for (const Conversation &c : std::as_const(m_conversations)) {
        if (!c.last.isEmpty() || !c.draft.isEmpty()) {
            sorted.append(&c);
        }
    }
    std::sort(sorted.begin(), sorted.end(), [](const Conversation *a, const Conversation *b) {
        return a->pinned != b->pinned ? a->pinned : number(a->last, "time") > number(b->last, "time");
    });
    QJsonArray list;
    for (const Conversation *c : std::as_const(sorted)) {
        list.append(describe(*c));
    }
    return compact(list);
}

QString Texts::Thread(const QString &conversation, qlonglong before, int count)
{
    Conversation *c = find(conversation);
    if (!c) {
        return compact(QJsonObject());
    }
    loadMessages(*c);
    count = std::clamp(count, 1, 1000);
    qsizetype end = c->messages.size();
    while (before > 0 && end > 0 && number(c->messages.at(end - 1), "time") >= before) {
        --end;
    }
    const qsizetype start = std::max<qsizetype>(0, end - count);
    QJsonArray list;
    bool wordsMissing = false;
    for (qsizetype i = start; i < end; ++i) {
        list.append(shownMessage(*c, c->messages.at(i)));
        wordsMissing = wordsMissing || (c->messages.at(i).value("sensitive"_L1).toBool() && text(c->messages.at(i), "text").isEmpty());
    }
    if (m_phones.value(c->deviceId).connected) {
        if (end < count && !c->complete) {
            requestThread(*c, c->messages.isEmpty() || end == 0 ? before : number(c->messages.first(), "time"), count);
        } else if (wordsMissing) {
            requestThread(*c, before, count);
        }
    }
    QJsonObject out = describe(*c);
    out.insert(u"messages"_s, list);
    out.insert(u"more"_s, start > 0 || (!c->complete && c->thread >= 0 && m_phones.value(c->deviceId).connected));
    return compact(out);
}

QString Texts::Search(const QString &words)
{
    const QString wanted = words.trimmed();
    QJsonArray found;
    if (wanted.isEmpty()) {
        return compact(found);
    }
    QList<QPair<qint64, QJsonObject>> hits;
    for (Conversation &c : m_conversations) {
        loadMessages(c);
        for (const QJsonObject &m : std::as_const(c.messages)) {
            if (text(m, "text").contains(wanted, Qt::CaseInsensitive) && !m.value("sensitive"_L1).toBool()) {
                QJsonObject hit = shownMessage(c, m);
                hit.insert(u"conversation"_s, c.id);
                hit.insert(u"name"_s, nameOf(c));
                hit.insert(u"group"_s, c.people.size() > 1);
                hit.remove(u"parts"_s);
                hits.append({number(m, "time"), hit});
            }
        }
    }
    std::sort(hits.begin(), hits.end(), [](const auto &a, const auto &b) {
        return a.first > b.first;
    });
    for (qsizetype i = 0; i < std::min<qsizetype>(hits.size(), 100); ++i) {
        found.append(hits.at(i).second);
    }
    return compact(found);
}

QString Texts::Contacts()
{
    QJsonArray all;
    for (auto it = m_phones.cbegin(); it != m_phones.cend(); ++it) {
        for (const QJsonValue &value : it->contacts) {
            QJsonObject contact = value.toObject();
            contact.insert(u"device"_s, it.key());
            all.append(contact);
        }
    }
    return compact(all);
}

QString Texts::StartConversation(const QString &deviceId, const QString &number, const QString &name)
{
    if (!m_phones.contains(deviceId) || number.trimmed().isEmpty()) {
        return {};
    }
    return obtain(deviceId, {QJsonObject{{u"address"_s, number.trimmed().left(64)}, {u"name"_s, name.left(100)}}}, -1).id;
}

QString Texts::Send(const QString &conversation, const QString &words, const QStringList &files)
{
    Conversation *c = find(conversation);
    if (!c || (words.trimmed().isEmpty() && files.isEmpty())) {
        return {};
    }
    loadMessages(*c);
    const QString id = u"pc-"_s + QUuid::createUuid().toString(QUuid::WithoutBraces);
    QJsonArray parts;
    QString error;
    for (const QString &path : files) {
        const QFileInfo info(path);
        if (!info.isFile() || !info.isReadable()) {
            error = u"file"_s;
            continue;
        }
        if (info.size() > LargestFile) {
            error = u"too-big"_s;
        }
        const QString part = id + u'-' + QString::number(parts.size());
        // A copy, sealed like the rest: the file may be gone or changed by
        // the time the phone is back.
        QFile file(path);
        const QString sealed = partFile(c->deviceId, part);
        if (error.isEmpty() && (!file.open(QIODevice::ReadOnly) || !writeSealed(sealed, keyFor(c->deviceId), file.readAll()))) {
            error = u"file"_s;
        }
        parts.append(QJsonObject{{u"id"_s, part}, {u"mime"_s, QMimeDatabase().mimeTypeForFile(info).name()}, {u"name"_s, info.fileName()}});
    }
    // Android would hand a clock a little behind an odd place in the list.
    const qint64 time = c->messages.isEmpty() ? now() : std::max(now(), number(c->messages.last(), "time") + 1);
    QJsonObject message{{u"id"_s, id}, {u"out"_s, true}, {u"text"_s, words.left(20000)}, {u"time"_s, time}, {u"seen"_s, now()},
                        {u"state"_s, u"waiting"_s}};
    if (!parts.isEmpty()) {
        message.insert(u"parts"_s, parts);
    }
    if (!error.isEmpty()) {
        message.insert(u"state"_s, u"failed"_s);
        message.insert(u"error"_s, error);
    } else {
        transmit(*c, message);
    }
    c->messages.append(message);
    c->draft.clear();
    if (c->unread > 0) {
        tellRead(*c);
    }
    c->readUpTo = std::max(c->readUpTo, time);
    c->markedUnread = false;
    recount(*c);
    shareState(*c);
    changed(c->id);
    // At once, as the PC may be going off and nobody else has it yet.
    saveNow();
    return id;
}

bool Texts::transmit(Conversation &c, QJsonObject &message)
{
    const Phone phone = m_phones.value(c.deviceId);
    if (!phone.connected) {
        message.insert(u"state"_s, u"waiting"_s);
        return false;
    }
    const QJsonArray parts = message.value("parts"_L1).toArray();
    message.remove(u"error"_s);
    // Without these an older app would send each person a text of their own,
    // or the words without their picture.
    if ((!parts.isEmpty() || c.people.size() > 1) && !phone.pictures) {
        message.insert(u"state"_s, u"failed"_s);
        message.insert(u"error"_s, u"old-app"_s);
        return false;
    }
    QJsonArray listed;
    for (const QJsonValue &value : parts) {
        const QJsonObject part = value.toObject();
        const QByteArray data = readSealed(partFile(c.deviceId, text(part, "id")), keyFor(c.deviceId));
        const QJsonObject about{{u"id"_s, part.value("id"_L1)}, {u"mime"_s, part.value("mime"_L1)}, {u"name"_s, part.value("name"_L1)}};
        if (data.isEmpty() || !tellWithPayload(c.deviceId, u"wildos.sms.file"_s, about, data)) {
            message.insert(u"state"_s, u"failed"_s);
            message.insert(u"error"_s, u"file"_s);
            return false;
        }
        listed.append(about);
    }
    QJsonArray addresses;
    for (const QJsonValue &person : c.people) {
        addresses.append(QJsonObject{{u"address"_s, person.toObject().value("address"_L1)}});
    }
    QJsonObject body{{u"sendSms"_s, true}, {u"id"_s, message.value("id"_L1)}, {u"addresses"_s, addresses}, {u"messageBody"_s, message.value("text"_L1)}};
    if (!listed.isEmpty()) {
        body.insert(u"files"_s, listed);
    }
    if (!tell(c.deviceId, u"kdeconnect.sms.request"_s, body)) {
        message.insert(u"state"_s, u"waiting"_s);
        return false;
    }
    if (!message.value("elsewhere"_L1).toBool()) {
        handOn(c.deviceId, u"kdeconnect.sms.request"_s, body);
    }
    message.insert(u"handed"_s, now());
    // "passed": the phone has it, and is one that does not say how it went.
    message.insert(u"state"_s, phone.results ? u"sending"_s : u"passed"_s);
    if (phone.results) {
        m_overdue->start();
    } else if (c.thread >= 0) {
        const QString id = c.id;
        QTimer::singleShot(2500, this, [this, id] {
            if (const Conversation *again = find(id)) {
                requestThread(*again, 0, 10);
            }
        });
    }
    return true;
}

void Texts::flush(const QString &deviceId)
{
    for (Conversation &c : m_conversations) {
        if (c.deviceId != deviceId) {
            continue;
        }
        bool sent = false;
        for (QJsonObject &message : c.messages) {
            if (text(message, "state") == "waiting"_L1) {
                transmit(c, message);
                sent = true;
            }
        }
        if (sent) {
            recount(c);
            changed(c.id);
        }
    }
}

void Texts::onResult(const QString &deviceId, const QJsonObject &body)
{
    const QString id = text(body, "id");
    const QString state = text(body, "state");
    if (state != "sent"_L1 && state != "failed"_L1) {
        return;
    }
    for (Conversation &c : m_conversations) {
        const int at = c.deviceId == deviceId ? indexOf(c, id) : -1;
        if (at < 0) {
            continue;
        }
        setState(c, at, state, state == "failed"_L1 ? text(body, "reason").left(40) : QString());
        return;
    }
}

void Texts::setState(Conversation &c, int index, const QString &state, const QString &error)
{
    QJsonObject message = c.messages.at(index);
    if (text(message, "state") == state) {
        return;
    }
    message.insert(u"state"_s, state);
    message.insert(u"error"_s, error);
    c.messages[index] = message;
    recount(c);
    changed(c.id);
    if (state == "failed"_L1 && !message.value("elsewhere"_L1).toBool() && !m_open.values().contains(c.id)) {
        popUpFailed(c, message);
    }
}

void Texts::Retry(const QString &conversation, const QString &id)
{
    Conversation *c = find(conversation);
    if (!c) {
        return;
    }
    loadMessages(*c);
    const int at = indexOf(*c, id);
    if (at < 0 || text(c->messages.at(at), "state") != "failed"_L1) {
        return;
    }
    QJsonObject message = c->messages.at(at);
    message.insert(u"seen"_s, now());
    message.remove(u"elsewhere"_s);
    transmit(*c, message);
    c->messages[at] = message;
    recount(*c);
    changed(c->id);
}

void Texts::MarkRead(const QString &conversation, bool read)
{
    Conversation *c = find(conversation);
    if (!c) {
        return;
    }
    loadMessages(*c);
    const bool was = c->unread > 0;
    if (c->markedUnread == read) {
        // Newer than what it changes, also when the clock of the other PC is ahead.
        c->stateAt = std::max(now(), c->stateAt + 1);
    }
    c->markedUnread = !read;
    if (read) {
        c->readUpTo = std::max(c->readUpTo, number(c->last, "time"));
        closePopUps(conversation);
    }
    recount(*c);
    if (was == (c->unread > 0)) {
        return;
    }
    if (read) {
        tellRead(*c);
    }
    shareState(*c);
    changed(conversation);
}

// The phone clears its own notification for it.
void Texts::tellRead(const Conversation &c)
{
    tell(c.deviceId, u"wildos.sms.read"_s, {{u"addresses"_s, c.people}, {u"name"_s, nameOf(c)}});
}

void Texts::SetPinned(const QString &conversation, bool on)
{
    if (Conversation *c = find(conversation); c && c->pinned != on) {
        c->pinned = on;
        c->stateAt = std::max(now(), c->stateAt + 1);
        shareState(*c);
        changed(conversation);
    }
}

void Texts::SetMuted(const QString &conversation, bool on)
{
    if (Conversation *c = find(conversation); c && c->muted != on) {
        c->muted = on;
        c->stateAt = std::max(now(), c->stateAt + 1);
        shareState(*c);
        if (on) {
            closePopUps(conversation);
        }
        changed(conversation);
    }
}

void Texts::SetDraft(const QString &conversation, const QString &words)
{
    if (Conversation *c = find(conversation); c && c->draft != words) {
        c->draft = words.left(20000);
        save(conversation);
        Q_EMIT ConversationsChanged();
    }
}

void Texts::DeleteConversation(const QString &conversation)
{
    Conversation *c = find(conversation);
    if (!c) {
        return;
    }
    loadMessages(*c);
    closePopUps(conversation);
    c->hiddenUpTo = std::max(c->hiddenUpTo, number(c->last, "time"));
    for (const QJsonObject &message : std::as_const(c->messages)) {
        for (const QJsonValue &part : message.value("parts"_L1).toArray()) {
            QFile::remove(partFile(c->deviceId, text(part.toObject(), "id")));
        }
    }
    c->messages.clear();
    c->hidden.clear();
    c->draft.clear();
    c->pinned = c->muted = c->markedUnread = false;
    c->complete = true;
    recount(*c);
    changed(conversation);
}

void Texts::DeleteMessage(const QString &conversation, const QString &message)
{
    Conversation *c = find(conversation);
    if (!c) {
        return;
    }
    loadMessages(*c);
    const int at = indexOf(*c, message);
    if (at < 0) {
        return;
    }
    const QJsonObject gone = c->messages.takeAt(at);
    if (!text(gone, "phone").isEmpty()) {
        c->hidden.append(text(gone, "phone"));
    }
    for (const QJsonValue &part : gone.value("parts"_L1).toArray()) {
        QFile::remove(partFile(c->deviceId, text(part.toObject(), "id")));
    }
    recount(*c);
    changed(conversation);
}

QByteArray Texts::Attachment(const QString &conversation, const QString &message, const QString &part)
{
    const auto fail = [this](const QString &name) {
        if (calledFromDBus()) {
            sendErrorReply(u"org.wildos.Link.Error."_s + name, name);
        }
        return QByteArray();
    };
    Conversation *c = find(conversation);
    if (!c) {
        return fail(u"InvalidArgument"_s);
    }
    loadMessages(*c);
    const int at = indexOf(*c, message);
    QJsonObject wanted;
    for (const QJsonValue &value : at < 0 ? QJsonArray() : c->messages.at(at).value("parts"_L1).toArray()) {
        if (text(value.toObject(), "id") == part) {
            wanted = value.toObject();
        }
    }
    if (wanted.isEmpty()) {
        return fail(u"InvalidArgument"_s);
    }
    const QString file = partFile(c->deviceId, part);
    const QByteArray sealedWith = keyFor(c->deviceId);
    if (const QByteArray here = readSealed(file, sealedWith); !here.isEmpty()) {
        return here;
    }
    // One sent from another PC is not on the phone to fetch, but that PC or
    // the one with the phone has it.
    QJsonObject ask{{u"unique_identifier"_s, part}};
    if (wanted.contains("part"_L1)) {
        ask.insert(u"part_id"_s, wanted.value("part"_L1));
    }
    if ((!wanted.contains("part"_L1) && direct(c->deviceId)) || !calledFromDBus() || !tell(c->deviceId, u"kdeconnect.sms.request_attachment"_s, ask)) {
        return fail(u"NotReachable"_s);
    }
    setDelayedReply(true);
    const QString key = c->deviceId + u':' + part;
    if (m_waiting.contains(key)) {
        const Waiting earlier = m_waiting.take(key);
        earlier.bus.send(earlier.call.createErrorReply(u"org.wildos.Link.Error.Busy"_s, u"Asked for again"_s));
    }
    Waiting waiting;
    waiting.call = this->message();
    waiting.bus = connection();
    waiting.file = file;
    waiting.key = sealedWith;
    m_waiting.insert(key, waiting);
    QTimer::singleShot(60 * 1000, this, [this, key, call = waiting.call] {
        const auto it = m_waiting.constFind(key);
        if (it != m_waiting.cend() && it->call.service() == call.service() && it->call.arguments() == call.arguments()) {
            const Waiting late = m_waiting.take(key);
            late.bus.send(late.call.createErrorReply(u"org.wildos.Link.Error.NotReachable"_s, u"The phone did not send it"_s));
        }
    });
    return {};
}

void Texts::CopyCode(const QString &conversation, const QString &message)
{
    Conversation *c = find(conversation);
    const int at = c ? indexOf(*c, message) : -1;
    if (at < 0 || !m_clipboard) {
        return;
    }
    const QString code = text(c->messages.at(at), "code");
    const QString words = code.isEmpty() ? text(c->messages.at(at), "text") : code;
    if (!words.isEmpty()) {
        m_clipboard->copyHere(words, true);
    }
}

void Texts::CopyHere(const QString &code)
{
    if (m_clipboard && !code.isEmpty()) {
        m_clipboard->copyHere(code, true);
    }
}

void Texts::SetMessengers(int unread, const QStringList &quiet)
{
    m_messengers = calledFromDBus() ? message().service() : QString();
    m_messengersUnread = std::max(0, unread);
    sendCount();
    Q_EMIT messengersChanged(quiet);
}

void Texts::SetOpen(const QString &conversation)
{
    const QString caller = calledFromDBus() ? this->message().service() : QString();
    if (conversation.isEmpty()) {
        m_open.remove(caller);
    } else {
        m_open.insert(caller, conversation);
        closePopUps(conversation);
    }
}

QVariantMap Texts::Settings()
{
    return {{u"show"_s, m_show}, {u"hide"_s, m_hideCodes}, {u"keep"_s, m_keep}, {u"fill"_s, m_fill}};
}

void Texts::SetSetting(const QString &name, const QString &value)
{
    if (name == "show"_L1 && (value == "all"_L1 || value == "name"_L1 || value == "none"_L1)) {
        m_show = value;
    } else if (name == "hide"_L1) {
        m_hideCodes = value == "true"_L1;
    } else if (name == "fill"_L1) {
        m_fill = value == "true"_L1;
    } else if (name == "keep"_L1) {
        // Off wipes what is on the disk; on writes what is known again.
        for (Conversation &c : m_conversations) {
            loadMessages(c);
            m_dirty.insert(c.id);
            m_dirtyPhones.insert(c.deviceId);
        }
        m_keep = value == "true"_L1;
        saveNow();
    } else {
        return;
    }
    QDir().mkpath(QFileInfo(m_settingsFile).path());
    QSettings settings(m_settingsFile, QSettings::IniFormat);
    settings.setValue("show"_L1, m_show);
    settings.setValue("hide"_L1, m_hideCodes);
    settings.setValue("keep"_L1, m_keep);
    settings.setValue("fill"_L1, m_fill);
    Q_EMIT SettingsChanged();
}

// The copy on disk

QByteArray Texts::keyFor(const QString &deviceId) const
{
    const DeviceRecord *record = m_service->store()->device(deviceId);
    if (record) {
        return Crypto::hkdfSha256(record->pairSecret, {}, "wildos-messages-v1", 32);
    }
    const DeviceRecord *pc = m_service->store()->device(m_phones.value(deviceId).through);
    return pc ? Crypto::hkdfSha256(pc->pairSecret, deviceId.toUtf8(), "wildos-messages-through-v1", 32) : QByteArray();
}

QString Texts::partFile(const QString &deviceId, const QString &part) const
{
    return folder(deviceId) + u"/parts/"_s + QString::fromLatin1(Crypto::sha256(part.toUtf8()).toHex());
}

QString Texts::folder(const QString &deviceId) const
{
    return m_directory + u'/' + deviceId;
}

bool Texts::writeSealed(const QString &path, const QByteArray &key, const QByteArray &data) const
{
    QDir().mkpath(QFileInfo(path).path());
    QFile::setPermissions(m_directory, QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner);
    const QByteArray sealed = Crypto::seal(key, data);
    QSaveFile file(path);
    if (sealed.isEmpty() || !file.open(QIODevice::WriteOnly)) {
        return false;
    }
    file.setPermissions(QFile::ReadOwner | QFile::WriteOwner);
    file.write(sealed);
    return file.commit();
}

QByteArray Texts::readSealed(const QString &path, const QByteArray &key) const
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? Crypto::unseal(key, file.readAll()) : QByteArray();
}

void Texts::loadPhone(const QString &deviceId)
{
    Phone &phone = m_phones[deviceId];
    phone.loaded = true;
    const QByteArray data = readSealed(folder(deviceId) + u"/index"_s, keyFor(deviceId));
    const QJsonObject index = QJsonDocument::fromJson(data).object();
    phone.since = index.contains("since"_L1) ? number(index, "since") : now() - FirstUnread;
    for (const QJsonValue &value : index.value("contacts"_L1).toArray()) {
        const QJsonObject contact = value.toObject();
        phone.contacts.append(contact);
        for (const QJsonValue &n : contact.value("numbers"_L1).toArray()) {
            phone.names.insert(normalised(n.toString()), text(contact, "name"));
        }
    }
    bool waiting = false;
    for (const QJsonValue &value : index.value("conversations"_L1).toArray()) {
        const QJsonObject o = value.toObject();
        Conversation c;
        c.id = text(o, "id");
        c.deviceId = deviceId;
        c.thread = number(o, "thread");
        c.people = o.value("people"_L1).toArray();
        c.last = o.value("last"_L1).toObject();
        c.pinned = o.value("pinned"_L1).toBool();
        c.muted = o.value("muted"_L1).toBool();
        c.draft = text(o, "draft");
        c.readUpTo = number(o, "readUpTo");
        c.hiddenUpTo = number(o, "hiddenUpTo");
        for (const QJsonValue &h : o.value("hidden"_L1).toArray()) {
            c.hidden.append(h.toString());
        }
        c.complete = o.value("complete"_L1).toBool();
        c.unread = o.value("unread"_L1).toInt();
        c.markedUnread = o.value("markedUnread"_L1).toBool();
        c.stateAt = number(o, "stateAt");
        waiting = o.value("waiting"_L1).toBool();
        if (!c.id.isEmpty()) {
            m_conversations.insert(c.id, c);
            // What waits for the phone has to be in memory to be sent.
            if (waiting) {
                loadMessages(m_conversations[c.id]);
            }
        }
    }
}

void Texts::loadMessages(Conversation &c)
{
    if (c.loaded) {
        return;
    }
    c.loaded = true;
    c.messages.clear();
    for (const QJsonValue &value : array(readSealed(folder(c.deviceId) + u"/t-"_s + c.id, keyFor(c.deviceId)))) {
        QJsonObject message = value.toObject();
        if (text(message, "state") == "sending"_L1) {
            message.insert(u"state"_s, u"waiting"_s);
        }
        c.messages.append(message);
    }
}

void Texts::save(const QString &conversation)
{
    if (const Conversation *c = find(conversation)) {
        m_dirty.insert(conversation);
        m_dirtyPhones.insert(c->deviceId);
        m_saveTimer->start();
    }
}

void Texts::saveNow()
{
    m_saveTimer->stop();
    const auto stored = [](QJsonObject message) {
        if (message.value("sensitive"_L1).toBool()) {
            message.remove(u"text"_s);
            message.remove(u"code"_s);
        }
        return message;
    };
    for (const QString &id : std::exchange(m_dirty, {})) {
        const Conversation *c = find(id);
        if (!c || !c->loaded) {
            continue;
        }
        const QString path = folder(c->deviceId) + u"/t-"_s + id;
        QJsonArray messages;
        for (const QJsonObject &message : c->messages) {
            // Something not sent yet is kept either way, or it would be lost.
            if (m_keep || text(message, "state") == "waiting"_L1 || text(message, "state") == "sending"_L1 || text(message, "state") == "failed"_L1) {
                messages.append(stored(message));
            }
        }
        if (messages.isEmpty()) {
            QFile::remove(path);
        } else {
            writeSealed(path, keyFor(c->deviceId), QJsonDocument(messages).toJson(QJsonDocument::Compact));
        }
    }
    for (const QString &deviceId : std::exchange(m_dirtyPhones, {})) {
        if (!m_phones.contains(deviceId)) {
            continue;
        }
        const Phone &phone = m_phones[deviceId];
        QJsonArray list;
        for (const Conversation &c : std::as_const(m_conversations)) {
            if (c.deviceId != deviceId) {
                continue;
            }
            const bool waiting = std::any_of(c.messages.cbegin(), c.messages.cend(), [](const QJsonObject &m) {
                return text(m, "state") == "waiting"_L1 || text(m, "state") == "sending"_L1;
            });
            list.append(QJsonObject{
                {u"id"_s, c.id}, {u"thread"_s, c.thread}, {u"people"_s, c.people}, {u"last"_s, m_keep ? stored(c.last) : QJsonObject()},
                {u"pinned"_s, c.pinned}, {u"muted"_s, c.muted}, {u"draft"_s, c.draft}, {u"readUpTo"_s, c.readUpTo},
                {u"hiddenUpTo"_s, c.hiddenUpTo}, {u"hidden"_s, QJsonArray::fromStringList(c.hidden)},
                {u"complete"_s, m_keep && c.complete}, {u"unread"_s, m_keep ? c.unread : 0}, {u"markedUnread"_s, c.markedUnread},
                {u"waiting"_s, waiting}, {u"stateAt"_s, c.stateAt},
            });
        }
        writeSealed(folder(deviceId) + u"/index"_s, keyFor(deviceId),
                    QJsonDocument(QJsonObject{{u"since"_s, phone.since}, {u"contacts"_s, m_keep ? phone.contacts : QJsonArray()}, {u"conversations"_s, list}})
                        .toJson(QJsonDocument::Compact));
        if (!m_keep) {
            // Pictures that are still to be sent stay.
            QSet<QString> needed;
            for (const Conversation &c : std::as_const(m_conversations)) {
                for (const QJsonObject &m : c.messages) {
                    if (text(m, "state") != "waiting"_L1 && text(m, "state") != "sending"_L1 && text(m, "state") != "failed"_L1) {
                        continue;
                    }
                    for (const QJsonValue &part : m.value("parts"_L1).toArray()) {
                        needed.insert(QString::fromLatin1(Crypto::sha256(text(part.toObject(), "id").toUtf8()).toHex()));
                    }
                }
            }
            QDir parts(folder(deviceId) + u"/parts"_s);
            for (const QString &name : parts.entryList(QDir::Files)) {
                if (!needed.contains(name)) {
                    parts.remove(name);
                }
            }
        }
    }
}

// Pop-ups

void Texts::popUp(const Conversation &c, const QJsonObject &message, bool reveal, uint replaces)
{
    if (!m_onBus) {
        return;
    }
    const bool installed = !QStandardPaths::findExecutable(u"wildos-messages"_s).isEmpty();
    const bool code = message.value("sensitive"_L1).toBool();
    const bool nameOnly = m_show == "name"_L1 && !reveal;
    const QString name = nameOf(c);
    const QString by = text(shownMessage(c, message), "by");
    const QJsonArray parts = message.value("parts"_L1).toArray();
    QString body = text(message, "text");
    if (body.isEmpty() && !parts.isEmpty()) {
        body = text(parts.first().toObject(), "mime").startsWith("image/"_L1) ? tr("Picture") : tr("File");
    }
    if (!by.isEmpty()) {
        body = tr("%1: %2", "who wrote it in a group, and the message").arg(by, body);
    }
    if (nameOnly) {
        body = tr("New message");
    } else if (code && m_hideCodes && !reveal) {
        body = tr("Your sign-in code is hidden");
    }
    QStringList actions;
    if (installed) {
        actions << u"default"_s << tr("Open");
    }
    QVariantMap hints{
        {u"desktop-entry"_s, installed ? App : u"org.wildos.Settings"_s},
        {u"x-kde-origin-name"_s, phoneName(c.deviceId)},
        {u"category"_s, u"im.received"_s},
        // Never sent on to another linked PC (forward.h).
        {u"x-wildos-link"_s, true},
    };
    if (code) {
        if (m_hideCodes && !reveal) {
            actions << u"show"_s << tr("Show");
        }
        actions << u"copy"_s << tr("Copy code");
        hints.insert(u"resident"_s, true);
    } else {
        actions << u"read"_s << tr("Mark as read") << u"inline-reply"_s << tr("Reply");
        hints.insert(u"x-kde-reply-placeholder-text"_s, tr("Reply to %1").arg(name));
        hints.insert(u"x-kde-reply-submit-button-text"_s, tr("Send"));
    }
    QDBusInterface server(Server, ServerPath, Server);
    const QDBusReply<uint> reply = server.call(u"Notify"_s, installed ? tr("Messages") : tr("Phone"), replaces, installed ? u"wildos-messages"_s : u"phone"_s,
                                               name, body.toHtmlEscaped(), actions, hints, code ? CodeStays : -1);
    if (reply.isValid() && reply.value()) {
        m_shown.insert(reply.value(), {c.id, text(message, "id"), code ? u"code"_s : u"text"_s, {}});
    }
}

void Texts::popUpFailed(const Conversation &c, const QJsonObject &message)
{
    if (!m_onBus) {
        return;
    }
    QDBusInterface server(Server, ServerPath, Server);
    const QDBusReply<uint> reply = server.call(u"Notify"_s, tr("Messages"), 0u, u"wildos-messages"_s, tr("Your message to %1 was not sent").arg(nameOf(c)),
                                               text(message, "text").toHtmlEscaped(),
                                               QStringList{u"default"_s, tr("Open"), u"retry"_s, tr("Try again")},
                                               QVariantMap{{u"desktop-entry"_s, App}, {u"x-wildos-link"_s, true}}, -1);
    if (reply.isValid() && reply.value()) {
        m_shown.insert(reply.value(), {c.id, text(message, "id"), u"failed"_s, {}});
    }
}

void Texts::closePopUps(const QString &conversation)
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

void Texts::fillIn(const QString &conversation, const QString &code)
{
    if (!m_onBus) {
        return;
    }
    QDBusMessage call = QDBusMessage::createMethodCall(u"org.wildos.CodeFill"_s, u"/org/wildos/CodeFill"_s, u"org.wildos.CodeFill"_s, u"Fill"_s);
    call.setArguments({code});
    call.setAutoStartService(false);
    // It waits a while for the page that asks for the code.
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(call, 90 * 1000), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, conversation, asked = now()](QDBusPendingCallWatcher *done) {
        const QDBusPendingReply<bool> reply = *done;
        const bool typed = reply.isValid() && reply.value();
        qInfo("wildos-link: the sign-in code was %s after %.1f s", typed ? "typed" : "not typed", double(now() - asked) / 1000);
        if (typed) {
            MarkRead(conversation, true);
        }
        done->deleteLater();
    });
}

void Texts::onActivationToken(uint id, const QString &token)
{
    if (const auto it = m_shown.find(id); it != m_shown.end()) {
        it->token = token;
    }
}

void Texts::onActionInvoked(uint id, const QString &key)
{
    const auto it = m_shown.constFind(id);
    if (it == m_shown.cend()) {
        return;
    }
    const Shown shown = it.value();
    Conversation *c = find(shown.conversation);
    const int at = c ? indexOf(*c, shown.message) : -1;
    if (key == "default"_L1) {
        openApp(shown.conversation, shown.token);
        closePopUps(shown.conversation);
    } else if (key == "read"_L1) {
        MarkRead(shown.conversation, true);
    } else if (key == "copy"_L1) {
        CopyCode(shown.conversation, shown.message);
        MarkRead(shown.conversation, true);
    } else if (key == "show"_L1 && at >= 0) {
        // The same pop-up, now with the words and only Copy.
        popUp(*c, c->messages.at(at), true, id);
    } else if (key == "retry"_L1) {
        Retry(shown.conversation, shown.message);
    }
}

void Texts::onReplied(uint id, const QString &words)
{
    const auto it = m_shown.constFind(id);
    if (it == m_shown.cend() || it->kind != "text"_L1 || words.trimmed().isEmpty()) {
        return;
    }
    const QString conversation = it->conversation;
    Send(conversation, words.trimmed(), {});
    MarkRead(conversation, true);
    if (const Conversation *c = find(conversation); c && !m_phones.value(c->deviceId).connected) {
        QDBusInterface(Server, ServerPath, Server)
            .call(QDBus::NoBlock, u"Notify"_s, tr("Messages"), 0u, u"wildos-messages"_s, nameOf(*c), tr("It will send when your phone is back"),
                  QStringList(), QVariantMap{{u"desktop-entry"_s, App}, {u"transient"_s, true}, {u"x-wildos-link"_s, true}}, 4000);
    }
}

void Texts::onClosed(uint id, uint)
{
    // The reply and the action come before this, so nothing is lost.
    m_shown.remove(id);
}

void Texts::openApp(const QString &conversation, const QString &token)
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

void Texts::onNameOwnerChanged(const QString &name, const QString &, const QString &after)
{
    if (!m_messengers.isEmpty() && name == m_messengers) {
        // Gone, so the phone's own notifications are all there is again.
        m_messengers.clear();
        m_messengersUnread = 0;
        sendCount();
        Q_EMIT messengersChanged({});
    }
    if (after.isEmpty()) {
        m_open.remove(name);
    } else if (name == "org.kde.plasmashell"_L1) {
        // A taskbar that has just started knows no counts.
        QTimer::singleShot(3000, this, [this] {
            sendCount(true);
        });
    }
}

void Texts::sendCount(bool always)
{
    int count = 0;
    for (const Conversation &c : std::as_const(m_conversations)) {
        count += c.muted ? 0 : c.unread;
    }
    count += m_messengersUnread;
    if (!m_onBus || (count == m_count && !always)) {
        return;
    }
    m_count = count;
    QDBusMessage update = QDBusMessage::createSignal(Path, u"com.canonical.Unity.LauncherEntry"_s, u"Update"_s);
    update << u"application://org.wildos.messages.desktop"_s
           << QVariantMap{{u"count"_s, qlonglong(count)}, {u"count-visible"_s, count > 0}};
    QDBusConnection::sessionBus().send(update);
}
