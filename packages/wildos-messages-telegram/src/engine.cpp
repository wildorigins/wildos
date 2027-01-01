#include "engine.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QImageReader>
#include <QLocale>
#include <QMimeDatabase>
#include <QRegularExpression>
#include <QSysInfo>
#include <QTimer>

#include <algorithm>
#include <memory>

using namespace Qt::StringLiterals;

namespace
{
// Telegram's own account, which sends sign-in codes.
constexpr qint64 TelegramItself = 777000;
// Conversations whose messages stay in memory.
constexpr int Remembered = 8;
constexpr int Forever = 366 * 24 * 3600;
// Sets of stickers offered, the ones used last first.
constexpr int StickerSets = 12;

QString type(const QJsonObject &object)
{
    return object.value("@type"_L1).toString();
}

// TDLib writes 64 bit numbers as text in places.
qint64 number(const QJsonValue &value)
{
    return value.isString() ? value.toString().toLongLong() : value.toInteger();
}

qint64 idOf(const QJsonObject &message)
{
    return number(message.value("id"_L1));
}

QString nameOfError(const QJsonObject &error)
{
    const QString words = error.value("message"_L1).toString();
    const int code = error.value("code"_L1).toInt();
    if (words.contains("PHONE_NUMBER_INVALID"_L1)) return u"number"_s;
    if (words.contains("PHONE_NUMBER_BANNED"_L1)) return u"banned"_s;
    if (words.contains("PHONE_CODE_INVALID"_L1) || words.contains("PHONE_CODE_EMPTY"_L1)) return u"code"_s;
    if (words.contains("PHONE_CODE_EXPIRED"_L1)) return u"code-old"_s;
    if (words.contains("PASSWORD_HASH_INVALID"_L1)) return u"password"_s;
    if (words.contains("FLOOD_WAIT"_L1) || code == 429) return u"too-often"_s;
    if (code == 500 || words.contains("network"_L1, Qt::CaseInsensitive)) return u"offline"_s;
    return u"other"_s;
}

QString fileId(const QJsonObject &file)
{
    // TDLib counts its files anew each time it starts, so the number alone
    // could show one person's picture for another's.
    const int id = file.value("id"_L1).toInt();
    const QString unique = file.value("remote"_L1).toObject().value("unique_id"_L1).toString();
    return id ? QString::number(id) + (unique.isEmpty() ? QString() : u':' + unique) : QString();
}

int numberOfFile(const QString &id)
{
    return id.section(u':', 0, 0).toInt();
}

QJsonObject kindOfReaction(const QString &emoji)
{
    return {{"@type"_L1, u"reactionTypeEmoji"_s}, {"emoji"_L1, emoji}};
}

QJsonObject formatted(const QString &words)
{
    QJsonObject text{{"@type"_L1, u"formattedText"_s}, {"text"_L1, words}};
    if (!words.isEmpty()) {
        text.insert("entities"_L1, Td::execute({{"@type"_L1, u"getTextEntities"_s}, {"text"_L1, words}}).value("entities"_L1));
    }
    return text;
}

// Which words are bold, a link and so on, counted the way JavaScript does.
QJsonArray marks(const QJsonObject &text)
{
    static const QHash<QString, QString> kinds{
        {u"textEntityTypeBold"_s, u"bold"_s}, {u"textEntityTypeItalic"_s, u"italic"_s},
        {u"textEntityTypeUnderline"_s, u"underline"_s}, {u"textEntityTypeStrikethrough"_s, u"strike"_s},
        {u"textEntityTypeSpoiler"_s, u"spoiler"_s}, {u"textEntityTypeCode"_s, u"code"_s},
        {u"textEntityTypePre"_s, u"code"_s}, {u"textEntityTypePreCode"_s, u"code"_s},
        {u"textEntityTypeUrl"_s, u"link"_s}, {u"textEntityTypeTextUrl"_s, u"link"_s},
        {u"textEntityTypeEmailAddress"_s, u"link"_s},
    };
    const QString words = text.value("text"_L1).toString();
    QJsonArray list;
    for (const QJsonValue &value : text.value("entities"_L1).toArray()) {
        const QJsonObject entity = value.toObject();
        const QJsonObject about = entity.value("type"_L1).toObject();
        const QString kind = kinds.value(type(about));
        if (kind.isEmpty()) {
            continue;
        }
        const int from = entity.value("offset"_L1).toInt();
        const int length = entity.value("length"_L1).toInt();
        QJsonObject mark{{"from"_L1, from}, {"length"_L1, length}, {"kind"_L1, kind}};
        if (kind == "link"_L1) {
            const QString own = about.value("url"_L1).toString();
            const QString there = words.mid(from, length);
            mark.insert("url"_L1, !own.isEmpty() ? own : type(about) == "textEntityTypeEmailAddress"_L1 ? u"mailto:"_s + there : there.contains("://"_L1) ? there : u"https://"_s + there);
        }
        list.append(mark);
    }
    return list;
}

}

Engine::Engine(Out out, QObject *parent)
    : QObject(parent)
    , m_out(std::move(out))
{
    connect(&m_td, &Td::update, this, &Engine::update);
}

void Engine::reply(const QJsonObject &request, QJsonObject answer)
{
    answer.insert("type"_L1, u"reply"_s);
    answer.insert("n"_L1, request.value("n"_L1));
    m_out(answer);
}

