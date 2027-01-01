// Checks that a picture taken out of a note goes to the bin once the note is
// left, and that nothing else does. Runs in a home folder of its own.

#include "notedocument.h"
#include "notefile.h"
#include "notestore.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>

#include <cstdio>

namespace
{
int failures = 0;

void check(bool ok, const char *what)
{
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    failures += ok ? 0 : 1;
}

void write(const QString &path, const QByteArray &bytes)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size()) {
        qFatal("could not write %s", qPrintable(path));
    }
}
}

int main(int argc, char **argv)
{
    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_DATA_HOME", (home.path() + QStringLiteral("/data")).toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + QStringLiteral("/config")).toUtf8());
    // Qt finds no bin without it.
    QDir().mkpath(home.path() + QStringLiteral("/data"));
    QApplication app(argc, argv);

    check(NoteFile::pictures(QStringLiteral("a ![x](Images/One%20two.png) ![](<Images/b.png>) ![](https://e.com/Images/c.png) ![](Images/../d.png) [l](Images/e.png)"))
              == QStringList({QStringLiteral("One two.png"), QStringLiteral("b.png")}),
          "finds the pictures Notes keeps, and only those");

    const QString dir = home.path() + QStringLiteral("/Notes/Book");
    QDir().mkpath(dir + QStringLiteral("/Images"));
    const auto picture = [&dir](const char *name) { return dir + QStringLiteral("/Images/") + QString::fromUtf8(name); };
    for (const char *name : {"gone.png", "kept.png", "shared one.png", "stranger.png"}) {
        write(picture(name), "picture");
    }
    write(dir + QStringLiteral("/Other.md"), "# Other\n\n![](Images/shared%20one.png)\n");
    const QString note = dir + QStringLiteral("/Note.md");
    write(note, "# Note\n\n![](Images/gone.png)\n![](Images/kept.png)\n![](Images/shared%20one.png)\n");

    NoteDocument document;
    check(document.load(note), "opens");
    document.setBody(QStringLiteral("![](Images/kept.png)\n"));
    document.save();
    check(QFile::exists(picture("gone.png")), "stays while the note is open, for Undo");
    document.close();
    check(!QFile::exists(picture("gone.png")), "goes once the note is left");
    check(QFile::exists(home.path() + QStringLiteral("/data/Trash/files/gone.png")), "into the bin");
    check(QFile::exists(picture("kept.png")), "one still in the note stays");
    check(QFile::exists(picture("shared one.png")), "one in another note stays");
    check(QFile::exists(picture("stranger.png")), "one the note never had stays");

    document.load(note);
    document.setBody(QString());
    document.save();
    document.setBody(QStringLiteral("![](Images/kept.png)\n"));
    document.close();
    check(QFile::exists(picture("kept.png")), "one taken out and put back stays");

    std::printf("%d failed\n", failures);
    return failures ? 1 : 0;
}
