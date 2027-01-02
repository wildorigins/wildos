#pragma once

#include <QList>
#include <QPair>
#include <QSet>
#include <QString>
#include <QUrl>

// Renaming several items at once, as File Explorer does: one name is typed
// and the items become "Name (1)", "Name (2)" and so on, each keeping its own
// extension.
namespace RenameMany
{
struct Item {
    QUrl url;
    QString name;
    bool isDir = false;
};
using Renames = QList<QPair<QUrl, QUrl>>;

// The ending of a file's name with its dot, or nothing.
QString extension(const QString &name);

// The new address of every item, in the order given. visible is the name the
// editor began with, typed what it was changed to, and edited the item it was
// open on. others holds the names in the same folders that stay as they are;
// their numbers are passed over. Items whose name does not change are left out.
Renames plan(const QList<Item> &items, const QUrl &edited, const QString &visible, const QString &typed, const QSet<QString> &others);

// The same renames in an order where none lands on a name another item has yet
// to give up. Items that swap names go by way of a name of their own.
Renames ordered(const Renames &renames);

// Disks from Windows and network drives take "A" and "a" for one name.
QString folded(const QString &name);
}