void Engine::handle(const QJsonObject &request)
{
    const QString op = request.value("op"_L1).toString();
    const qint64 chat = number(request.value("chat"_L1));
    const qint64 message = number(request.value("message"_L1));
    if (op == "start"_L1) {
        start(request);
    } else if (op == "sign-in"_L1) {
        const QString step = request.value("step"_L1).toString();
        const QString value = request.value("value"_L1).toString();
        if (step == "qr"_L1) {
            m_byPhone = false;
            ask({{"@type"_L1, u"requestQrCodeAuthentication"_s}, {"other_user_ids"_L1, QJsonArray()}});
        } else if (step == "by-phone"_L1) {
            m_byPhone = true;
            if (m_state == "scan"_L1) {
                // Waiting for a scan, Telegram takes nothing else.
                m_again = true;
                say(u"phone"_s);
                m_td.send({{"@type"_L1, u"logOut"_s}});
            }
        } else if (step == "phone"_L1) {
            m_byPhone = true;
            m_number = value;
            m_number.remove(QRegularExpression(u"[^0-9+]"_s));
            if (!m_again) {
                sendNumber();
            }
        } else if (step == "code"_L1) {
            ask({{"@type"_L1, u"checkAuthenticationCode"_s}, {"code"_L1, value.trimmed()}});
        } else if (step == "password"_L1) {
            ask({{"@type"_L1, u"checkAuthenticationPassword"_s}, {"password"_L1, value}});
        } else if (step == "resend"_L1) {
            ask({{"@type"_L1, u"resendAuthenticationCode"_s}});
        }
    } else if (op == "sign-out"_L1) {
        m_leaving = true;
        m_td.send({{"@type"_L1, u"logOut"_s}});
    } else if (op == "history"_L1) {
        answerHistory(request);
    } else if (op == "file"_L1) {
        answerFile(request);
    } else if (op == "send"_L1) {
        sendMessage(request);
    } else if (op == "open"_L1) {
        if (chat != m_open) {
            if (chat) {
                chatChanged(chat);
            }
            if (m_open) {
                m_td.send({{"@type"_L1, u"closeChat"_s}, {"chat_id"_L1, m_open}});
            }
            m_open = chat;
            if (chat) {
                m_td.send({{"@type"_L1, u"openChat"_s}, {"chat_id"_L1, chat}});
            }
        }
    } else if (op == "read"_L1) {
        const bool read = request.value("on"_L1).toBool();
        if (read) {
            // What is shown, so Telegram hears of the views it should.
            QJsonArray seen;
            const QList<QJsonObject> &known = m_history.value(chat).messages;
            for (qsizetype i = 0; i < std::min<qsizetype>(known.size(), 30); ++i) {
                seen.append(idOf(known.at(i)));
            }
            if (seen.isEmpty()) {
                seen.append(idOf(m_chats.value(chat).value("last_message"_L1).toObject()));
            }
            m_td.send({{"@type"_L1, u"viewMessages"_s}, {"chat_id"_L1, chat}, {"message_ids"_L1, seen}, {"force_read"_L1, true}});
        }
        if (read == m_chats.value(chat).value("is_marked_as_unread"_L1).toBool()) {
            m_td.send({{"@type"_L1, u"toggleChatIsMarkedAsUnread"_s}, {"chat_id"_L1, chat}, {"is_marked_as_unread"_L1, !read}});
        }
    } else if (op == "pin"_L1) {
        m_td.send({{"@type"_L1, u"toggleChatIsPinned"_s},
                   {"chat_list"_L1, QJsonObject{{"@type"_L1, archived(chat) ? u"chatListArchive"_s : u"chatListMain"_s}}},
                   {"chat_id"_L1, chat},
                   {"is_pinned"_L1, request.value("on"_L1).toBool()}});
    } else if (op == "archive"_L1) {
        m_td.send({{"@type"_L1, u"addChatToList"_s},
                   {"chat_id"_L1, chat},
                   {"chat_list"_L1, QJsonObject{{"@type"_L1, request.value("on"_L1).toBool() ? u"chatListArchive"_s : u"chatListMain"_s}}}});
    } else if (op == "mute"_L1) {
        QJsonObject settings = m_chats.value(chat).value("notification_settings"_L1).toObject();
        settings.insert("@type"_L1, u"chatNotificationSettings"_s);
        settings.insert("use_default_mute_for"_L1, false);
        settings.insert("mute_for"_L1, request.value("on"_L1).toBool() ? Forever : 0);
        m_td.send({{"@type"_L1, u"setChatNotificationSettings"_s}, {"chat_id"_L1, chat}, {"notification_settings"_L1, settings}});
    } else if (op == "retry"_L1) {
        m_td.send({{"@type"_L1, u"resendMessages"_s}, {"chat_id"_L1, chat}, {"message_ids"_L1, QJsonArray{message}}});
    } else if (op == "delete"_L1) {
        m_td.send({{"@type"_L1, u"deleteMessages"_s},
                   {"chat_id"_L1, chat},
                   {"message_ids"_L1, QJsonArray{message}},
                   {"revoke"_L1, request.value("everyone"_L1).toBool()}});
    } else if (op == "can"_L1) {
        answerCan(request);
    } else if (op == "edit"_L1) {
        edit(chat, message, request.value("text"_L1).toString().trimmed());
    } else if (op == "react"_L1) {
        QJsonObject react{{"chat_id"_L1, chat}, {"message_id"_L1, message}, {"reaction_type"_L1, kindOfReaction(request.value("emoji"_L1).toString())}};
        react.insert("@type"_L1, request.value("on"_L1).toBool() ? u"addMessageReaction"_s : u"removeMessageReaction"_s);
        m_td.send(react, [this, chat](const QJsonObject &answer) {
            if (type(answer) == "error"_L1) {
                m_out({{"type"_L1, u"refused"_s}, {"chat"_L1, QString::number(chat)}, {"error"_L1, u"reaction"_s}});
            }
        });
    } else if (op == "typing"_L1) {
        const QString kind = request.value("on"_L1).toBool() ? request.value("voice"_L1).toBool() ? u"chatActionRecordingVoiceNote"_s : u"chatActionTyping"_s : u"chatActionCancel"_s;
        m_td.send({{"@type"_L1, u"sendChatAction"_s}, {"chat_id"_L1, chat}, {"action"_L1, QJsonObject{{"@type"_L1, kind}}}});
    } else if (op == "gifs"_L1) {
        answerGifs(request);
    } else if (op == "stickers"_L1) {
        answerStickers(request);
    } else if (op == "sponsor-seen"_L1 || op == "sponsor-open"_L1) {
        const bool seen = op == "sponsor-seen"_L1;
        m_td.send({{"@type"_L1, seen ? u"viewMessages"_s : u"clickChatSponsoredMessage"_s},
                   {"chat_id"_L1, chat},
                   seen ? std::pair<QString, QJsonValue>{u"message_ids"_s, QJsonArray{message}} : std::pair<QString, QJsonValue>{u"message_id"_s, message}});
    } else if (op == "search"_L1) {
        m_td.send({{"@type"_L1, u"searchMessages"_s},
                   {"query"_L1, request.value("words"_L1).toString()},
                   {"offset"_L1, QString()},
                   {"limit"_L1, 50}},
                  [this, request](const QJsonObject &answer) {
                      QJsonArray found;
                      for (const QJsonValue &value : answer.value("messages"_L1).toArray()) {
                          const QJsonObject message = value.toObject();
                          const qint64 chat = number(message.value("chat_id"_L1));
                          QJsonObject hit = shown(message);
                          if (!listed(chat) || hit.value("sensitive"_L1).toBool()) {
                              continue;
                          }
                          hit.insert("chat"_L1, QString::number(chat));
                          hit.insert("name"_L1, titleOf(chat));
                          hit.insert("group"_L1, kindOf(chat) == "group"_L1);
                          hit.remove("parts"_L1);
                          found.append(hit);
                      }
                      reply(request, {{"found"_L1, found}});
                  });
    } else if (op == "contacts"_L1) {
        m_td.send({{"@type"_L1, u"getContacts"_s}}, [this, request](const QJsonObject &answer) {
            QJsonArray people;
            for (const QJsonValue &value : answer.value("user_ids"_L1).toArray()) {
                const QJsonObject user = m_users.value(number(value));
                const QString name = userName(number(value));
                if (name.isEmpty() || type(user.value("type"_L1).toObject()) == "userTypeDeleted"_L1) {
                    continue;
                }
                const QString phone = user.value("phone_number"_L1).toString();
                people.append(QJsonObject{{"id"_L1, QString::number(number(value))}, {"name"_L1, name}, {"number"_L1, phone.isEmpty() ? QString() : u'+' + phone},
                                          {"photo"_L1, fileId(user.value("profile_photo"_L1).toObject().value("small"_L1).toObject())}});
            }
            reply(request, {{"people"_L1, people}});
        });
    } else if (op == "write-to"_L1) {
        m_td.send({{"@type"_L1, u"createPrivateChat"_s}, {"user_id"_L1, number(request.value("person"_L1))}, {"force"_L1, false}},
                  [this, request](const QJsonObject &answer) {
                      const qint64 id = idOf(answer);
                      reply(request, {{"chat"_L1, id ? describe(id) : QJsonObject()}});
                  });
    }
}

// Signing in

void Engine::start(const QJsonObject &request)
{
    m_data = request.value("data"_L1).toString();
    m_key = request.value("key"_L1).toString().toLatin1();
    if (WILDOS_TELEGRAM_API_ID <= 0) {
        say(u"unavailable"_s);
        return;
    }
    say(u"starting"_s);
    m_td.start();
    // The first request wakes TDLib, which then asks for its parameters.
    m_td.send({{"@type"_L1, u"getOption"_s}, {"name"_L1, u"version"_s}});
}

void Engine::ask(const QJsonObject &request)
{
    m_said.remove("error"_L1);
    m_said.insert("busy"_L1, true);
    sayAgain();
    m_td.send(request, [this](const QJsonObject &answer) {
        m_said.remove("busy"_L1);
        if (type(answer) == "error"_L1) {
            m_said.insert("error"_L1, nameOfError(answer));
        }
        sayAgain();
    });
}

void Engine::sendNumber()
{
    ask({{"@type"_L1, u"setAuthenticationPhoneNumber"_s},
         {"phone_number"_L1, std::exchange(m_number, {})},
         {"settings"_L1, QJsonObject{{"@type"_L1, u"phoneNumberAuthenticationSettings"_s}}}});
}

void Engine::say(const QString &state, QJsonObject more)
{
    m_state = state;
    more.insert("state"_L1, state);
    m_said = more;
    sayAgain();
}

void Engine::sayAgain()
{
    QJsonObject event = m_said;
    event.insert("type"_L1, u"state"_s);
    event.insert("online"_L1, m_connection == "connectionStateReady"_L1 || m_connection == "connectionStateUpdating"_L1);
    if (m_state == "ready"_L1) {
        const QString phone = m_users.value(m_me).value("phone_number"_L1).toString();
        event.insert("name"_L1, userName(m_me));
        event.insert("number"_L1, phone.isEmpty() ? QString() : u'+' + phone);
    }
    m_out(event);
}

