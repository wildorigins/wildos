#pragma once

#include <QString>
#include <QVariantList>

#include <functional>

class QObject;

// Flatpak apps with an update, from every source of this person's own
// installation and the one for everyone, as the Store lists them. The
// taskbar's Updates icon counts them the same way (update-status).
namespace FlatpakUpdates
{
struct Installation {
    // flatpak's option for it: --user or --system.
    QString option;
    QString folder;
};

// The installations something was ever installed in.
QList<Installation> installations();

// {id, name, user, system, size}: an app with an update, by its own name,
// which installations it has one in, and the bytes of its new version, 0 when
// not known. fetch asks each source for its newest
// list, as the Store does when it opens; otherwise what Flatpak fetched
// last is read, which costs no download, unless it is behind (six hours
// old, or older than the last change to the apps installed). ok is false
// when an installation could not be read, and apps is then empty.
void list(QObject *context, bool fetch, const std::function<void(bool ok, const QVariantList &apps)> &done);
}
