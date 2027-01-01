#include "engine.h"
#include "faketd.h"

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QJsonDocument>

#include <cstdio>

using namespace Qt::StringLiterals;

namespace
{
int failed = 0;
QList<QJsonObject> said;

QJsonObject json(const char *text)
{
    QJsonParseError error;
    const QJsonObject object = QJsonDocument::fromJson(text, &error).object();
    if (error.error != QJsonParseError::NoError) {
        qFatal("%s in %s", qPrintable(error.errorString()), text);
    }
    return object;
}

void ok(const char *what, bool good)
{
    failed += !good;
    std::printf("%s %s\n", good ? "ok  " : "FAIL", what);
    if (!good) {
        for (const QJsonObject &one : said.sliced(std::max<qsizetype>(0, said.size() - 4))) {
            std::printf("       %s\n", QJsonDocument(one).toJson(QJsonDocument::Compact).constData());
        }
    }
}

void wait(int ms = 60)
{
    QElapsedTimer timer;
    timer.start();
    while (timer.elapsed() < ms) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 5);
    }
}

void update(const char *text)
{
    Q_EMIT FakeTd::td->update(json(text));
}

void authorization(const QByteArray &state)
{
    update("{\"@type\":\"updateAuthorizationState\",\"authorization_state\":" + state + "}");
}

// The last request of a type, taken, or an empty one.
FakeTd::Asked taken(const char *type)
{
    for (qsizetype i = FakeTd::asked.size() - 1; i >= 0; --i) {
        if (FakeTd::asked.at(i).request.value("@type"_L1).toString() == QLatin1String(type)) {
            return FakeTd::asked.takeAt(i);
        }
    }
    return {};
}

QJsonObject last(const char *type)
{
    for (qsizetype i = said.size() - 1; i >= 0; --i) {
        if (said.at(i).value("type"_L1).toString() == QLatin1String(type)) {
            return said.at(i);
        }
    }
    return {};
}

QByteArray message(int id, int chat, const char *words, bool out = false, const char *more = "", const char *sender = R"({"@type":"messageSenderUser","user_id":5})")
{
    return QByteArray(R"({"@type":"message","id":)") + QByteArray::number(id) + R"(,"chat_id":)" + QByteArray::number(chat) + R"(,"date":)" + QByteArray::number(1700000000 + id)
        + R"(,"is_outgoing":)" + (out ? "true" : "false") + R"(,"sender_id":)" + sender + more
        + R"(,"content":{"@type":"messageText","text":{"@type":"formattedText","text":")" + words + R"("}}})";
}