void Engine::authorization(const QJsonObject &state)
{
    const QString now = type(state);
    if (now == "authorizationStateWaitTdlibParameters"_L1) {
        QDir().mkpath(m_data);
        QFile::setPermissions(m_data, QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner);
        m_td.send({{"@type"_L1, u"setTdlibParameters"_s},
                   {"use_test_dc"_L1, qEnvironmentVariableIntValue("WILDOS_TELEGRAM_TEST") == 1},
                   {"database_directory"_L1, m_data},
                   {"files_directory"_L1, m_data},
                   {"database_encryption_key"_L1, QString::fromLatin1(m_key.toBase64())},
                   {"use_file_database"_L1, true},
                   {"use_chat_info_database"_L1, true},
                   {"use_message_database"_L1, true},
                   {"use_secret_chats"_L1, false},
                   {"api_id"_L1, WILDOS_TELEGRAM_API_ID},
                   {"api_hash"_L1, QStringLiteral(WILDOS_TELEGRAM_API_HASH)},
                   {"system_language_code"_L1, QLocale().name().left(2)},
                   {"device_model"_L1, u"Wild OS PC"_s},
                   {"system_version"_L1, u"Wild OS"_s},
                   {"application_version"_L1, QCoreApplication::applicationVersion()}},
                  [this](const QJsonObject &answer) {
                      if (type(answer) == "error"_L1) {
                          // The key does not open what is there, most likely.
                          say(u"broken"_s);
                      }
                  });
    } else if (now == "authorizationStateWaitPhoneNumber"_L1) {
        if (m_leaving) {
            return;
        }
        if (m_byPhone) {
            m_again = false;
            say(u"phone"_s);
            if (!m_number.isEmpty()) {
                sendNumber();
            }
        } else {
            ask({{"@type"_L1, u"requestQrCodeAuthentication"_s}, {"other_user_ids"_L1, QJsonArray()}});
        }
    } else if (now == "authorizationStateWaitOtherDeviceConfirmation"_L1) {
        // Comes again with a new link whenever the last one runs out.
        if (m_again) {
            return;
        }
        say(u"scan"_s, {{"link"_L1, state.value("link"_L1)}});
    } else if (now == "authorizationStateWaitCode"_L1) {
        const QJsonObject info = state.value("code_info"_L1).toObject();
        const QJsonObject how = info.value("type"_L1).toObject();
        const QString kind = type(how);
        say(u"code"_s, {{"number"_L1, info.value("phone_number"_L1)},
                        {"length"_L1, how.value("length"_L1).toInt()},
                        {"by"_L1, kind == "authenticationCodeTypeTelegramMessage"_L1 ? u"telegram"_s
                                 : kind.startsWith("authenticationCodeTypeSms"_L1)   ? u"text"_s
                                 : kind == "authenticationCodeTypeCall"_L1           ? u"call"_s
                                                                                    : u"other"_s},
                        {"again"_L1, !info.value("next_type"_L1).toObject().isEmpty()}});
    } else if (now == "authorizationStateWaitPassword"_L1) {
        say(u"password"_s, {{"hint"_L1, state.value("password_hint"_L1)}});
    } else if (now == "authorizationStateWaitRegistration"_L1) {
        // Accounts are made in Telegram's own app. Another number can follow.
        say(u"phone"_s, {{"error"_L1, u"no-account"_s}});
    } else if (now == "authorizationStateReady"_L1) {
        m_td.send({{"@type"_L1, u"getMe"_s}}, [this](const QJsonObject &me) {
            m_me = idOf(me);
            m_users.insert(m_me, me);
            say(u"ready"_s);
            for (qint64 id : m_chats.keys()) {
                chatChanged(id);
            }
        });
        loadChats(u"chatListMain"_s);
        loadChats(u"chatListArchive"_s);
    } else if (now == "authorizationStateClosed"_L1) {
        if (m_closed) {
            m_closed();
            return;
        }
        if (m_again) {
            m_td.start();
            m_td.send({{"@type"_L1, u"getOption"_s}, {"name"_L1, u"version"_s}});
            return;
        }
        // Signed out, here or from another device. The files are gone.
        say(u"signed-out"_s);
    } else if (now != "authorizationStateLoggingOut"_L1 && now != "authorizationStateClosing"_L1) {
        // One that wants an email address, say, which is done in Telegram's
        // own app first.
        say(u"elsewhere"_s);
    }
}

// A part at a time, until Telegram answers that there are no more.
void Engine::loadChats(const QString &list)
{
    m_td.send({{"@type"_L1, u"loadChats"_s}, {"chat_list"_L1, QJsonObject{{"@type"_L1, list}}}, {"limit"_L1, 100}}, [this, list](const QJsonObject &answer) {
        if (type(answer) != "error"_L1) {
            loadChats(list);
        }
    });
}

void Engine::close(std::function<void()> done)
{
    if (!m_td.started() || m_state == "signed-out"_L1) {
        done();
        return;
    }
    m_closed = std::move(done);
    m_td.send({{"@type"_L1, u"close"_s}});
    QTimer::singleShot(4000, this, [this] { m_closed(); });
}

// What Telegram says

void Engine::update(const QJsonObject &u)
{
    const QString what = type(u);
    const qint64 chat = number(u.value("chat_id"_L1));
    if (what == "updateAuthorizationState"_L1) {
        authorization(u.value("authorization_state"_L1).toObject());
    } else if (what == "updateConnectionState"_L1) {
        const bool before = m_connection == "connectionStateReady"_L1 || m_connection == "connectionStateUpdating"_L1;
        m_connection = type(u.value("state"_L1).toObject());
        if (before != (m_connection == "connectionStateReady"_L1 || m_connection == "connectionStateUpdating"_L1) && !m_state.isEmpty()) {
            sayAgain();
        }
    } else if (what == "updateNewChat"_L1) {
        const QJsonObject added = u.value("chat"_L1).toObject();
        m_chats.insert(idOf(added), added);
        chatChanged(idOf(added));
    } else if (what == "updateChatPosition"_L1 || what == "updateChatLastMessage"_L1) {
        QJsonObject c = m_chats.value(chat);
        QJsonArray positions = c.value("positions"_L1).toArray();
        QJsonArray coming{u.value("position"_L1)};
        if (what == "updateChatLastMessage"_L1) {
            const QJsonObject last = u.value("last_message"_L1).toObject();
            c.insert("last_message"_L1, last);
            coming = u.value("positions"_L1).toArray();
            // Something came while this was not listening, and between it
            // and what is known here there may be more.
            History &history = m_history[chat];
            const bool known = last.isEmpty() || history.messages.isEmpty()
                || std::any_of(history.messages.cbegin(), history.messages.cend(), [&last](const QJsonObject &m) { return idOf(m) == idOf(last); });
            if (!known && !history.loading) {
                history = {};
                m_out({{"type"_L1, u"changed"_s}, {"chat"_L1, QString::number(chat)}});
            }
        }
        for (const QJsonValue &value : std::as_const(coming)) {
            const QJsonObject position = value.toObject();
            for (qsizetype i = 0; i < positions.size(); ++i) {
                if (positions.at(i).toObject().value("list"_L1) == position.value("list"_L1)) {
                    positions.removeAt(i);
                    break;
                }
            }
            if (number(position.value("order"_L1)) != 0) {
                positions.append(position);
            }
        }
        c.insert("positions"_L1, positions);
        m_chats.insert(chat, c);
        chatChanged(chat);
        if (m_early.contains(chat) && listed(chat)) {
            tellReceived(m_early.take(chat));
        }
    } else if (what == "updateChatTitle"_L1 || what == "updateChatReadInbox"_L1 || what == "updateChatNotificationSettings"_L1
               || what == "updateChatPermissions"_L1 || what == "updateChatIsMarkedAsUnread"_L1 || what == "updateChatPhoto"_L1) {
        QJsonObject c = m_chats.value(chat);
        for (auto it = u.begin(); it != u.end(); ++it) {
            if (it.key() != "@type"_L1 && it.key() != "chat_id"_L1) {
                c.insert(it.key(), it.value());
            }
        }
        m_chats.insert(chat, c);
        chatChanged(chat);
    } else if (what == "updateChatReadOutbox"_L1) {
        QJsonObject c = m_chats.value(chat);
        c.insert("last_read_outbox_message_id"_L1, u.value("last_read_outbox_message_id"_L1));
        m_chats.insert(chat, c);
        m_out({{"type"_L1, u"changed"_s}, {"chat"_L1, QString::number(chat)}});
    } else if (what == "updateScopeNotificationSettings"_L1) {
        const QJsonObject settings = u.value("notification_settings"_L1).toObject();
        m_scopeMute.insert(type(u.value("scope"_L1).toObject()), settings.value("mute_for"_L1).toInt());
        m_scopeMentionsOff.insert(type(u.value("scope"_L1).toObject()), settings.value("disable_mention_notifications"_L1).toBool());
        for (qint64 id : m_chats.keys()) {
            chatChanged(id);
        }
    } else if (what == "updateUser"_L1) {
        const QJsonObject user = u.value("user"_L1).toObject();
        m_users.insert(idOf(user), user);
        if (idOf(user) == m_me && m_state == "ready"_L1) {
            sayAgain();
        }
    } else if (what == "updateUserStatus"_L1) {
        const qint64 id = number(u.value("user_id"_L1));
        if (m_users.contains(id)) {
            m_users[id].insert("status"_L1, u.value("status"_L1));
            // Everyone's comes; only the open chat says it.
            if (m_open && number(m_chats.value(m_open).value("type"_L1).toObject().value("user_id"_L1)) == id) {
                chatChanged(m_open);
            }
        }
    } else if (what == "updateChatAction"_L1) {
        acting(chat, u);
    } else if (what == "updateSupergroup"_L1) {
        const QJsonObject group = u.value("supergroup"_L1).toObject();
        m_supergroups.insert(idOf(group), group);
    } else if (what == "updateBasicGroup"_L1) {
        const QJsonObject group = u.value("basic_group"_L1).toObject();
        m_basicGroups.insert(idOf(group), group);
    } else if (what == "updateNewMessage"_L1) {
        newMessage(u.value("message"_L1).toObject());
    } else if (what == "updateMessageSendSucceeded"_L1 || what == "updateMessageSendFailed"_L1) {
        const QJsonObject message = u.value("message"_L1).toObject();
        const qint64 in = number(message.value("chat_id"_L1));
        const qint64 old = number(u.value("old_message_id"_L1));
        QList<QJsonObject> &list = m_history[in].messages;
        for (QJsonObject &m : list) {
            if (idOf(m) == old) {
                m = message;
            }
        }
        std::sort(list.begin(), list.end(), [](const QJsonObject &a, const QJsonObject &b) { return idOf(a) > idOf(b); });
        m_out({{"type"_L1, u"changed"_s}, {"chat"_L1, QString::number(in)}});
        if (what == "updateMessageSendFailed"_L1) {
            m_out({{"type"_L1, u"failed"_s}, {"chat"_L1, QString::number(in)}, {"message"_L1, shown(message)}});
        }
        chatChanged(in);
    } else if (what == "updateMessageContent"_L1 || what == "updateMessageEdited"_L1) {
        const qint64 id = number(u.value("message_id"_L1));
        for (QJsonObject &m : m_history[chat].messages) {
            if (idOf(m) == id) {
                what == "updateMessageContent"_L1 ? m.insert("content"_L1, u.value("new_content"_L1)) : m.insert("edit_date"_L1, u.value("edit_date"_L1));
                m_out({{"type"_L1, u"changed"_s}, {"chat"_L1, QString::number(chat)}});
            }
        }
    } else if (what == "updateMessageInteractionInfo"_L1) {
        const qint64 id = number(u.value("message_id"_L1));
        for (QJsonObject &m : m_history[chat].messages) {
            if (idOf(m) != id) {
                continue;
            }
            // A channel's count of views moves all the time, and is not shown.
            const QJsonArray before = reactions(m);
            m.insert("interaction_info"_L1, u.value("interaction_info"_L1));
            if (reactions(m) != before) {
                m_out({{"type"_L1, u"changed"_s}, {"chat"_L1, QString::number(chat)}});
            }
        }
    } else if (what == "updateDeleteMessages"_L1 && !u.value("from_cache"_L1).toBool()) {
        const QJsonArray gone = u.value("message_ids"_L1).toArray();
        const qsizetype removed = m_history[chat].messages.removeIf([&gone](const QJsonObject &m) {
            return std::any_of(gone.begin(), gone.end(), [&m](const QJsonValue &id) { return number(id) == idOf(m); });
        });
        if (removed > 0) {
            m_out({{"type"_L1, u"changed"_s}, {"chat"_L1, QString::number(chat)}});
        }
    }
}

