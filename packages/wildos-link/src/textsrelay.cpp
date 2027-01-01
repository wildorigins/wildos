// The texts of a phone that is linked to another of the person's PCs. The PC
// that has the phone hands its texts on over the link the two PCs already
// have, and sends what is written on the other one. Part of Texts (texts.h).
//
// Only the switch of the PC that has the phone counts ("messages" for that
// device), so a PC cannot help itself to another's texts. Packets, all of
// that feature:
//   wildos.messages.ask     which phones do you have?
//   wildos.messages.phones  {phones: [{id, name, android, on, results,
//                           pictures, history}]}
//   wildos.messages.packet  {phone, type, body}, a phone's own packet, either
//                           way, with its payload when it has one
//   wildos.messages.state   {phone, conversations: [{people, readUpTo, at,
//                           pinned, muted, markedUnread}]}
#include "texts.h"

#include "crypto.h"
#include "packet.h"
#include "service.h"

#include <QBuffer>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QSaveFile>
#include <QTimer>

#include <algorithm>

using namespace Qt::StringLiterals;

namespace
{
const QString Feature = u"messages"_s;
constexpr int MostPhones = 16;
constexpr int StatesAtOnce = 200;
// A phone's packet can be close to the longest line there is, and it gets a
// little longer on the way.
constexpr int LongestBody = MaxPacketLine - 64 * 1024;

QString text(const QJsonObject &object, const char *key)
{
    return object.value(QLatin1String(key)).toString();
}

qint64 number(const QJsonObject &object, const char *key)
{
    return qint64(object.value(QLatin1String(key)).toDouble());
}

// It names a folder here, and comes from another PC.
bool sound(const QString &id)
{
    static const QRegularExpression plain(u"\\A[A-Za-z0-9_-]{8,128}\\z"_s);
    return plain.match(id).hasMatch();
}
}

bool Texts::direct(const QString &phone) const
{
    return m_service->store()->device(phone) != nullptr;
}

bool Texts::sharesWith(const QString &pc) const
{
    const DeviceRecord *record = m_service->store()->device(pc);
    return record && record->type == "desktop"_L1 && record->enabled.value(Feature) && m_service->reachable(pc);
}

QStringList Texts::sharing(const QString &except) const
{
    QStringList pcs;
    for (const DeviceRecord &record : m_service->store()->devices()) {
        if (record.id != except && sharesWith(record.id)) {
            pcs.append(record.id);
        }
    }
    return pcs;
}

// To the phone, or to the PC it is linked to.
bool Texts::tell(const QString &phone, const QString &type, const QJsonObject &body)
{
    if (direct(phone)) {
        return m_service->sendPacket(phone, Packet::make(type, body));
    }
    const Phone known = m_phones.value(phone);
    return known.connected && m_service->sendPacket(known.through, Packet::make(u"wildos.messages.packet"_s, {{u"phone"_s, phone}, {u"type"_s, type}, {u"body"_s, body}}));
}

bool Texts::tellWithPayload(const QString &phone, const QString &type, const QJsonObject &body, const QByteArray &data)
{
    auto *source = new QBuffer;
    source->setData(data);
    source->open(QIODevice::ReadOnly);
    if (direct(phone)) {
        return m_service->sendWithPayload(phone, Packet::make(type, body), source, data.size()) != 0;
    }
    return m_service->sendWithPayload(m_phones.value(phone).through,
                                      Packet::make(u"wildos.messages.packet"_s, {{u"phone"_s, phone}, {u"type"_s, type}, {u"body"_s, body}}), source, data.size())
        != 0;
}

// What a phone linked here said, or what was sent to it from here, for the
// PCs that get its texts.
void Texts::handOn(const QString &phone, const QString &type, const QJsonObject &body, const QString &except)
{
    const QStringList pcs = sharing(except);
    if (pcs.isEmpty() || !direct(phone)) {
        return;
    }
    if (QJsonDocument(body).toJson(QJsonDocument::Compact).size() > LongestBody) {
        const QJsonArray messages = body.value("messages"_L1).toArray();
        if (messages.size() < 2) {
            return;
        }
        QJsonArray first;
        QJsonArray rest;
        for (qsizetype i = 0; i < messages.size(); ++i) {
            (i < messages.size() / 2 ? first : rest).append(messages.at(i));
        }
        QJsonObject part = body;
        part.insert(u"messages"_s, rest);
        handOn(phone, type, part, except);
        // Where the history ends is said once, with the last of it.
        part.remove(u"range"_s);
        part.insert(u"messages"_s, first);
        handOn(phone, type, part, except);
        return;
    }
    for (const QString &pc : pcs) {
        m_service->sendPacket(pc, Packet::make(u"wildos.messages.packet"_s, {{u"phone"_s, phone}, {u"type"_s, type}, {u"body"_s, body}}));
    }
}

