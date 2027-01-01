#pragma once

#include "td.h"

#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QMap>
#include <QObject>
#include <QSet>

#include <functional>

// A Telegram account for Messages, without any screen of its own.
//
// Requests come in as lines of JSON and what happens goes out the same way
// (docs/messages-engines.md). It holds no words for people: errors and kinds
// of message are named, and Messages has the sentence for each.
class Engine : public QObject
{
    Q_OBJECT

public:
    using Out = std::function<void(const QJsonObject &)>;

    explicit Engine(Out out, QObject *parent = nullptr);

    void handle(const QJsonObject &request);
    // Telegram's database has to be closed before the program ends.
    void close(std::function<void()> done);
    // For the tests, which play Telegram's part.
    void update(const QJsonObject &update);

private:
    struct History {
        QList<QJsonObject> messages; // newest first
        bool complete = false;
        bool loading = false;
        QList<std::function<void()>> waiting;
    };

    void start(const QJsonObject &request);
    void authorization(const QJsonObject &state);
    void ask(const QJsonObject &request);
    void sendNumber();
    void say(const QString &state, QJsonObject more = {});
    void sayAgain();

    void sendChats();
    void chatChanged(qint64 id);
    void newMessage(const QJsonObject &message);
    void tellReceived(const QJsonObject &message);
    void withHistory(qint64 chat, int count, std::function<void()> then);
    void answerHistory(const QJsonObject &request);
    void answerFile(const QJsonObject &request);
    void sendMessage(const QJsonObject &request);
    void sponsored(qint64 chat);
    // What a reply answers, where that is further back than what is here.
    void fetchReplies(qint64 chat, const QList<QJsonObject> &messages);
    void answerCan(const QJsonObject &request);
    void answerGifs(const QJsonObject &request);
    void answerStickers(const QJsonObject &request);
    void askGifs(const QJsonObject &request);
    void edit(qint64 chat, qint64 message, const QString &words);
    void sendContent(qint64 chat, qint64 answers, const QJsonObject &content);
    void acting(qint64 chat, const QJsonObject &update);

    QJsonObject describe(qint64 id) const;
    QJsonObject shown(const QJsonObject &message) const;
    QJsonObject fileOf(const QJsonObject &content) const;
    QJsonObject brief(const QJsonObject &message) const;
    QJsonObject answered(const QJsonObject &message) const;
    QJsonObject preview(const QJsonObject &content) const;
    QJsonArray reactions(const QJsonObject &message) const;
    QString pictureOf(const QJsonObject &sender) const;
    QString nameOfOrigin(const QJsonObject &origin) const;
    QString userName(qint64 id) const;
    QString titleOf(qint64 id) const;
    QString kindOf(qint64 id) const;
    QString senderName(const QJsonObject &sender) const;
    QJsonObject membership(qint64 id) const;
    void loadChats(const QString &list);
    QJsonObject position(qint64 id, QLatin1StringView list) const;
    bool listed(qint64 id) const;
    bool archived(qint64 id) const;
    bool muted(qint64 id) const;
    bool mentionsOff(qint64 id) const;
    QString scopeOf(qint64 id) const;
    bool canWrite(qint64 id) const;
    void reply(const QJsonObject &request, QJsonObject answer = {});

    Out m_out;
    Td m_td;
    QString m_data;
    QByteArray m_key;
    QString m_state;
    QJsonObject m_said;
    QString m_connection;
    bool m_byPhone = false;
    // Beginning again without the code to scan, and the number to begin with.
    bool m_again = false;
    QString m_number;
    bool m_leaving = false;
    std::function<void()> m_closed;
    qint64 m_me = 0;
    qint64 m_open = 0;
    bool m_chatsSoon = false;
    QSet<qint64> m_changedChats;
    // Came before its chat had a place in the list.
    QHash<qint64, QJsonObject> m_early;
    QHash<qint64, QJsonObject> m_chats;
    QHash<qint64, QJsonObject> m_users;
    QHash<qint64, QJsonObject> m_supergroups;
    QHash<qint64, QJsonObject> m_basicGroups;
    QHash<QString, int> m_scopeMute;
    QHash<QString, bool> m_scopeMentionsOff;
    QHash<qint64, History> m_history;
    QList<qint64> m_recent;
    QHash<qint64, QJsonObject> m_sponsored;
    // Who is writing in a chat, by name.
    QHash<qint64, QMap<qint64, QString>> m_acting;
    // Messages answered by others and not in a history: "chat/message".
    QHash<QString, QJsonObject> m_answered;
    // The account that finds GIFs, once it was asked for.
    qint64 m_gifs = 0;
};