void Engine::acting(qint64 chat, const QJsonObject &update)
{
    const QJsonObject sender = update.value("sender_id"_L1).toObject();
    const qint64 who = number(sender.value(type(sender) == "messageSenderUser"_L1 ? "user_id"_L1 : "chat_id"_L1));
    const bool over = type(update.value("action"_L1).toObject()) == "chatActionCancel"_L1;
    QMap<qint64, QString> &all = m_acting[chat];
    if (over ? all.remove(who) > 0 : !all.contains(who)) {
        if (!over) {
            all.insert(who, senderName(sender));
        }
        chatChanged(chat);
    }
}

void Engine::newMessage(const QJsonObject &message)
{
    if (QMap<qint64, QString> &all = m_acting[number(message.value("chat_id"_L1))]; !all.isEmpty()) {
        all.remove(number(message.value("sender_id"_L1).toObject().value("user_id"_L1)));
    }
    const qint64 chat = number(message.value("chat_id"_L1));
    // Kept only where the rest is, or it would look like all there is.
    if (History &history = m_history[chat]; !history.messages.isEmpty() || history.complete) {
        const bool known = std::any_of(history.messages.cbegin(), history.messages.cend(), [&message](const QJsonObject &m) { return idOf(m) == idOf(message); });
        if (!known) {
            history.messages.prepend(message);
            std::sort(history.messages.begin(), history.messages.end(), [](const QJsonObject &a, const QJsonObject &b) { return idOf(a) > idOf(b); });
        }
    }
    const QString id = QString::number(chat);
    m_out({{"type"_L1, u"changed"_s}, {"chat"_L1, id}});
    if (message.value("is_outgoing"_L1).toBool()) {
        return;
    }
    if (listed(chat)) {
        tellReceived(message);
    } else {
        // The first from someone new: TDLib puts the chat in the list after
        // the message, never before.
        m_early.insert(chat, message);
    }
}

void Engine::tellReceived(const QJsonObject &message)
{
    const qint64 chat = number(message.value("chat_id"_L1));
    const QString id = QString::number(chat);
    const QJsonObject c = m_chats.value(chat);
    const bool read = idOf(message) <= number(c.value("last_read_inbox_message_id"_L1));
    if (!read) {
        // Someone answering you, or naming you, comes through a muted group,
        // as in Telegram's own apps.
        const bool toYou = message.value("contains_unread_mention"_L1).toBool() && !mentionsOff(chat);
        // The list first, so whoever hears of it knows the conversation.
        m_changedChats.insert(chat);
        sendChats();
        m_out({{"type"_L1, u"received"_s}, {"chat"_L1, id}, {"message"_L1, shown(message)}, {"quiet"_L1, muted(chat) && !toYou}});
    }
}

// Conversations

void Engine::chatChanged(qint64 id)
{
    if (m_state != "ready"_L1) {
        return;
    }
    m_changedChats.insert(id);
    if (!m_chatsSoon) {
        // Signing in brings hundreds at once.
        m_chatsSoon = true;
        QTimer::singleShot(40, this, &Engine::sendChats);
    }
}

void Engine::sendChats()
{
    m_chatsSoon = false;
    QJsonArray chats;
    QJsonArray gone;
    for (qint64 id : std::as_const(m_changedChats)) {
        if (listed(id)) {
            chats.append(describe(id));
        } else {
            gone.append(QString::number(id));
        }
    }
    m_changedChats.clear();
    if (!chats.isEmpty() || !gone.isEmpty()) {
        m_out({{"type"_L1, u"chats"_s}, {"chats"_L1, chats}, {"gone"_L1, gone}});
    }
}

QJsonObject Engine::position(qint64 id, QLatin1StringView list) const
{
    for (const QJsonValue &value : m_chats.value(id).value("positions"_L1).toArray()) {
        if (type(value.toObject().value("list"_L1).toObject()) == list) {
            return value.toObject();
        }
    }
    return {};
}

bool Engine::listed(qint64 id) const
{
    return archived(id) || !position(id, "chatListMain"_L1).isEmpty();
}

bool Engine::archived(qint64 id) const
{
    return !position(id, "chatListArchive"_L1).isEmpty();
}

QJsonObject Engine::describe(qint64 id) const
{
    const QJsonObject c = m_chats.value(id);
    const QString kind = kindOf(id);
    const bool pinned = position(id, archived(id) ? "chatListArchive"_L1 : "chatListMain"_L1).value("is_pinned"_L1).toBool();
    const QJsonObject user = m_users.value(number(c.value("type"_L1).toObject().value("user_id"_L1)));
    const QString phone = user.value("phone_number"_L1).toString();
    const QString handle = user.value("usernames"_L1).toObject().value("active_usernames"_L1).toArray().first().toString();
    const QJsonObject last = c.value("last_message"_L1).toObject();
    QJsonObject out{
        {"id"_L1, QString::number(id)},
        {"name"_L1, titleOf(id)},
        {"numbers"_L1, phone.isEmpty() ? handle.isEmpty() ? QJsonArray() : QJsonArray{u'@' + handle} : QJsonArray{u'+' + phone}},
        {"group"_L1, kind == "group"_L1},
        {"kind"_L1, kind},
        {"people"_L1, membership(id).value("member_count"_L1).toInt()},
        {"unread"_L1, std::max(c.value("unread_count"_L1).toInt(), c.value("is_marked_as_unread"_L1).toBool() ? 1 : 0)},
        {"pinned"_L1, pinned},
        {"muted"_L1, muted(id)},
        {"archived"_L1, archived(id)},
        {"locked"_L1, !canWrite(id)},
        {"photo"_L1, fileId(c.value("photo"_L1).toObject().value("small"_L1).toObject())},
        {"typing"_L1, QJsonArray::fromStringList(m_acting.value(id).values())},
        {"time"_L1, double(number(last.value("date"_L1)) * 1000)},
    };
    if (const QJsonObject status = user.value("status"_L1).toObject(); kind == "person"_L1 && id != TelegramItself && type(user.value("type"_L1).toObject()) != "userTypeBot"_L1) {
        out.insert("here"_L1, type(status) == "userStatusOnline"_L1);
        out.insert("seen"_L1, double(number(status.value("was_online"_L1)) * 1000));
    }
    if (!last.isEmpty()) {
        QJsonObject brief = shown(last);
        for (const QLatin1StringView big : {"parts"_L1, "marks"_L1, "preview"_L1, "reply"_L1, "reactions"_L1}) {
            brief.remove(big);
        }
        out.insert("last"_L1, brief);
    }
    return out;
}