void Texts::tellPhones()
{
    QJsonArray list;
    for (const DeviceRecord &record : m_service->store()->devices()) {
        if (record.type != "phone"_L1 || !record.enabled.value(u"sms"_s)) {
            continue;
        }
        const Phone phone = m_phones.value(record.id);
        list.append(QJsonObject{
            {u"id"_s, record.id},
            {u"name"_s, record.name},
            {u"android"_s, record.formFactor == "android"_L1},
            {u"on"_s, phone.connected},
            {u"results"_s, phone.results},
            {u"pictures"_s, phone.pictures},
            {u"history"_s, phone.history || phone.answered},
        });
    }
    for (const QString &pc : sharing()) {
        if (!m_told.contains(pc) || m_told.value(pc) != list) {
            m_told.insert(pc, list);
            m_service->sendPacket(pc, Packet::make(u"wildos.messages.phones"_s, {{u"phones"_s, list}}));
        }
    }
}

// A linked PC came, went, or changed its switch.
void Texts::onPc(const QString &pc)
{
    const bool here = m_service->reachable(pc);
    if (!sharesWith(pc)) {
        m_told.remove(pc);
    } else if (!m_told.contains(pc)) {
        tellPhones();
        for (const QString &phone : m_phones.keys()) {
            if (direct(phone)) {
                sendStates(pc, phone);
            }
        }
    }
    const bool offers = m_service->offers(pc, Feature);
    if (here && !offers) {
        // Switched off over there, and its texts go from here with it.
        for (const QString &phone : phonesThrough(pc)) {
            forgetPhone(phone);
        }
        saveRelayed();
        Q_EMIT ConversationsChanged();
        sendCount();
    } else if (here && !m_offering.contains(pc)) {
        m_service->sendPacket(pc, Packet::make(u"wildos.messages.ask"_s));
    } else if (!here) {
        for (const QString &phone : phonesThrough(pc)) {
            setConnected(phone, false);
        }
    }
    if (here && offers) {
        m_offering.insert(pc);
    } else {
        m_offering.remove(pc);
    }
    Q_EMIT PhonesChanged();
}

QStringList Texts::phonesThrough(const QString &pc) const
{
    QStringList phones;
    for (auto it = m_phones.cbegin(); it != m_phones.cend(); ++it) {
        if (it->through == pc) {
            phones.append(it.key());
        }
    }
    return phones;
}

void Texts::onRelay(const QString &pc, const QString &type, const QJsonObject &body, qint64 packetId, bool hasPayload)
{
    const DeviceRecord *record = m_service->store()->device(pc);
    if (!record || record->type != "desktop"_L1) {
        return;
    }
    if (type == "wildos.messages.ask"_L1) {
        if (sharesWith(pc)) {
            m_told.remove(pc);
            onPc(pc);
        }
    } else if (type == "wildos.messages.phones"_L1) {
        if (m_service->offers(pc, Feature)) {
            onPhones(pc, body.value("phones"_L1).toArray());
        }
    } else if (type == "wildos.messages.state"_L1) {
        const QString phone = text(body, "phone");
        if (direct(phone) ? sharesWith(pc) : m_phones.value(phone).through == pc) {
            onStates(pc, phone, body.value("conversations"_L1).toArray());
        }
    } else if (type == "wildos.messages.packet"_L1) {
        // One at a time: a message is not to overtake its own picture.
        m_arrived[pc].append({body, packetId, hasPayload});
        if (m_arrived.value(pc).size() == 1) {
            nextArrived(pc);
        }
    }
}