QByteArray chat(int id, const char *title, const char *type, const char *more = "")
{
    return QByteArray(R"({"@type":"updateNewChat","chat":{"@type":"chat","id":)") + QByteArray::number(id) + R"(,"title":")" + title + R"(","type":)" + type
        + R"(,"permissions":{"can_send_basic_messages":true},"notification_settings":{"use_default_mute_for":true},"positions":[{"list":{"@type":"chatListMain"},"order":"9"}],
             "last_read_inbox_message_id":0,"last_read_outbox_message_id":0,"unread_count":0)"
        + more + "}}";
}
}

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    Engine engine([](const QJsonObject &event) { said.append(event); });

    engine.handle(json(R"({"op":"start","data":"/tmp/none","key":"00"})"));
    authorization(R"({"@type":"authorizationStateWaitTdlibParameters"})");
    const QJsonObject parameters = taken("setTdlibParameters").request;
    ok("keeps its database encrypted", !parameters.value("database_encryption_key"_L1).toString().isEmpty());
    authorization(R"({"@type":"authorizationStateWaitPhoneNumber"})");
    ok("asks for a code to scan", !taken("requestQrCodeAuthentication").request.isEmpty());
    authorization(R"({"@type":"authorizationStateWaitOtherDeviceConfirmation","link":"tg://login?token=a"})");
    ok("gives it", last("state").value("link"_L1) == "tg://login?token=a"_L1);

    engine.handle(json(R"({"op":"sign-in","step":"by-phone"})"));
    ok("a number instead", last("state").value("state"_L1) == "phone"_L1 && !taken("logOut").request.isEmpty());
    engine.handle(json(R"({"op":"sign-in","step":"phone","value":"+44 7700 900123"})"));
    ok("waits until Telegram has begun again", taken("setAuthenticationPhoneNumber").request.isEmpty());
    authorization(R"({"@type":"authorizationStateClosed"})");
    authorization(R"({"@type":"authorizationStateWaitPhoneNumber"})");
    FakeTd::Asked number = taken("setAuthenticationPhoneNumber");
    ok("then gives it the number", number.request.value("phone_number"_L1) == "+447700900123"_L1);
    number.done(json(R"({"@type":"error","code":400,"message":"PHONE_NUMBER_INVALID"})"));
    ok("a wrong one is said", last("state").value("error"_L1) == "number"_L1 && !last("state").contains("busy"_L1));
    authorization(R"({"@type":"authorizationStateWaitRegistration"})");
    ok("one without an account too", last("state").value("error"_L1) == "no-account"_L1 && last("state").value("state"_L1) == "phone"_L1);
    authorization(R"({"@type":"authorizationStateWaitCode","code_info":{"phone_number":"447700900123","type":{"@type":"authenticationCodeTypeTelegramMessage","length":5}}})");
    ok("the code", last("state").value("by"_L1) == "telegram"_L1 && last("state").value("length"_L1).toInt() == 5);
    authorization(R"({"@type":"authorizationStateWaitPassword","password_hint":"where"})");
    ok("the password", last("state").value("hint"_L1) == "where"_L1);

    update(R"({"@type":"updateUser","user":{"id":5,"first_name":"Jo","last_name":"Carter","phone_number":"447700900411","type":{"@type":"userTypeRegular"}}})");
    update(R"({"@type":"updateUser","user":{"id":1,"first_name":"Alex","last_name":"","phone_number":"447700900123","type":{"@type":"userTypeRegular"}}})");
    update(R"({"@type":"updateSupergroup","supergroup":{"id":30,"member_count":900,"status":{"@type":"chatMemberStatusMember"}}})");
    update(chat(5, "Jo Carter", R"({"@type":"chatTypePrivate","user_id":5})", (",\"last_message\":" + message(90, 5, "Hello")).constData()));
    update(chat(1, "Alex", R"({"@type":"chatTypePrivate","user_id":1})"));
    update(chat(-30, "Hills", R"({"@type":"chatTypeSupergroup","supergroup_id":30,"is_channel":true})"));
    update(chat(-31, "Club", R"({"@type":"chatTypeBasicGroup","basic_group_id":31})"));
    ok("no chats before it is signed in", last("chats").isEmpty());
    authorization(R"({"@type":"authorizationStateReady"})");
    taken("getMe").done(json(R"({"@type":"user","id":1,"first_name":"Alex","phone_number":"447700900123"})"));
    wait();
    ok("signed in", last("state").value("state"_L1) == "ready"_L1 && last("state").value("name"_L1) == "Alex"_L1);
    QHash<QString, QJsonObject> chats;
    for (const QJsonValue &value : last("chats").value("chats"_L1).toArray()) {
        chats.insert(value.toObject().value("id"_L1).toString(), value.toObject());
    }
    ok("all of them at once", chats.size() == 4);
    ok("a person", chats[u"5"_s].value("kind"_L1) == "person"_L1 && chats[u"5"_s].value("last"_L1).toObject().value("text"_L1) == "Hello"_L1);
    ok("oneself", chats[u"1"_s].value("kind"_L1) == "self"_L1);
    ok("a channel only its admins write in", chats[u"-30"_s].value("kind"_L1) == "channel"_L1 && chats[u"-30"_s].value("locked"_L1).toBool());
    ok("a group", chats[u"-31"_s].value("group"_L1).toBool() && !chats[u"-31"_s].value("locked"_L1).toBool());

    engine.handle(json(R"({"op":"history","n":1,"chat":"5","count":3})"));
    FakeTd::Asked page = taken("getChatHistory");
    ok("asks from the newest", page.request.value("from_message_id"_L1).toInteger() == 0);
    page.done(json(R"({"@type":"messages","messages":[)" + message(90, 5, "Hello") + "]}"));
    page = taken("getChatHistory");
    ok("and on from what it was given", page.request.value("from_message_id"_L1).toInteger() == 90);
    page.done(json(R"({"@type":"messages","messages":[)" + message(80, 5, "Later?", true) + "," + message(70, 5, "Hi") + "," + message(60, 5, "Oldest") + "]}"));
    QJsonObject thread = last("reply").value("thread"_L1).toObject();
    QJsonArray messages = thread.value("messages"_L1).toArray();
    ok("oldest first, as many as asked", messages.size() == 3 && messages.at(0).toObject().value("text"_L1) == "Hi"_L1 && thread.value("more"_L1).toBool());
    ok("sent, not read", messages.at(1).toObject().value("state"_L1) == "sent"_L1);
    update(R"({"@type":"updateChatReadOutbox","chat_id":5,"last_read_outbox_message_id":80})");
    engine.handle(json(R"({"op":"history","n":2,"chat":"5","count":3})"));
    messages = last("reply").value("thread"_L1).toObject().value("messages"_L1).toArray();
    ok("read, and no second fetch", messages.at(1).toObject().value("state"_L1) == "read"_L1 && taken("getChatHistory").request.isEmpty());
    engine.handle(json(R"({"op":"history","n":3,"chat":"5","count":50})"));
    taken("getChatHistory").done(json(R"({"@type":"messages","messages":[]})"));
    ok("the beginning", !last("reply").value("thread"_L1).toObject().value("more"_L1).toBool());

    engine.handle(json(R"({"op":"send","chat":"5","text":" On my way ","files":[]})"));
    const QJsonObject sending = taken("sendMessage").request.value("input_message_content"_L1).toObject();
    ok("sends the words", sending.value("text"_L1).toObject().value("text"_L1) == "On my way"_L1);
    update(R"({"@type":"updateNewMessage","message":)" + message(1000, 5, "On my way", true, R"(,"sending_state":{"@type":"messageSendingStatePending"})") + "}");
    engine.handle(json(R"({"op":"history","n":4,"chat":"5","count":50})"));
    messages = last("reply").value("thread"_L1).toObject().value("messages"_L1).toArray();
    ok("on its way", messages.last().toObject().value("state"_L1) == "sending"_L1);
    update(R"({"@type":"updateMessageSendSucceeded","old_message_id":1000,"message":)" + message(100, 5, "On my way", true) + "}");
    engine.handle(json(R"({"op":"history","n":5,"chat":"5","count":50})"));
    messages = last("reply").value("thread"_L1).toObject().value("messages"_L1).toArray();
    ok("sent, once", messages.last().toObject().value("id"_L1) == "100"_L1 && messages.last().toObject().value("state"_L1) == "sent"_L1 && messages.size() == 5);
    update(R"({"@type":"updateNewMessage","message":)" + message(1001, 5, "Lost", true, R"(,"sending_state":{"@type":"messageSendingStatePending"})") + "}");
    update(R"({"@type":"updateMessageSendFailed","old_message_id":1001,"message":)" + message(1001, 5, "Lost", true, R"(,"sending_state":{"@type":"messageSendingStateFailed"})") + "}");
    ok("one that failed", last("failed").value("message"_L1).toObject().value("state"_L1) == "failed"_L1);

    said.clear();
    update(R"({"@type":"updateNewMessage","message":)" + message(110, 5, "Good") + "}");
    ok("one that came in", last("received").value("message"_L1).toObject().value("text"_L1) == "Good"_L1 && !last("received").value("quiet"_L1).toBool());
    said.clear();
    update(R"({"@type":"updateChatReadInbox","chat_id":5,"last_read_inbox_message_id":120,"unread_count":0})");
    update(R"({"@type":"updateNewMessage","message":)" + message(115, 5, "Seen elsewhere") + "}");
    ok("one read elsewhere is not news", last("received").isEmpty());
    update(R"({"@type":"updateScopeNotificationSettings","scope":{"@type":"notificationSettingsScopeGroupChats"},"notification_settings":{"mute_for":999}})");
    update(R"({"@type":"updateNewMessage","message":)" + message(10, -31, "Anyone?") + "}");
    ok("a muted group's is quiet and has a name", last("received").value("quiet"_L1).toBool() && last("received").value("message"_L1).toObject().value("by"_L1) == "Jo Carter"_L1);
    update(R"({"@type":"updateNewMessage","message":)" + message(11, -31, "You?", false, R"(,"contains_unread_mention":true)") + "}");
    ok("one to you comes through a muted group", !last("received").value("quiet"_L1).toBool());
    update(R"({"@type":"updateScopeNotificationSettings","scope":{"@type":"notificationSettingsScopeGroupChats"},"notification_settings":{"mute_for":999,"disable_mention_notifications":true}})");
    update(R"({"@type":"updateNewMessage","message":)" + message(12, -31, "You?", false, R"(,"contains_unread_mention":true)") + "}");
    ok("unless those are off too", last("received").value("quiet"_L1).toBool());
    said.clear();
    update(chat(61, "Nia Cole", R"({"@type":"chatTypePrivate","user_id":61})").replace(R"([{"list":{"@type":"chatListMain"},"order":"9"}])", "[]"));
    update(R"({"@type":"updateNewMessage","message":)" + message(30, 61, "Hello, new here") + "}");
    const bool early = last("received").isEmpty();
    update(R"({"@type":"updateChatLastMessage","chat_id":61,"last_message":)" + message(30, 61, "Hello, new here") + R"(,"positions":[{"list":{"@type":"chatListMain"},"order":"12"}]})");
    ok("the first from someone new waits for its chat, then comes", early && last("received").value("chat"_L1) == "61"_L1 && !last("received").value("quiet"_L1).toBool());
    update(chat(777000, "Telegram", R"({"@type":"chatTypePrivate","user_id":777000})"));
    update(R"({"@type":"updateNewMessage","message":)" + message(20, 777000, "Login code: 48213. Do not share it.") + "}");
    ok("a sign-in code", last("received").value("message"_L1).toObject().value("code"_L1) == "48213"_L1);
    update(R"({"@type":"updateDeleteMessages","chat_id":5,"message_ids":[115,110],"from_cache":false,"is_permanent":true})");
    engine.handle(json(R"({"op":"history","n":6,"chat":"5","count":50})"));
    ok("deleted ones go", last("reply").value("thread"_L1).toObject().value("messages"_L1).toArray().last().toObject().value("text"_L1) == "Lost"_L1);

    engine.handle(json(R"({"op":"history","n":7,"chat":"-30","count":5})"));
    taken("getChatSponsoredMessages").done(json(R"({"@type":"sponsoredMessages","messages":[{"message_id":7,"title":"Boots","button_text":"Look","sponsor":{"url":"https://example.com"},"content":{"@type":"messageText","text":{"text":"Resoled"}}}]})"));
    taken("getChatHistory").done(json(R"({"@type":"messages","messages":[]})"));
    ok("a channel's sponsor", last("reply").value("thread"_L1).toObject().value("sponsored"_L1).toObject().value("title"_L1) == "Boots"_L1);
    engine.handle(json(R"({"op":"file","n":8,"chat":"5","message":"90","part":"12"})"));
    taken("downloadFile").done(json(R"({"@type":"file","local":{"path":"/a/b","is_downloading_completed":true}})"));
    ok("a file", last("reply").value("path"_L1) == "/a/b"_L1);

    update(R"({"@type":"updateUser","user":{"id":5,"first_name":"Jo","last_name":"Carter","profile_photo":{"small":{"id":61}},"status":{"@type":"userStatusOnline"},"type":{"@type":"userTypeRegular"}}})");
    engine.handle(json(R"({"op":"open","chat":"5"})"));
    update(R"({"@type":"updateChatPhoto","chat_id":5,"photo":{"small":{"id":62}}})");
    update(R"({"@type":"updateChatAction","chat_id":5,"sender_id":{"@type":"messageSenderUser","user_id":5},"action":{"@type":"chatActionTyping"}})");
    wait();
    QJsonObject jo = last("chats").value("chats"_L1).toArray().first().toObject();
    ok("a picture, here and writing", jo.value("photo"_L1) == "62"_L1 && jo.value("here"_L1).toBool() && jo.value("typing"_L1).toArray() == QJsonArray{u"Jo Carter"_s});
    update(R"({"@type":"updateUserStatus","user_id":5,"status":{"@type":"userStatusOffline","was_online":1700000000}})");
    update(R"({"@type":"updateNewMessage","message":)" + message(200, 5, "Which?", false,
        R"(,"edit_date":9,"forward_info":{"origin":{"@type":"messageOriginHiddenUser","sender_name":"Ana"}},"reply_to":{"@type":"messageReplyToMessage","chat_id":5,"message_id":3},
            "interaction_info":{"reactions":{"reactions":[{"type":{"@type":"reactionTypeEmoji","emoji":"👍"},"total_count":2,"is_chosen":true}]}})") + "}");
    wait();
    jo = last("chats").value("chats"_L1).toArray().first().toObject();
    ok("and gone again", !jo.value("here"_L1).toBool() && jo.value("seen"_L1).toDouble() == 1700000000000. && jo.value("typing"_L1).toArray().isEmpty());
    engine.handle(json(R"({"op":"history","n":20,"chat":"5","count":50})"));
    taken("getRepliedMessage").done(json(message(3, 5, "Left or right?", true)));
    engine.handle(json(R"({"op":"history","n":21,"chat":"5","count":50})"));
    const auto one = [](const char *id) {
        for (const QJsonValue &value : last("reply").value("thread"_L1).toObject().value("messages"_L1).toArray()) {
            if (value.toObject().value("id"_L1) == QLatin1String(id)) {
                return value.toObject();
            }
        }
        return QJsonObject();
    };
    QJsonObject which = one("200");
    ok("what it answers, from further back", which.value("reply"_L1).toObject().value("text"_L1) == "Left or right?"_L1 && which.value("reply"_L1).toObject().value("out"_L1).toBool());
    ok("edited and passed on", which.value("edited"_L1).toBool() && which.value("from"_L1) == "Ana"_L1);
    ok("reactions", which.value("reactions"_L1).toArray().first().toObject().value("count"_L1).toInt() == 2 && which.value("reactions"_L1).toArray().first().toObject().value("mine"_L1).toBool());
    said.clear();
    update(R"({"@type":"updateMessageInteractionInfo","chat_id":5,"message_id":200,"interaction_info":{"view_count":7,"reactions":{"reactions":[{"type":{"@type":"reactionTypeEmoji","emoji":"👍"},"total_count":2,"is_chosen":true}]}}})");
    ok("a count of views is not news", last("changed").isEmpty());
    update(R"({"@type":"updateMessageContent","chat_id":5,"message_id":200,"new_content":{"@type":"messageText",
        "text":{"text":"Look here now","entities":[{"offset":0,"length":4,"type":{"@type":"textEntityTypeBold"}},{"offset":5,"length":4,"type":{"@type":"textEntityTypeTextUrl","url":"https://example.com"}}]},
        "link_preview":{"url":"https://example.com","site_name":"Example","title":"A page","description":{"text":"About it"},"type":{"@type":"linkPreviewTypeArticle","photo":{"sizes":[{"width":800,"height":400,"photo":{"id":71}}]}}}}})");
    engine.handle(json(R"({"op":"history","n":22,"chat":"5","count":50})"));
    which = one("200");
    ok("bold and a link", which.value("marks"_L1).toArray().size() == 2 && which.value("marks"_L1).toArray().at(1).toObject().value("url"_L1) == "https://example.com"_L1);
    ok("the page behind it", which.value("preview"_L1).toObject().value("part"_L1) == "71"_L1 && which.value("preview"_L1).toObject().value("title"_L1) == "A page"_L1);
    update(R"({"@type":"updateMessageContent","chat_id":5,"message_id":200,"new_content":{"@type":"messageAnimation","caption":{"text":""},
        "animation":{"width":320,"height":240,"mime_type":"video/mp4","thumbnail":{"file":{"id":81}},"animation":{"id":80}}}})");
    engine.handle(json(R"({"op":"history","n":23,"chat":"5","count":50})"));
    const QJsonObject gif = one("200").value("parts"_L1).toArray().first().toObject();
    ok("a GIF with its still", gif.value("id"_L1) == "80"_L1 && gif.value("still"_L1) == "81"_L1 && gif.value("mime"_L1) == "video/mp4"_L1);

    engine.handle(json(R"({"op":"send","chat":"5","text":"That one","files":[],"reply":"200"})"));
    ok("answers it", taken("sendMessage").request.value("reply_to"_L1).toObject().value("message_id"_L1).toInteger() == 200);
    engine.handle(json(R"({"op":"send","chat":"5","text":"","files":["/a/v.ogg"],"voice":7})"));
    ok("a voice message", taken("sendMessage").request.value("input_message_content"_L1).toObject().value("voice_note"_L1).toObject().value("duration"_L1).toInt() == 7);
    engine.handle(json(R"({"op":"react","chat":"5","message":"200","emoji":"🔥","on":true})"));
    ok("reacts", taken("addMessageReaction").request.value("reaction_type"_L1).toObject().value("emoji"_L1) == u"🔥"_s);
    engine.handle(json(R"({"op":"edit","chat":"5","message":"100","text":"Nearly there"})"));
    ok("edits", taken("editMessageText").request.value("message_id"_L1).toInteger() == 100);
    engine.handle(json(R"({"op":"delete","chat":"5","message":"100","everyone":true})"));
    ok("takes back", taken("deleteMessages").request.value("revoke"_L1).toBool());
    engine.handle(json(R"({"op":"delete","chat":"5","message":"100"})"));
    ok("only here unless told", !taken("deleteMessages").request.value("revoke"_L1).toBool());
    engine.handle(json(R"({"op":"can","n":30,"chat":"5","message":"100"})"));
    taken("getMessageProperties").done(json(R"({"@type":"messageProperties","can_be_edited":true,"can_be_replied":true})"));
    taken("getMessageAvailableReactions").done(json(R"({"@type":"availableReactions","top_reactions":[{"type":{"@type":"reactionTypeEmoji","emoji":"👍"}},{"type":{"@type":"reactionTypeEmoji","emoji":"💎"},"needs_premium":true}]})"));
    ok("what may be done", last("reply").value("edit"_L1).toBool() && !last("reply").value("everyone"_L1).toBool() && last("reply").value("reactions"_L1).toArray().size() == 1);
    engine.handle(json(R"({"op":"gifs","n":31,"chat":"5","words":"rain"})"));
    taken("searchPublicChat").done(json(R"({"@type":"chat","id":9,"type":{"@type":"chatTypePrivate","user_id":9}})"));
    taken("getInlineQueryResults").done(json(R"({"@type":"inlineQueryResults","inline_query_id":"77","results":[{"@type":"inlineQueryResultAnimation","id":"a","animation":{"animation":{"id":90},"mime_type":"video/mp4"}}]})"));
    ok("finds GIFs", last("reply").value("gifs"_L1).toArray().first().toObject().value("query"_L1) == "77"_L1);
    engine.handle(json(R"({"op":"send","chat":"5","gif":{"query":"77","id":"a"}})"));
    ok("sends one", taken("sendInlineQueryResultMessage").request.value("result_id"_L1) == "a"_L1);
    engine.handle(json(R"({"op":"stickers","n":32})"));
    taken("getRecentStickers").done(json(R"({"@type":"stickers","stickers":[]})"));
    taken("getInstalledStickerSets").done(json(R"({"@type":"stickerSets","sets":[{"id":"4"}]})"));
    taken("getStickerSet").done(json(R"({"@type":"stickerSet","title":"Ducks","stickers":[{"emoji":"🦆","format":{"@type":"stickerFormatTgs"},"thumbnail":{"file":{"id":95}},"sticker":{"id":94}}]})"));
    const QJsonObject duck = last("reply").value("sets"_L1).toArray().first().toObject().value("stickers"_L1).toArray().first().toObject();
    ok("stickers, shown by their still", duck.value("id"_L1) == "94"_L1 && duck.value("show"_L1) == "95"_L1);

    const FakeTd::Asked archive = taken("loadChats");
    ok("the archive too", archive.request.value("chat_list"_L1).toObject().value("@type"_L1) == "chatListArchive"_L1);
    taken("loadChats").done(json(R"({"@type":"ok"})"));
    const FakeTd::Asked rest = taken("loadChats");
    ok("and the rest of a long list", rest.request.value("chat_list"_L1).toObject().value("@type"_L1) == "chatListMain"_L1);
    rest.done(json(R"({"@type":"error","code":404,"message":"Not Found"})"));
    ok("until there are no more", taken("loadChats").request.isEmpty());
    update(chat(8, "Old Club", R"({"@type":"chatTypeBasicGroup","basic_group_id":38})"));
    update(R"({"@type":"updateChatPosition","chat_id":8,"position":{"list":{"@type":"chatListMain"},"order":"0"}})");
    update(R"({"@type":"updateChatPosition","chat_id":8,"position":{"list":{"@type":"chatListArchive"},"order":"4"}})");
    wait();
    bool there = false;
    for (const QJsonValue &one : last("chats").value("chats"_L1).toArray()) {
        there = there || (one.toObject().value("id"_L1) == "8"_L1 && one.toObject().value("archived"_L1).toBool());
    }
    ok("an archived chat says so", there);
    engine.handle(json(R"({"op":"archive","chat":"8","on":false})"));
    ok("and can be taken out", taken("addChatToList").request.value("chat_list"_L1).toObject().value("@type"_L1) == "chatListMain"_L1);

    engine.handle(json(R"({"op":"sign-out"})"));
    ok("signs out", !taken("logOut").request.isEmpty());
    authorization(R"({"@type":"authorizationStateClosed"})");
    ok("and says so", last("state").value("state"_L1) == "signed-out"_L1);
    std::printf("%d failed\n", failed);
    return failed > 0;
}
