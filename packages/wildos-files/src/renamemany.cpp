#include "renamemany.h"

#include <QHash>
#include <QMimeDatabase>
#include <QUuid>

namespace
{
QUrl sibling(const QUrl &url, const QString &name)
{
    const QString path = url.adjusted(QUrl::StripTrailingSlash).path();
    QUrl result = url;
    result.setPath(path.left(path.lastIndexOf(QLatin1Char('/')) + 1) + name);
    return result;
}

QString key(const QUrl &url)
{
    return RenameMany::folded(url.adjusted(QUrl::StripTrailingSlash).toString());
}
}

namespace RenameMany
{
QString folded(const QString &name)
{
    return name.toCaseFolded();
}

QString extension(const QString &name)
{
    static QMimeDatabase db;
    const QString known = db.suffixForFileName(name);
    if (!known.isEmpty() && name.size() > known.size() + 1) {
        return name.right(known.size() + 1);
    }
    const auto dot = name.lastIndexOf(QLatin1Char('.'));
    // "Mr. Smith" has no extension.
    if (dot <= 0 || dot == name.size() - 1 || name.indexOf(QLatin1Char(' '), dot) >= 0) {
        return {};
    }
    return name.mid(dot);
}

Renames plan(const QList<Item> &items, const QUrl &edited, const QString &visible, const QString &typed, const QSet<QString> &others)
{
    QString base = typed.trimmed();
    // An extension typed along with the name belongs to the item being
    // edited; the others keep theirs.
    QString changed;
    for (const Item &item : items) {
        if (item.url != edited || item.isDir) {
            continue;
        }
        const QString shown = extension(visible);
        if (shown.isEmpty()) {
            break;
        }
        static QMimeDatabase db;
        const QString known = db.suffixForFileName(base);
        if (base.size() > shown.size() && base.endsWith(shown, Qt::CaseInsensitive)) {
            changed = base.right(shown.size());
            base.chop(shown.size());
        } else if (!known.isEmpty() && base.size() > known.size() + 1) {
            changed = base.right(known.size() + 1);
            base.chop(changed.size());
        }
        break;
    }
    base = base.trimmed();

    QSet<QString> taken;
    for (const QString &name : others) {
        taken.insert(folded(name));
        // With extensions hidden, "Trip (2)" twice would look like one name.
        taken.insert(folded(name.chopped(extension(name).size())));
    }
    Renames renames;
    int n = 0;
    for (const Item &item : items) {
        const QString ending = item.isDir ? QString() : item.url == edited && !changed.isEmpty() ? changed : extension(item.name);
        QString stem;
        do {
            stem = QStringLiteral("%1 (%2)").arg(base, QString::number(++n));
        } while (taken.contains(folded(stem)) || taken.contains(folded(stem + ending)));
        const QString name = stem + ending;
        if (name != item.name) {
            renames.append({item.url, sibling(item.url, name)});
        }
    }
    return renames;
}

Renames ordered(const Renames &renames)
{
    Renames result;
    // Who has each name now, and whose turn waits for it.
    QHash<QString, qsizetype> holder;
    for (qsizetype i = 0; i < renames.size(); ++i) {
        holder.insert(key(renames.at(i).first), i);
    }
    QList<QUrl> now;
    for (const auto &rename : renames) {
        now.append(rename.first);
    }
    QList<bool> done(renames.size(), false);
    for (qsizetype start = 0; start < renames.size(); ++start) {
        QList<qsizetype> chain;
        qsizetype i = start;
        while (i >= 0 && !done.at(i)) {
            if (chain.contains(i)) {
                // Round in a circle: this one steps aside so the rest can go.
                const QUrl target = renames.at(i).second;
                const QUrl aside = sibling(target, QLatin1Char('~') + QUuid::createUuid().toString(QUuid::Id128).left(8) + QLatin1Char(' ') + target.fileName());
                result.append({now.at(i), aside});
                now[i] = aside;
                break;
            }
            chain.append(i);
            const qsizetype next = holder.value(key(renames.at(i).second), -1);
            // Only the case of the letters changes.
            i = next == i ? -1 : next;
        }
        while (!chain.isEmpty()) {
            const qsizetype last = chain.takeLast();
            result.append({now.at(last), renames.at(last).second});
            done[last] = true;
        }
    }
    return result;
}
}