void Texts::nextArrived(const QString &pc)
{
    while (!m_arrived.value(pc).isEmpty()) {
        const Arrived next = m_arrived.value(pc).first();
        const QString phone = text(next.body, "phone");
        const QString type = text(next.body, "type");
        const QJsonObject body = next.body.value("body"_L1).toObject();
        const bool mine = direct(phone) && sharesWith(pc);
        const bool theirs = !direct(phone) && !m_phones.value(phone).through.isEmpty() && m_phones.value(phone).through == pc;
        const QString part = mine && type == "wildos.sms.file"_L1 ? text(body, "id") : theirs && type == "kdeconnect.sms.attachment_file"_L1 ? text(body, "filename") : QString();
        if (next.payload && !part.isEmpty()) {
            auto *buffer = new QBuffer(this);
            buffer->open(QIODevice::WriteOnly);
            m_service->fetchPayload(pc, next.packetId, buffer, [this, pc, phone, part, mine, buffer](bool ok, const QString &error) {
                if (mine && ok) {
                    writeSealed(partFile(phone, part), keyFor(phone), buffer->data());
                } else if (!mine) {
                    gotPart(phone, part, ok, buffer->data(), error);
                }
                buffer->deleteLater();
                if (!m_arrived.value(pc).isEmpty()) {
                    m_arrived[pc].removeFirst();
                }
                // From the event loop, so a long row of them is no recursion.
                QTimer::singleShot(0, this, [this, pc] {
                    nextArrived(pc);
                });
            });
            return;
        }
        m_arrived[pc].removeFirst();
        if (mine) {
            forPhone(pc, phone, type, body);
        } else if (theirs) {
            fromPhone(phone, type, body);
        }
    }
    m_arrived.remove(pc);
}

// Another PC wants something of a phone that is linked here.
void Texts::forPhone(const QString &pc, const QString &phone, const QString &type, const QJsonObject &body)
{
    static const QStringList plain{u"kdeconnect.sms.request_conversations"_s, u"kdeconnect.sms.request_conversation"_s, u"wildos.sms.contacts.request"_s,
                                   u"wildos.sms.read"_s};
    if (plain.contains(type)) {
        m_service->sendPacket(phone, Packet::make(type, body));
    } else if (type == "kdeconnect.sms.request_attachment"_L1) {
        const QString part = text(body, "unique_identifier");
        if (const QByteArray here = readSealed(partFile(phone, part), keyFor(phone)); !here.isEmpty()) {
            givePart(pc, phone, part, here);
        } else if (body.contains("part_id"_L1)) {
            m_wanted[phone + u':' + part].insert(pc);
            m_service->sendPacket(phone, Packet::make(type, body));
        }
    } else if (type == "kdeconnect.sms.request"_L1) {
        // Kept here like one written here, so it is in this PC's copy too,
        // and goes later if the phone has just left.
        const QString id = text(body, "id");
        Conversation *c = adopt(phone, body);
        const int at = c ? indexOf(*c, id) : -1;
        if (at < 0) {
            return;
        }
        QJsonObject message = c->messages.at(at);
        if (const QString state = text(message, "state"); state == "waiting"_L1 || state == "failed"_L1) {
            transmit(*c, message);
            c->messages[at] = message;
        }
        const QString state = text(message, "state");
        recount(*c);
        changed(c->id);
        if (state == "sent"_L1 || state == "failed"_L1) {
            m_service->sendPacket(pc, Packet::make(u"wildos.messages.packet"_s,
                                                   {{u"phone"_s, phone}, {u"type"_s, u"wildos.sms.result"_s},
                                                    {u"body"_s, QJsonObject{{u"id"_s, id}, {u"state"_s, state}, {u"reason"_s, text(message, "error")}}}}));
        }
        handOn(phone, type, body, pc);
    }
}

// What a phone linked to another PC said, or what that PC sent to it.
void Texts::fromPhone(const QString &phone, const QString &type, const QJsonObject &body)
{
    if (type == "kdeconnect.sms.messages"_L1) {
        onMessages(phone, body);
    } else if (type == "wildos.sms.result"_L1) {
        onResult(phone, body);
    } else if (type == "wildos.sms.contacts"_L1) {
        onContacts(phone, body);
    } else if (type == "kdeconnect.sms.request"_L1) {
        if (Conversation *c = adopt(phone, body)) {
            const int at = indexOf(*c, text(body, "id"));
            QJsonObject message = c->messages.at(at);
            if (text(message, "state") == "waiting"_L1 || text(message, "state") == "failed"_L1) {
                message.insert(u"state"_s, m_phones.value(phone).results ? u"sending"_s : u"passed"_s);
                message.insert(u"handed"_s, QDateTime::currentMSecsSinceEpoch());
                c->messages[at] = message;
                m_overdue->start();
            }
            recount(*c);
            changed(c->id);
        }
    }
}