QJsonObject Engine::shown(const QJsonObject &message) const
{
    const QJsonObject content = message.value("content"_L1).toObject();
    const QString kind = type(content);
    const qint64 chat = number(message.value("chat_id"_L1));
    const bool out = message.value("is_outgoing"_L1).toBool();
    const QString sending = type(message.value("sending_state"_L1).toObject());
    QString words = content.value("caption"_L1).toObject().value("text"_L1).toString();
    QJsonArray marked = marks(content.value(kind == "messageText"_L1 ? "text"_L1 : "caption"_L1).toObject());
    QString named;
    if (kind == "messageText"_L1) {
        words = content.value("text"_L1).toObject().value("text"_L1).toString();
    } else if (kind == "messagePhoto"_L1) {
        named = u"picture"_s;
    } else if (kind == "messageVideo"_L1 || kind == "messageVideoNote"_L1) {
        named = u"video"_s;
    } else if (kind == "messageAnimation"_L1) {
        named = u"gif"_s;
    } else if (kind == "messageVoiceNote"_L1) {
        named = u"voice"_s;
    } else if (kind == "messageAudio"_L1 || kind == "messageDocument"_L1) {
        named = u"file"_s;
    } else if (kind == "messageSticker"_L1) {
        named = u"sticker"_s;
        words = content.value("sticker"_L1).toObject().value("emoji"_L1).toString();
    } else if (kind == "messageAnimatedEmoji"_L1) {
        words = content.value("emoji"_L1).toString();
    } else if (kind == "messageLocation"_L1 || kind == "messageVenue"_L1) {
        named = u"place"_s;
    } else if (kind == "messageContact"_L1) {
        named = u"contact"_s;
        const QJsonObject person = content.value("contact"_L1).toObject();
        words = (person.value("first_name"_L1).toString() + u' ' + person.value("last_name"_L1).toString()).trimmed();
    } else if (kind == "messagePoll"_L1) {
        named = u"poll"_s;
        words = content.value("poll"_L1).toObject().value("question"_L1).toObject().value("text"_L1).toString();
    } else if (kind == "messageCall"_L1) {
        named = u"call"_s;
    } else if (kind == "messageChatAddMembers"_L1 || kind == "messageChatJoinByLink"_L1 || kind == "messageChatJoinByRequest"_L1) {
        named = u"note-joined"_s;
    } else if (kind == "messageChatDeleteMember"_L1) {
        named = u"note-left"_s;
    } else if (kind == "messageContactRegistered"_L1) {
        named = u"note-registered"_s;
    } else if (kind == "messagePinMessage"_L1) {
        named = u"note-pinned"_s;
    } else if (kind == "messageChatChangeTitle"_L1 || kind == "messageChatChangePhoto"_L1 || kind == "messageBasicGroupChatCreate"_L1
               || kind == "messageSupergroupChatCreate"_L1) {
        named = u"note-changed"_s;
    } else {
        named = u"unknown"_s;
    }

    QJsonArray parts;
    if (const QJsonObject file = fileOf(content); !file.isEmpty()) {
        parts.append(file);
    }
    QString code;
    if (chat == TelegramItself) {
        static const QRegularExpression digits(u"(?<![\\d-])\\d{5,6}(?![\\d-])"_s);
        code = digits.match(words).captured();
    }
    const QJsonObject sender = message.value("sender_id"_L1).toObject();
    const bool byName = kindOf(chat) == "group"_L1 && !out;
    return {
        {"id"_L1, QString::number(idOf(message))},
        {"out"_L1, out},
        {"by"_L1, byName ? senderName(sender) : QString()},
        {"text"_L1, words},
        {"kind"_L1, named},
        {"time"_L1, double(number(message.value("date"_L1)) * 1000)},
        {"state"_L1, !out                                          ? QString()
                     : sending == "messageSendingStatePending"_L1 ? u"sending"_s
                     : sending == "messageSendingStateFailed"_L1  ? u"failed"_s
                     : idOf(message) <= number(m_chats.value(chat).value("last_read_outbox_message_id"_L1)) && kindOf(chat) != "self"_L1
                         ? u"read"_s
                         : u"sent"_s},
        {"parts"_L1, parts},
        {"sensitive"_L1, !code.isEmpty()},
        {"code"_L1, code},
        {"photo"_L1, byName ? pictureOf(sender) : QString()},
        {"marks"_L1, marked},
        {"edited"_L1, message.value("edit_date"_L1).toInt() > 0 && kindOf(chat) != "channel"_L1},
        {"from"_L1, nameOfOrigin(message.value("forward_info"_L1).toObject().value("origin"_L1).toObject())},
        {"reactions"_L1, reactions(message)},
        {"reply"_L1, answered(message)},
        {"preview"_L1, preview(content)},
    };
}

QJsonArray Engine::reactions(const QJsonObject &message) const
{
    QJsonArray list;
    for (const QJsonValue &value : message.value("interaction_info"_L1).toObject().value("reactions"_L1).toObject().value("reactions"_L1).toArray()) {
        const QJsonObject one = value.toObject();
        const QJsonObject how = one.value("type"_L1).toObject();
        // Somebody's own picture for one has nothing to show in its place.
        list.append(QJsonObject{{"emoji"_L1, type(how) == "reactionTypeEmoji"_L1 ? how.value("emoji"_L1).toString() : u"⭐"_s},
                                {"count"_L1, one.value("total_count"_L1)},
                                {"mine"_L1, one.value("is_chosen"_L1).toBool()},
                                {"own"_L1, type(how) == "reactionTypeEmoji"_L1}});
    }
    return list;
}

// Who wrote a message and how it begins, for above the one that answers it.
QJsonObject Engine::brief(const QJsonObject &message) const
{
    const QJsonObject all = shown(message);
    const bool out = message.value("is_outgoing"_L1).toBool();
    return {{"id"_L1, all.value("id"_L1)},
            {"out"_L1, out},
            {"by"_L1, out ? QString() : senderName(message.value("sender_id"_L1).toObject())},
            {"text"_L1, all.value("text"_L1).toString().left(200)},
            {"kind"_L1, all.value("kind"_L1)}};
}

QJsonObject Engine::answered(const QJsonObject &message) const
{
    const QJsonObject to = message.value("reply_to"_L1).toObject();
    const qint64 id = number(to.value("message_id"_L1));
    const qint64 chat = number(message.value("chat_id"_L1));
    if (type(to) != "messageReplyToMessage"_L1) {
        return {};
    }
    QJsonObject out = m_answered.value(QString::number(chat) + u'/' + QString::number(id));
    if (number(to.value("chat_id"_L1)) == chat) {
        for (const QJsonObject &m : m_history.value(chat).messages) {
            // Not a reply's own reply, or two that answer each other never end.
            if (idOf(m) == id) {
                QJsonObject bare = m;
                bare.remove("reply_to"_L1);
                out = brief(bare);
                break;
            }
        }
    } else if (out.isEmpty()) {
        out = {{"id"_L1, QString()}, {"out"_L1, false}, {"by"_L1, nameOfOrigin(to.value("origin"_L1).toObject())}, {"text"_L1, QString()}, {"kind"_L1, QString()}};
    }
    if (out.isEmpty()) {
        out = {{"id"_L1, QString::number(id)}, {"out"_L1, false}, {"by"_L1, QString()}, {"text"_L1, QString()}, {"kind"_L1, QString()}};
    }
    if (const QString quote = to.value("quote"_L1).toObject().value("text"_L1).toObject().value("text"_L1).toString(); !quote.isEmpty()) {
        out.insert("text"_L1, quote.left(200));
    }
    return out;
}

void Engine::fetchReplies(qint64 chat, const QList<QJsonObject> &messages)
{
    QSet<qint64> here;
    for (const QJsonObject &m : m_history.value(chat).messages) {
        here.insert(idOf(m));
    }
    for (const QJsonObject &message : messages) {
        const QJsonObject to = message.value("reply_to"_L1).toObject();
        const qint64 id = number(to.value("message_id"_L1));
        const QString key = QString::number(chat) + u'/' + QString::number(id);
        if (type(to) != "messageReplyToMessage"_L1 || number(to.value("chat_id"_L1)) != chat || here.contains(id) || m_answered.contains(key)) {
            continue;
        }
        // Asked for once, whether or not it is still there.
        m_answered.insert(key, {});
        m_td.send({{"@type"_L1, u"getRepliedMessage"_s}, {"chat_id"_L1, chat}, {"message_id"_L1, idOf(message)}}, [this, chat, key](const QJsonObject &answer) {
            if (type(answer) == "message"_L1) {
                QJsonObject bare = answer;
                bare.remove("reply_to"_L1);
                m_answered.insert(key, brief(bare));
                m_out({{"type"_L1, u"changed"_s}, {"chat"_L1, QString::number(chat)}});
            }
        });
    }
}

