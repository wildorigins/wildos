// Loads the translations every Wild OS package installs into
// /usr/share/wildos/translations as <package>_<language>.qm, for the
// language chosen in Settings. Every Wild OS app, the taskbar and Start
// import WildOS.UI, so loading them here covers all of them without each
// app's main() having to do it.

#include "translations.h"

#include <KConfigGroup>
#include <KSharedConfig>

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLocale>
#include <QRegularExpression>
#include <QSet>
#include <QTranslator>

namespace {

constexpr auto kDir = "/usr/share/wildos/translations";

QList<QTranslator *> &loaded()
{
    static QList<QTranslator *> list;
    return list;
}

// The apps are written in British English. American has a file with just the
// words that are spelt differently (tools/american.py), and the rest of
// English needs none.
bool asWritten(const QString &language)
{
    return language.startsWith(QLatin1String("en")) && language != QLatin1String("en_US");
}

// Qt lists pt-Latn-BR ahead of pt-BR since 6.12, and shortening that one
// found European Portuguese first. No file is named after a script.
QStringList withoutScripts(QStringList languages)
{
    static const QRegularExpression script(QStringLiteral("_[A-Z][a-z]{3}(?=_)"));
    for (QString &language : languages)
        language.replace(QLatin1Char('-'), QLatin1Char('_')).remove(script);
    languages.removeDuplicates();
    return languages;
}

void install(QCoreApplication *app, const QStringList &listed)
{
    const QStringList languages = withoutScripts(listed);
    for (QTranslator *translator : std::as_const(loaded())) {
        QCoreApplication::removeTranslator(translator);
        delete translator;
    }
    loaded().clear();
    if (languages.isEmpty() || asWritten(languages.first()) || languages.first() == QLatin1String("C"))
        return;

    const QString dir = QString::fromLatin1(kDir);
    QSet<QString> packages;
    const auto files = QDir(dir).entryList({QStringLiteral("*.qm")}, QDir::Files);
    for (const QString &file : files) {
        const int cut = file.indexOf(QLatin1Char('_'));
        if (cut > 0)
            packages.insert(file.left(cut));
    }
    // Qt asks the last one installed first, and two packages with a file of the
    // same name share its words: "Play" in Videos came out as Games has it.
    // So a program's own come last, after the ones for the shared parts.
    QStringList order(packages.cbegin(), packages.cend());
    order.sort();
    // Start and the taskbar, which run in Plasma's process, are wildos-branding's.
    const QString program = QFileInfo(QCoreApplication::applicationFilePath()).fileName();
    for (const QString &last : {QStringLiteral("wildos-ui"), program == QLatin1String("plasmashell") ? QStringLiteral("wildos-branding") : program}) {
        if (order.removeAll(last) > 0) {
            order.append(last);
        }
    }
    for (const QString &package : std::as_const(order)) {
        // Tries fr_CA, then fr, in the order the languages are listed. The
        // apps are written in English, so one listed there ends the search.
        for (const QString &language : languages) {
            if (asWritten(language))
                break;
            QString file;
            for (QString code = language; file.isEmpty() && !code.isEmpty(); code.truncate(qMax(0, code.lastIndexOf(QLatin1Char('_'))))) {
                const QString path = dir + QLatin1Char('/') + package + QLatin1Char('_') + code + QStringLiteral(".qm");
                if (QFile::exists(path))
                    file = path;
            }
            if (file.isEmpty()) {
                if (language == QLatin1String("en_US"))
                    break;
                continue;
            }
            auto *translator = new QTranslator(app);
            if (translator->load(file) && QCoreApplication::installTranslator(translator))
                loaded().append(translator);
            else
                delete translator;
            break;
        }
    }
}

void loadWildOSTranslations()
{
    auto *app = QCoreApplication::instance();
    if (!app || app->property("wildosTranslationsLoaded").toBool())
        return;
    app->setProperty("wildosTranslationsLoaded", true);

    // The display language (LANGUAGE, from Settings) can differ from the
    // regional format (LANG), so this goes by uiLanguages, not language().
    install(app, QLocale().uiLanguages());
}

}

Translations::Translations(QObject *parent)
    : QObject(parent)
{
}

void Translations::useAccount(const QString &user)
{
    auto config = KSharedConfig::openConfig(QStringLiteral("wildosrc"), KConfig::NoGlobals);
    config->reparseConfiguration();
    const QString chosen = user.isEmpty() ? QString() : KConfigGroup(config, QStringLiteral("Languages")).readEntry(user, QString());
    if (chosen == m_shown)
        return;
    m_shown = chosen;
    install(QCoreApplication::instance(), chosen.isEmpty() ? QLocale::system().uiLanguages() : chosen.split(QLatin1Char(':'), Qt::SkipEmptyParts));
    if (QQmlEngine *engine = qmlEngine(this))
        engine->retranslate();
}

// Runs when the plugin is loaded, which is after the application object
// exists and before any of the app's QML is created.
Q_COREAPP_STARTUP_FUNCTION(loadWildOSTranslations)