// A message another PC wrote, from what it asked of the phone.
Texts::Conversation *Texts::adopt(const QString &phone, const QJsonObject &body)
{
    const QString id = text(body, "id");
    QJsonArray people;
    for (const QJsonValue &value : body.value("addresses"_L1).toArray()) {
        const QString address = text(value.toObject(), "address").trimmed().left(64);
        if (!address.isEmpty() && people.size() < 100) {
            people.append(QJsonObject{{u"address"_s, address}, {u"name"_s, QString()}});
        }
    }
    if (people.isEmpty() || !id.startsWith("pc-"_L1) || id.size() > 64) {
        return nullptr;
    }
    Conversation &c = obtain(phone, people, -1);
    loadMessages(c);
    if (indexOf(c, id) >= 0) {
        return &c;
    }
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    QJsonArray parts;
    for (const QJsonValue &value : body.value("files"_L1).toArray()) {
        const QJsonObject file = value.toObject();
        if (parts.size() < 20) {
            parts.append(QJsonObject{{u"id"_s, text(file, "id").left(200)}, {u"mime"_s, text(file, "mime").left(100)}, {u"name"_s, text(file, "name").left(200)}});
        }
    }
    QJsonObject message{{u"id"_s, id}, {u"out"_s, true}, {u"text"_s, text(body, "messageBody").left(20000)},
                        {u"time"_s, c.messages.isEmpty() ? now : std::max(now, number(c.messages.last(), "time") + 1)}, {u"seen"_s, now},
                        {u"state"_s, u"waiting"_s},
                        // The PC it was written on is the one to say it failed.
                        {u"elsewhere"_s, true}};
    if (!parts.isEmpty()) {
        message.insert(u"parts"_s, parts);
    }
    c.messages.append(message);
    return &c;
}

void Texts::givePart(const QString &pc, const QString &phone, const QString &part, const QByteArray &data)
{
    auto *source = new QBuffer;
    source->setData(data);
    source->open(QIODevice::ReadOnly);
    m_service->sendWithPayload(pc,
                               Packet::make(u"wildos.messages.packet"_s, {{u"phone"_s, phone}, {u"type"_s, u"kdeconnect.sms.attachment_file"_s},
                                                                         {u"body"_s, QJsonObject{{u"filename"_s, part}}}}),
                               source, data.size());
}

void Texts::onPhones(const QString &pc, const QJsonArray &list)
{
    QStringList named;
    for (const QJsonValue &value : list) {
        const QJsonObject about = value.toObject();
        const QString id = text(about, "id");
        // One that is linked here too is read from itself.
        if (!sound(id) || id == m_service->store()->deviceId() || direct(id) || named.size() >= MostPhones) {
            continue;
        }
        if (const auto it = m_phones.constFind(id); it != m_phones.cend() && it->through != pc) {
            continue;
        }
        named.append(id);
        Phone &phone = m_phones[id];
        phone.through = pc;
        phone.name = text(about, "name").simplified().left(64);
        phone.android = about.value("android"_L1).toBool();
        if (!phone.loaded) {
            loadPhone(id);
        }
        setConnected(id, about.value("on"_L1).toBool());
        Phone &now = m_phones[id];
        if (now.connected) {
            const bool couldRead = now.history;
            now.results = about.value("results"_L1).toBool();
            now.pictures = about.value("pictures"_L1).toBool();
            now.history = about.value("history"_L1).toBool();
            if (now.history && !couldRead) {
                tell(id, u"kdeconnect.sms.request_conversations"_s);
            }
            flush(id);
        }
        sendStates(pc, id);
    }
    for (const QString &id : phonesThrough(pc)) {
        if (!named.contains(id)) {
            forgetPhone(id);
        }
    }
    saveRelayed();
    Q_EMIT PhonesChanged();
    Q_EMIT ConversationsChanged();
    sendCount();
}

// Which phones come through which PC, so their copies open after a restart
// with that PC away.
void Texts::saveRelayed() const
{
    QJsonObject list;
    for (auto it = m_phones.cbegin(); it != m_phones.cend(); ++it) {
        if (!it->through.isEmpty()) {
            list.insert(it.key(), QJsonObject{{u"through"_s, it->through}, {u"name"_s, it->name}, {u"android"_s, it->android}});
        }
    }
    const QString path = m_directory + u"/through.json"_s;
    if (list.isEmpty()) {
        QFile::remove(path);
        return;
    }
    QDir().mkpath(m_directory);
    QFile::setPermissions(m_directory, QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner);
    QSaveFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.setPermissions(QFile::ReadOwner | QFile::WriteOwner);
        file.write(QJsonDocument(list).toJson(QJsonDocument::Compact));
        file.commit();
    }
}