// The page a link in the message goes to, with its picture.
QJsonObject Engine::preview(const QJsonObject &content) const
{
    const QJsonObject page = content.value("link_preview"_L1).toObject();
    if (page.isEmpty()) {
        return {};
    }
    const QJsonObject about = page.value("type"_L1).toObject();
    QJsonObject still;
    for (const QLatin1StringView name : {"photo"_L1, "cover"_L1, "thumbnail"_L1}) {
        if (still.isEmpty() && !about.value(name).toObject().value("sizes"_L1).toArray().isEmpty()) {
            still = fileOf({{"@type"_L1, u"messagePhoto"_s}, {"photo"_L1, about.value(name)}});
        }
    }
    if (still.isEmpty() && about.contains("video"_L1)) {
        still = fileOf({{"@type"_L1, u"messageVideo"_s}, {"video"_L1, about.value("video"_L1)}});
        still.insert("id"_L1, still.value("still"_L1));
    }
    return {{"url"_L1, page.value("url"_L1)},
            {"site"_L1, page.value("site_name"_L1)},
            {"title"_L1, page.value("title"_L1)},
            {"text"_L1, page.value("description"_L1).toObject().value("text"_L1).toString().left(300)},
            {"part"_L1, still.value("id"_L1).toString()},
            {"width"_L1, still.value("width"_L1).toInt()},
            {"height"_L1, still.value("height"_L1).toInt()},
            {"thumbnail"_L1, still.value("thumbnail"_L1).toString()}};
}

QString Engine::pictureOf(const QJsonObject &sender) const
{
    return type(sender) == "messageSenderUser"_L1
        ? fileId(m_users.value(number(sender.value("user_id"_L1))).value("profile_photo"_L1).toObject().value("small"_L1).toObject())
        : fileId(m_chats.value(number(sender.value("chat_id"_L1))).value("photo"_L1).toObject().value("small"_L1).toObject());
}

QString Engine::nameOfOrigin(const QJsonObject &origin) const
{
    const QString kind = type(origin);
    return kind == "messageOriginUser"_L1       ? userName(number(origin.value("sender_user_id"_L1)))
        : kind == "messageOriginHiddenUser"_L1 ? origin.value("sender_name"_L1).toString()
        : kind == "messageOriginChat"_L1       ? titleOf(number(origin.value("sender_chat_id"_L1)))
        : kind == "messageOriginChannel"_L1    ? titleOf(number(origin.value("chat_id"_L1)))
                                               : QString();
}

QJsonObject Engine::fileOf(const QJsonObject &content) const
{
    const QString kind = type(content);
    QJsonObject file;
    QJsonObject about;
    QString mime;
    QString name;
    if (kind == "messagePhoto"_L1) {
        about = content.value("photo"_L1).toObject();
        int widest = 0;
        for (const QJsonValue &value : about.value("sizes"_L1).toArray()) {
            const QJsonObject size = value.toObject();
            if (size.value("width"_L1).toInt() >= widest) {
                widest = size.value("width"_L1).toInt();
                file = size.value("photo"_L1).toObject();
                about.insert("width"_L1, size.value("width"_L1));
                about.insert("height"_L1, size.value("height"_L1));
            }
        }
        mime = u"image/jpeg"_s;
    } else if (kind == "messageVideo"_L1) {
        about = content.value("video"_L1).toObject();
        file = about.value("video"_L1).toObject();
    } else if (kind == "messageVideoNote"_L1) {
        about = content.value("video_note"_L1).toObject();
        about.insert("width"_L1, about.value("length"_L1));
        about.insert("height"_L1, about.value("length"_L1));
        file = about.value("video"_L1).toObject();
        mime = u"video/mp4"_s;
    } else if (kind == "messageAnimation"_L1) {
        about = content.value("animation"_L1).toObject();
        file = about.value("animation"_L1).toObject();
    } else if (kind == "messageVoiceNote"_L1) {
        about = content.value("voice_note"_L1).toObject();
        file = about.value("voice"_L1).toObject();
        mime = u"audio/ogg"_s;
    } else if (kind == "messageAudio"_L1) {
        about = content.value("audio"_L1).toObject();
        file = about.value("audio"_L1).toObject();
    } else if (kind == "messageDocument"_L1) {
        about = content.value("document"_L1).toObject();
        file = about.value("document"_L1).toObject();
    } else if (kind == "messageSticker"_L1) {
        about = content.value("sticker"_L1).toObject();
        const QString format = type(about.value("format"_L1).toObject());
        // The moving ones are shown by their still picture. Nothing here
        // draws Telegram's own kind, or a film one can see through.
        file = about.value("sticker"_L1).toObject();
        mime = u"image/webp"_s;
        if (format != "stickerFormatWebp"_L1) {
            file = about.value("thumbnail"_L1).toObject().value("file"_L1).toObject();
        }
    }
    if (file.isEmpty()) {
        return {};
    }
    if (mime.isEmpty()) {
        mime = about.value("mime_type"_L1).toString();
    }
    name = about.value("file_name"_L1).toString();
    return {{"id"_L1, QString::number(file.value("id"_L1).toInt())},
            {"mime"_L1, mime},
            {"name"_L1, name},
            {"size"_L1, double(std::max(number(file.value("size"_L1)), number(file.value("expected_size"_L1))))},
            {"seconds"_L1, about.value("duration"_L1).toInt()},
            {"still"_L1, fileId(about.value("thumbnail"_L1).toObject().value("file"_L1).toObject())},
            {"round"_L1, kind == "messageVideoNote"_L1},
            {"width"_L1, about.value("width"_L1).toInt()},
            {"height"_L1, about.value("height"_L1).toInt()},
            {"thumbnail"_L1, about.value("minithumbnail"_L1).toObject().value("data"_L1).toString()}};
}

QString Engine::userName(qint64 id) const
{
    const QJsonObject user = m_users.value(id);
    return (user.value("first_name"_L1).toString() + u' ' + user.value("last_name"_L1).toString()).trimmed();
}

QString Engine::senderName(const QJsonObject &sender) const
{
    return type(sender) == "messageSenderUser"_L1 ? userName(number(sender.value("user_id"_L1))) : titleOf(number(sender.value("chat_id"_L1)));
}

QString Engine::titleOf(qint64 id) const
{
    return m_chats.value(id).value("title"_L1).toString();
}

QString Engine::kindOf(qint64 id) const
{
    const QJsonObject about = m_chats.value(id).value("type"_L1).toObject();
    const QString kind = type(about);
    if (kind == "chatTypePrivate"_L1 || kind == "chatTypeSecret"_L1) {
        // The conversation with yourself, called Saved Messages there.
        return m_me && number(about.value("user_id"_L1)) == m_me ? u"self"_s : u"person"_s;
    }
    return about.value("is_channel"_L1).toBool() ? u"channel"_s : u"group"_s;
}

QJsonObject Engine::membership(qint64 id) const
{
    const QJsonObject about = m_chats.value(id).value("type"_L1).toObject();
    return type(about) == "chatTypeSupergroup"_L1 ? m_supergroups.value(number(about.value("supergroup_id"_L1)))
                                                  : m_basicGroups.value(number(about.value("basic_group_id"_L1)));
}

bool Engine::muted(qint64 id) const
{
    const QJsonObject settings = m_chats.value(id).value("notification_settings"_L1).toObject();
    if (!settings.value("use_default_mute_for"_L1).toBool()) {
        return settings.value("mute_for"_L1).toInt() > 0;
    }
    return m_scopeMute.value(scopeOf(id)) > 0;
}

QString Engine::scopeOf(qint64 id) const
{
    const QString kind = kindOf(id);
    return kind == "channel"_L1 ? u"notificationSettingsScopeChannelChats"_s
        : kind == "group"_L1    ? u"notificationSettingsScopeGroupChats"_s
                                : u"notificationSettingsScopePrivateChats"_s;
}

bool Engine::mentionsOff(qint64 id) const
{
    const QJsonObject settings = m_chats.value(id).value("notification_settings"_L1).toObject();
    return settings.value("use_default_disable_mention_notifications"_L1).toBool(true) ? m_scopeMentionsOff.value(scopeOf(id))
                                                                                        : settings.value("disable_mention_notifications"_L1).toBool();
}

bool Engine::canWrite(qint64 id) const
{
    const QString kind = kindOf(id);
    if (kind == "person"_L1 || kind == "self"_L1) {
        return id != TelegramItself;
    }
    const QJsonObject status = membership(id).value("status"_L1).toObject();
    const QString standing = type(status);
    if (standing == "chatMemberStatusCreator"_L1) {
        return true;
    }
    if (standing == "chatMemberStatusAdministrator"_L1) {
        return kind != "channel"_L1 || status.value("rights"_L1).toObject().value("can_post_messages"_L1).toBool();
    }
    if (kind == "channel"_L1 || standing == "chatMemberStatusLeft"_L1 || standing == "chatMemberStatusBanned"_L1) {
        return false;
    }
    const QJsonObject allowed = (standing == "chatMemberStatusRestricted"_L1 ? status : m_chats.value(id)).value("permissions"_L1).toObject();
    return allowed.value("can_send_basic_messages"_L1).toBool();
}

// Messages

