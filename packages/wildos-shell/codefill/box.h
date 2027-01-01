/*
    SPDX-FileCopyrightText: 2027 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <QRegularExpression>
#include <QString>
#include <QStringList>

// Which text boxes a sign-in code may go in.
namespace WildOS::Box
{

enum Kind {
    Words,
    // Its app says it is for figures: a number, a phone number or a PIN.
    Figures,
    // An address, a password or a name: for something else, for certain.
    Other,
    Terminal,
};

// Only what a code looks like is ever typed, whoever asks.
inline bool isCode(const QString &code)
{
    static const QRegularExpression shape(QStringLiteral("\\A[A-Za-z0-9]{4,10}\\z"));
    return shape.match(code).hasMatch();
}

// A terminal runs what it is given, and in a chat it would be sent to
// somebody.
inline bool appTakesCodes(const QString &app)
{
    static const QStringList never = {
        QStringLiteral("org.wildos.messages"), QStringLiteral("org.wildos.mail"),       QStringLiteral("org.wildos.terminal"),
        QStringLiteral("org.kde.konsole"),     QStringLiteral("discord"),               QStringLiteral("vesktop"),
        QStringLiteral("signal"),              QStringLiteral("org.signal.signal"),     QStringLiteral("slack"),
        QStringLiteral("com.slack.slack"),     QStringLiteral("com.discordapp.discord"), QStringLiteral("element"),
        QStringLiteral("teams-for-linux"),     QStringLiteral("ganger"),
    };
    return !never.contains(app.toLower());
}

inline bool isBrowser(const QString &app)
{
    static const QRegularExpression known(QStringLiteral("brave|firefox|librewolf|chrom|vivaldi|opera|edge|zen"));
    return known.match(app.toLower()).hasMatch();
}

// How long after a code came a plain box on a web page is still taken to be
// the one for it. Most sites don't say that theirs is for figures.
constexpr qint64 plainBoxMs = 20 * 1000;

// late: how long after the code came the box took the cursor, 0 when it was
// there first. Later it may be any box, a search one say.
inline bool takesCode(Kind kind, const QString &inIt, const QString &app, qint64 late)
{
    if (!inIt.isEmpty() || kind == Terminal || kind == Other || !appTakesCodes(app)) {
        return false;
    }
    return late == 0 || kind == Figures || (isBrowser(app) && late <= plainBoxMs);
}

// Chats on a web page, by the title of its window. Browsers say nothing that
// tells a chat's box from one for a code.
inline bool isChat(const QString &title)
{
    static const QRegularExpression known(
        QStringLiteral("\\b(chats?|messages?|messaging|inbox|dms?)\\b|whatsapp|messenger|facebook|instagram|discord|telegram|slack|microsoft teams|skype|zoom|signal"
                       "|element|matrix|mattermost|zulip|rocket\\.chat|linkedin|snapchat|viber|wechat|kakaotalk|twitch|gmail|outlook|chatgpt|claude|gemini|copilot"
                       "|perplexity|deepseek|grok|mistral"),
        QRegularExpression::CaseInsensitiveOption);
    return known.match(title).hasMatch();
}

// Whether Enter may follow the code. inIt is what the box holds now: all of
// the code, or its last character where each has a box of its own, which only
// a page that asks for a code does. Anything else and the page has moved on by
// itself. In a chat Enter would send the code to somebody.
inline bool takesEnter(Kind kind, bool manyLines, const QString &inIt, const QString &code, const QString &title)
{
    if (code.isEmpty() || manyLines || kind == Terminal || kind == Other) {
        return false;
    }
    return inIt == code.right(1) || (inIt == code && (kind == Figures || !isChat(title)));
}

}