void Texts::loadRelayed()
{
    QFile file(m_directory + u"/through.json"_s);
    const QJsonObject list = file.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(file.readAll()).object() : QJsonObject();
    for (auto it = list.begin(); it != list.end(); ++it) {
        const QJsonObject about = it.value().toObject();
        if (!sound(it.key()) || direct(it.key()) || !direct(text(about, "through"))) {
            continue;
        }
        Phone &phone = m_phones[it.key()];
        phone.through = text(about, "through");
        phone.name = text(about, "name");
        phone.android = about.value("android"_L1).toBool();
        loadPhone(it.key());
    }
}

// What was read, pinned or muted on one PC is on the others. What is deleted
// is deleted from that PC only, as it says there.

QJsonObject Texts::stateOf(const Conversation &c) const
{
    return {{u"people"_s, c.people},   {u"readUpTo"_s, c.readUpTo}, {u"at"_s, c.stateAt},
            {u"pinned"_s, c.pinned},   {u"muted"_s, c.muted},       {u"markedUnread"_s, c.markedUnread}};
}

void Texts::sendStates(const QString &pc, const QString &phone)
{
    QJsonArray list;
    const auto send = [&] {
        m_service->sendPacket(pc, Packet::make(u"wildos.messages.state"_s, {{u"phone"_s, phone}, {u"conversations"_s, list}}));
        list = {};
    };
    for (const Conversation &c : std::as_const(m_conversations)) {
        if (c.deviceId != phone || (c.stateAt == 0 && c.readUpTo <= m_phones.value(phone).since)) {
            continue;
        }
        list.append(stateOf(c));
        if (list.size() >= StatesAtOnce) {
            send();
        }
    }
    if (!list.isEmpty()) {
        send();
    }
}

void Texts::shareState(const Conversation &c, const QString &except)
{
    const QJsonObject body{{u"phone"_s, c.deviceId}, {u"conversations"_s, QJsonArray{stateOf(c)}}};
    if (!direct(c.deviceId)) {
        if (const QString pc = m_phones.value(c.deviceId).through; pc != except) {
            m_service->sendPacket(pc, Packet::make(u"wildos.messages.state"_s, body));
        }
        return;
    }
    for (const QString &pc : sharing(except)) {
        m_service->sendPacket(pc, Packet::make(u"wildos.messages.state"_s, body));
    }
}

void Texts::onStates(const QString &pc, const QString &phone, const QJsonArray &list)
{
    // A clock that is ahead over there is not to win for ever.
    const qint64 latest = QDateTime::currentMSecsSinceEpoch() + 60 * 1000;
    for (const QJsonValue &value : list) {
        const QJsonObject state = value.toObject();
        QJsonArray people;
        for (const QJsonValue &p : state.value("people"_L1).toArray()) {
            const QString address = text(p.toObject(), "address").trimmed().left(64);
            if (!address.isEmpty() && people.size() < 100) {
                people.append(QJsonObject{{u"address"_s, address}, {u"name"_s, text(p.toObject(), "name").left(100)}});
            }
        }
        if (people.isEmpty()) {
            continue;
        }
        Conversation &c = obtain(phone, people, -1);
        bool news = false;
        if (const qint64 read = std::min(number(state, "readUpTo"), latest); read > c.readUpTo) {
            c.readUpTo = read;
            news = true;
        }
        if (const qint64 at = std::min(number(state, "at"), latest); at > c.stateAt) {
            c.stateAt = at;
            c.pinned = state.value("pinned"_L1).toBool();
            c.muted = state.value("muted"_L1).toBool();
            c.markedUnread = state.value("markedUnread"_L1).toBool();
            news = true;
        }
        if (!news) {
            continue;
        }
        loadMessages(c);
        recount(c);
        if (c.unread == 0 || c.muted) {
            closePopUps(c.id);
        }
        changed(c.id);
        shareState(c, pc);
    }
}

QString Texts::Computers()
{
    QJsonArray list;
    for (const DeviceRecord &record : m_service->store()->devices()) {
        if (record.type == "desktop"_L1) {
            list.append(QJsonObject{
                {u"id"_s, record.id},
                {u"name"_s, record.name},
                {u"connected"_s, m_service->reachable(record.id)},
                {u"shared"_s, record.enabled.value(Feature)},
                {u"offers"_s, m_offering.contains(record.id) || !phonesThrough(record.id).isEmpty()},
            });
        }
    }
    return QString::fromUtf8(QJsonDocument(list).toJson(QJsonDocument::Compact));
}

void Texts::ShareWith(const QString &computer, bool on)
{
    if (const DeviceRecord *record = m_service->store()->device(computer); record && record->type == "desktop"_L1) {
        m_service->SetFeature(computer, Feature, on);
    }
}