void Engine::withHistory(qint64 chat, int count, std::function<void()> then)
{
    m_recent.removeAll(chat);
    m_recent.append(chat);
    while (m_recent.size() > Remembered) {
        m_history.remove(m_recent.takeFirst());
    }
    History &history = m_history[chat];
    if (history.complete || history.messages.size() >= count) {
        then();
        return;
    }
    if (history.loading) {
        history.waiting.append([this, chat, count, then] { withHistory(chat, count, then); });
        return;
    }
    history.loading = true;
    const qint64 from = history.messages.isEmpty() ? 0 : idOf(history.messages.last());
    m_td.send({{"@type"_L1, u"getChatHistory"_s},
               {"chat_id"_L1, chat},
               {"from_message_id"_L1, from},
               {"offset"_L1, 0},
               {"limit"_L1, 100},
               {"only_local"_L1, false}},
              [this, chat, count, then](const QJsonObject &answer) {
                  if (!m_history.contains(chat)) {
                      then();
                      return;
                  }
                  History &history = m_history[chat];
                  history.loading = false;
                  const bool failed = type(answer) == "error"_L1;
                  qsizetype added = 0;
                  for (const QJsonValue &value : answer.value("messages"_L1).toArray()) {
                      const QJsonObject message = value.toObject();
                      if (std::none_of(history.messages.cbegin(), history.messages.cend(), [&message](const QJsonObject &m) { return idOf(m) == idOf(message); })) {
                          history.messages.append(message);
                          ++added;
                      }
                  }
                  std::sort(history.messages.begin(), history.messages.end(), [](const QJsonObject &a, const QJsonObject &b) { return idOf(a) > idOf(b); });
                  history.complete = !failed && added == 0;
                  const auto waiting = std::exchange(history.waiting, {});
                  if (failed) {
                      then();
                  } else {
                      // The first answer is often only what was on the disk.
                      withHistory(chat, count, then);
                  }
                  for (const auto &next : waiting) {
                      next();
                  }
              });
}

void Engine::answerHistory(const QJsonObject &request)
{
    const qint64 chat = number(request.value("chat"_L1));
    const int count = std::clamp(request.value("count"_L1).toInt(), 1, 1000);
    if (!m_chats.contains(chat)) {
        reply(request);
        return;
    }
    if (kindOf(chat) == "channel"_L1 && !m_sponsored.contains(chat)) {
        sponsored(chat);
    }
    withHistory(chat, count, [this, request, chat, count] {
        const History history = m_history.value(chat);
        QJsonArray messages;
        const qsizetype size = std::min<qsizetype>(count, history.messages.size());
        fetchReplies(chat, history.messages.first(size));
        for (qsizetype i = size - 1; i >= 0; --i) {
            messages.append(shown(history.messages.at(i)));
        }
        QJsonObject answer = describe(chat);
        answer.insert("messages"_L1, messages);
        answer.insert("more"_L1, history.messages.size() > size || !history.complete);
        if (const QJsonObject from = m_sponsored.value(chat); !from.isEmpty()) {
            answer.insert("sponsored"_L1, from);
        }
        reply(request, {{"thread"_L1, answer}});
    });
}

// Telegram asks every app that shows channels to show these in them.
void Engine::sponsored(qint64 chat)
{
    m_sponsored.insert(chat, {});
    m_td.send({{"@type"_L1, u"getChatSponsoredMessages"_s}, {"chat_id"_L1, chat}}, [this, chat](const QJsonObject &answer) {
        const QJsonObject first = answer.value("messages"_L1).toArray().first().toObject();
        if (first.isEmpty()) {
            return;
        }
        const QJsonObject content = first.value("content"_L1).toObject();
        const QJsonObject words = content.value(type(content) == "messageText"_L1 ? "text"_L1 : "caption"_L1).toObject();
        m_sponsored.insert(chat, {{"id"_L1, QString::number(number(first.value("message_id"_L1)))},
                                  {"title"_L1, first.value("title"_L1)},
                                  {"text"_L1, words.value("text"_L1)},
                                  {"button"_L1, first.value("button_text"_L1)},
                                  {"url"_L1, first.value("sponsor"_L1).toObject().value("url"_L1)},
                                  {"about"_L1, first.value("additional_info"_L1)}});
        m_out({{"type"_L1, u"changed"_s}, {"chat"_L1, QString::number(chat)}});
    });
}

void Engine::answerFile(const QJsonObject &request)
{
    m_td.send({{"@type"_L1, u"downloadFile"_s},
               {"file_id"_L1, numberOfFile(request.value("part"_L1).toString())},
               {"priority"_L1, 16},
               {"offset"_L1, 0},
               {"limit"_L1, 0},
               {"synchronous"_L1, true}},
              [this, request](const QJsonObject &answer) {
                  const QJsonObject local = answer.value("local"_L1).toObject();
                  reply(request, {{"path"_L1, local.value("is_downloading_completed"_L1).toBool() ? local.value("path"_L1).toString() : QString()}});
              });
}

void Engine::sendMessage(const QJsonObject &request)
{
    const qint64 chat = number(request.value("chat"_L1));
    const QString words = request.value("text"_L1).toString().trimmed();
    const qint64 answers = number(request.value("reply"_L1));
    if (const QJsonObject gif = request.value("gif"_L1).toObject(); !gif.isEmpty()) {
        QJsonObject send{{"@type"_L1, u"sendInlineQueryResultMessage"_s},
                         {"chat_id"_L1, chat},
                         {"query_id"_L1, gif.value("query"_L1)},
                         {"result_id"_L1, gif.value("id"_L1)},
                         {"hide_via_bot"_L1, true}};
        if (answers) {
            send.insert("reply_to"_L1, QJsonObject{{"@type"_L1, u"inputMessageReplyToMessage"_s}, {"message_id"_L1, answers}});
        }
        // One of the account's own has no search behind it.
        if (gif.value("query"_L1).toString().isEmpty()) {
            sendContent(chat, answers, {{"@type"_L1, u"inputMessageAnimation"_s},
                                        {"animation"_L1, QJsonObject{{"@type"_L1, u"inputAnimation"_s},
                                                                     {"animation"_L1, QJsonObject{{"@type"_L1, u"inputFileId"_s}, {"id"_L1, numberOfFile(gif.value("part"_L1).toString())}}},
                                                                     {"duration"_L1, gif.value("seconds"_L1).toInt()},
                                                                     {"width"_L1, gif.value("width"_L1).toInt()},
                                                                     {"height"_L1, gif.value("height"_L1).toInt()}}}});
        } else {
            m_td.send(send, [this, chat](const QJsonObject &answer) {
                if (type(answer) == "error"_L1) {
                    m_out({{"type"_L1, u"refused"_s}, {"chat"_L1, QString::number(chat)}, {"error"_L1, nameOfError(answer)}});
                }
            });
        }
        reply(request);
        return;
    }
    if (const QJsonObject sticker = request.value("sticker"_L1).toObject(); !sticker.isEmpty()) {
        sendContent(chat, answers, {{"@type"_L1, u"inputMessageSticker"_s},
                                    {"sticker"_L1, QJsonObject{{"@type"_L1, u"inputSticker"_s},
                                                               {"sticker"_L1, QJsonObject{{"@type"_L1, u"inputFileId"_s}, {"id"_L1, numberOfFile(sticker.value("id"_L1).toString())}}},
                                                               {"width"_L1, sticker.value("width"_L1).toInt()},
                                                               {"height"_L1, sticker.value("height"_L1).toInt()}}},
                                    {"emoji"_L1, sticker.value("emoji"_L1)}});
        reply(request);
        return;
    }
    const int voice = request.value("voice"_L1).toInt();
    QList<QJsonObject> contents;
    const QJsonObject text = formatted(words);
    for (const QJsonValue &value : request.value("files"_L1).toArray()) {
        const QString path = value.toString();
        const QString mime = QMimeDatabase().mimeTypeForFile(path).name();
        const QJsonObject file{{"@type"_L1, u"inputFileLocal"_s}, {"path"_L1, path}};
        const QSize size = QImageReader(path).size();
        QJsonObject content;
        if (voice > 0) {
            contents.append(QJsonObject{{"@type"_L1, u"inputMessageVoiceNote"_s},
                                        {"voice_note"_L1, QJsonObject{{"@type"_L1, u"inputVoiceNote"_s}, {"voice_note"_L1, file}, {"duration"_L1, voice}}}});
            continue;
        }
        // Telegram takes these as pictures; anything else goes as a file, and
        // it finds the videos among those itself.
        if (size.isValid() && size.width() + size.height() <= 10000 && QFileInfo(path).size() < 10 * 1024 * 1024
            && (mime == "image/jpeg"_L1 || mime == "image/png"_L1 || mime == "image/webp"_L1)) {
            content = {{"@type"_L1, u"inputMessagePhoto"_s},
                       {"photo"_L1, QJsonObject{{"@type"_L1, u"inputPhoto"_s}, {"photo"_L1, file}, {"width"_L1, size.width()}, {"height"_L1, size.height()}}}};
        } else {
            content = {{"@type"_L1, u"inputMessageDocument"_s}, {"document"_L1, QJsonObject{{"@type"_L1, u"inputDocument"_s}, {"document"_L1, file}}}};
        }
        contents.append(content);
    }
    if (!contents.isEmpty()) {
        contents.last().insert("caption"_L1, text);
    } else if (!words.isEmpty()) {
        contents.append(QJsonObject{{"@type"_L1, u"inputMessageText"_s}, {"text"_L1, text}, {"clear_draft"_L1, true}});
    }
    for (const QJsonObject &content : std::as_const(contents)) {
        sendContent(chat, answers, content);
    }
    reply(request);
}

