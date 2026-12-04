#include "messagelog.h"

#include <QClipboard>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QStandardPaths>

namespace
{
constexpr qint64 limit = 256 * 1024;
// A body long enough to be a log pasted into a dialog is cut, so one
// message can't push all the others out.
constexpr int longestText = 4000;

void trim(const QString &path)
{
    QFile file(path);
    if (file.size() <= limit || !file.open(QIODevice::ReadOnly)) {
        return;
    }
    const QByteArray all = file.readAll();
    file.close();
    qsizetype from = all.indexOf('\n', all.size() - limit / 2);
    if (from < 0) {
        return;
    }
    QSaveFile out(path);
    if (out.open(QIODevice::WriteOnly)) {
        out.write(all.mid(from + 1));
        out.commit();
    }
}
}

MessageLog::MessageLog(QObject *parent)
    : QObject(parent)
{
}

void MessageLog::record(const QString &severity, const QString &title, const QString &body) const
{
    if (severity != QLatin1String("warning") && severity != QLatin1String("error")) {
        return;
    }
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::GenericStateLocation) + QStringLiteral("/wildos");
    if (!QDir().mkpath(dir)) {
        return;
    }
    const QString path = dir + QStringLiteral("/errors.jsonl");

    const QJsonObject entry{
        {QStringLiteral("when"), QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs)},
        {QStringLiteral("severity"), severity},
        {QStringLiteral("app"), QCoreApplication::applicationName()},
        {QStringLiteral("desktop"), QGuiApplication::desktopFileName()},
        {QStringLiteral("name"), QGuiApplication::applicationDisplayName()},
        {QStringLiteral("title"), title.left(longestText)},
        {QStringLiteral("body"), body.left(longestText)},
    };
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Append)) {
        return;
    }
    // One write per line, so two apps writing at once can't interleave.
    file.write(QJsonDocument(entry).toJson(QJsonDocument::Compact) + '\n');
    file.close();
    trim(path);
}

void MessageLog::copy(const QString &text) const
{
    if (QClipboard *clipboard = QGuiApplication::clipboard()) {
        clipboard->setText(text);
    }
}