void Engine::sendContent(qint64 chat, qint64 answers, const QJsonObject &content)
{
    QJsonObject send{{"@type"_L1, u"sendMessage"_s}, {"chat_id"_L1, chat}, {"input_message_content"_L1, content}};
    if (answers) {
        send.insert("reply_to"_L1, QJsonObject{{"@type"_L1, u"inputMessageReplyToMessage"_s}, {"message_id"_L1, answers}});
    }
    m_td.send(send, [this, chat](const QJsonObject &answer) {
        if (type(answer) == "error"_L1) {
            m_out({{"type"_L1, u"refused"_s}, {"chat"_L1, QString::number(chat)}, {"error"_L1, nameOfError(answer)}});
        }
    });
}

void Engine::edit(qint64 chat, qint64 message, const QString &words)
{
    QJsonObject content;
    for (const QJsonObject &m : std::as_const(m_history[chat].messages)) {
        if (idOf(m) == message) {
            content = m.value("content"_L1).toObject();
        }
    }
    const bool bare = type(content) == "messageText"_L1;
    if (content.isEmpty() || (bare && words.isEmpty())) {
        return;
    }
    QJsonObject change{{"chat_id"_L1, chat}, {"message_id"_L1, message}};
    if (bare) {
        change.insert("@type"_L1, u"editMessageText"_s);
        change.insert("input_message_content"_L1, QJsonObject{{"@type"_L1, u"inputMessageText"_s}, {"text"_L1, formatted(words)}});
    } else {
        change.insert("@type"_L1, u"editMessageCaption"_s);
        change.insert("caption"_L1, formatted(words));
    }
    m_td.send(change, [this, chat](const QJsonObject &answer) {
        if (type(answer) == "error"_L1) {
            m_out({{"type"_L1, u"refused"_s}, {"chat"_L1, QString::number(chat)}, {"error"_L1, u"edit"_s}});
        }
    });
}

// What may be done with a message, which only Telegram knows.
void Engine::answerCan(const QJsonObject &request)
{
    const qint64 chat = number(request.value("chat"_L1));
    const qint64 message = number(request.value("message"_L1));
    m_td.send({{"@type"_L1, u"getMessageProperties"_s}, {"chat_id"_L1, chat}, {"message_id"_L1, message}}, [this, request, chat, message](const QJsonObject &may) {
        m_td.send({{"@type"_L1, u"getMessageAvailableReactions"_s}, {"chat_id"_L1, chat}, {"message_id"_L1, message}, {"row_size"_L1, 8}}, [this, request, may](const QJsonObject &all) {
            QJsonArray emoji;
            for (const QLatin1StringView group : {"top_reactions"_L1, "popular_reactions"_L1}) {
                for (const QJsonValue &value : all.value(group).toArray()) {
                    const QJsonObject how = value.toObject().value("type"_L1).toObject();
                    const QJsonValue one = how.value("emoji"_L1);
                    if (emoji.size() < 8 && type(how) == "reactionTypeEmoji"_L1 && !value.toObject().value("needs_premium"_L1).toBool() && !emoji.contains(one)) {
                        emoji.append(one);
                    }
                }
            }
            reply(request, {{"reply"_L1, may.value("can_be_replied"_L1).toBool()},
                            {"edit"_L1, may.value("can_be_edited"_L1).toBool()},
                            {"delete"_L1, may.value("can_be_deleted_only_for_self"_L1).toBool()},
                            {"everyone"_L1, may.value("can_be_deleted_for_all_users"_L1).toBool()},
                            {"reactions"_L1, emoji}});
        });
    });
}

// GIFs are found by an account of Telegram's own, as in its apps. Without
// words, the ones this account kept come first.
void Engine::answerGifs(const QJsonObject &request)
{
    if (request.value("words"_L1).toString().trimmed().isEmpty()) {
        m_td.send({{"@type"_L1, u"getSavedAnimations"_s}}, [this, request](const QJsonObject &answer) {
            QJsonArray gifs;
            for (const QJsonValue &value : answer.value("animations"_L1).toArray()) {
                QJsonObject part = fileOf({{"@type"_L1, u"messageAnimation"_s}, {"animation"_L1, value}});
                gifs.append(QJsonObject{{"id"_L1, part.value("id"_L1)}, {"query"_L1, QString()}, {"part"_L1, part}});
            }
            if (gifs.isEmpty()) {
                askGifs(request);
            } else {
                reply(request, {{"gifs"_L1, gifs}});
            }
        });
    } else {
        askGifs(request);
    }
}

void Engine::askGifs(const QJsonObject &request)
{
    if (!m_gifs) {
        m_td.send({{"@type"_L1, u"searchPublicChat"_s}, {"username"_L1, u"gif"_s}}, [this, request](const QJsonObject &answer) {
            m_gifs = number(answer.value("type"_L1).toObject().value("user_id"_L1));
            if (m_gifs) {
                askGifs(request);
            } else {
                reply(request, {{"error"_L1, u"offline"_s}});
            }
        });
        return;
    }
    m_td.send({{"@type"_L1, u"getInlineQueryResults"_s},
               {"bot_user_id"_L1, m_gifs},
               {"chat_id"_L1, number(request.value("chat"_L1))},
               {"query"_L1, request.value("words"_L1).toString().trimmed()},
               {"offset"_L1, QString()}},
              [this, request](const QJsonObject &answer) {
                  if (type(answer) == "error"_L1) {
                      reply(request, {{"error"_L1, nameOfError(answer)}});
                      return;
                  }
                  QJsonArray gifs;
                  for (const QJsonValue &value : answer.value("results"_L1).toArray()) {
                      const QJsonObject one = value.toObject();
                      if (type(one) == "inlineQueryResultAnimation"_L1) {
                          gifs.append(QJsonObject{{"id"_L1, one.value("id"_L1)},
                                                  {"query"_L1, QString::number(number(answer.value("inline_query_id"_L1)))},
                                                  {"part"_L1, fileOf({{"@type"_L1, u"messageAnimation"_s}, {"animation"_L1, one.value("animation"_L1)}})}});
                      }
                  }
                  reply(request, {{"gifs"_L1, gifs}});
              });
}

void Engine::answerStickers(const QJsonObject &request)
{
    const auto shownOf = [this](const QJsonArray &stickers) {
        QJsonArray list;
        for (const QJsonValue &value : stickers) {
            QJsonObject part = fileOf({{"@type"_L1, u"messageSticker"_s}, {"sticker"_L1, value}});
            const QJsonObject sticker = value.toObject();
            if (part.isEmpty()) {
                continue;
            }
            // Shown by its still picture, sent as itself.
            part.insert("show"_L1, part.value("still"_L1).toString().isEmpty() ? part.value("id"_L1) : part.value("still"_L1));
            part.insert("id"_L1, fileId(sticker.value("sticker"_L1).toObject()));
            part.insert("emoji"_L1, sticker.value("emoji"_L1));
            part.remove("thumbnail"_L1);
            list.append(part);
        }
        return list;
    };
    m_td.send({{"@type"_L1, u"getRecentStickers"_s}, {"is_attached"_L1, false}}, [this, request, shownOf](const QJsonObject &recent) {
        const QJsonArray used = shownOf(recent.value("stickers"_L1).toArray());
        m_td.send({{"@type"_L1, u"getInstalledStickerSets"_s}, {"sticker_type"_L1, QJsonObject{{"@type"_L1, u"stickerTypeRegular"_s}}}}, [this, request, shownOf, used](const QJsonObject &answer) {
            const QJsonArray sets = answer.value("sets"_L1).toArray();
            const qsizetype many = std::min<qsizetype>(sets.size(), StickerSets);
            const auto found = std::make_shared<QMap<qsizetype, QJsonObject>>();
            if (!used.isEmpty()) {
                found->insert(-1, {{"title"_L1, QString()}, {"stickers"_L1, used}});
            }
            const auto done = [this, request, found] {
                QJsonArray list;
                for (const QJsonObject &set : std::as_const(*found)) {
                    list.append(set);
                }
                reply(request, {{"sets"_L1, list}});
            };
            if (many == 0) {
                done();
                return;
            }
            const auto left = std::make_shared<qsizetype>(many);
            for (qsizetype i = 0; i < many; ++i) {
                m_td.send({{"@type"_L1, u"getStickerSet"_s}, {"set_id"_L1, sets.at(i).toObject().value("id"_L1)}}, [i, found, left, done, shownOf](const QJsonObject &set) {
                    if (type(set) == "stickerSet"_L1) {
                        found->insert(i, {{"title"_L1, set.value("title"_L1)}, {"stickers"_L1, shownOf(set.value("stickers"_L1).toArray())}});
                    }
                    if (--*left == 0) {
                        done();
                    }
                });
            }
        });
    });
}
