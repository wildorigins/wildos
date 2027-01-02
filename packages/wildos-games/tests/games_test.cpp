#include "artcolour.h"
#include "enginewords.h"
#include "input/ControllerInput.h"
#include "gameoptions.h"
#include "gameshelves.h"
#include "library/GameRoles.h"
#include "library/GameStopService.h"
#include "library/ManualGameModel.h"
#include "library/SteamArtwork.h"
#include "library/UnifiedGameModel.h"
#include "sources/steam/SteamLicences.h"
#include "tracking/LauncherInstalls.h"
#include "tracking/ProcFs.h"
#include "logoart.h"
#include "openingplan.h"
#include "launcherquiet.h"
#include "steamwatch.h"
#include "storetext.h"

#include <QDirIterator>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPainter>
#include <QRegularExpression>
#include <QScopeGuard>
#include <QSignalSpy>
#include <QStandardItemModel>
#include <QTemporaryDir>
#include <QTest>
#include <QtEndian>

#include <SDL3/SDL.h>

class GamesTests final : public QObject {
    Q_OBJECT

private:
    static QStandardItem *game(const QString &title, const QString &id, bool installed, qint64 played, bool favourite)
    {
        auto *item = new QStandardItem(title);
        item->setData(title, GameRoles::Title);
        item->setData(id, GameRoles::AppId);
        item->setData(QStringLiteral("Steam"), GameRoles::Source);
        item->setData(QString(), GameRoles::Runner);
        item->setData(installed, GameRoles::Installed);
        item->setData(played, GameRoles::LastPlayed);
        item->setData(favourite, GameRoles::Favorite);
        return item;
    }

    static QByteArray number(quint32 value)
    {
        QByteArray bytes(4, 0);
        qToLittleEndian(value, bytes.data());
        return bytes;
    }

    static QByteArray text(const char *value)
    {
        return QByteArray(value) + '\0';
    }

    // An appinfo file as the Steam client writes it, with one game and one tool.
    static QByteArray appInfo()
    {
        const QList<QByteArray> words{"appinfo", "common", "name", "type", "library_assets_full",
                                      "library_hero", "image", "image2x", "english"};
        const auto word = [](char type, quint32 at) { return QByteArray(1, type) + number(at); };
        const QByteArray end(1, 8);
        const QByteArray game = QByteArray(20, 'x') + word(0, 0) + word(0, 1) + word(1, 2) + text("Night Harbour")
            + word(1, 3) + text("Game") + word(0, 4) + word(0, 5) + word(0, 6) + word(1, 8) + text("a/hero.jpg") + end
            + word(0, 7) + word(1, 8) + text("a/hero_2x.jpg") + end + end + end + end + end + end;
        const QByteArray tool = QByteArray(20, 'x') + word(0, 0) + word(0, 1) + word(1, 2) + text("Runtime")
            + word(1, 3) + text("Tool") + end + end + end;
        const auto entry = [](quint32 app, qsizetype offset, qsizetype size) {
            return (number(app) + number(quint32(offset)) + number(quint32(size))).leftJustified(80, '\0');
        };
        const QByteArray entries = entry(700, 0, game.size()) + entry(701, game.size(), tool.size());
        const QByteArray list = words.join('\0') + '\0';
        const QByteArray header = number(0x0756442a) + number(1) + number(0) + number(256) + number(2)
            + number(quint32(entries.size())) + number(quint32(words.size())) + number(quint32(list.size()))
            + number(quint32(game.size() + tool.size()));
        return header.leftJustified(44, '\0') + entries + list + game + tool;
    }

    static QStringList titles(const QVariantList &rows, const QString &key)
    {
        for (const QVariant &row : rows) {
            if (row.toMap().value(QStringLiteral("key")).toString() != key) {
                continue;
            }
            QStringList found;
            const QVariantList games = row.toMap().value(QStringLiteral("games")).toList();
            for (const QVariant &entry : games) {
                found.append(entry.toMap().value(QStringLiteral("title")).toString());
            }
            return found;
        }
        return {};
    }

private Q_SLOTS:
  void steamComesBackOnlyForAnAnswer() {
    using Step = LauncherQuiet::Step;
    // Written with single quotes here, which are double in the log.
    const auto step = [](QByteArray text) {
      text.replace('\'', '"');
      return LauncherQuiet::stepOf(QStringLiteral("[2026-12-26 01:03:27] ") + QString::fromUtf8(text),
                                QStringLiteral("570"));
    };
    const auto action = [&](const QByteArray& text) {
      return step("GameAction [AppID 570, ActionID 1] : LaunchApp " + text);
    };
    QCOMPARE(step("ExecuteSteamURL: 'steam://rungameid/570'"), Step::Working);
    QCOMPARE(action("changed task to ProcessingShaderCache with ''"), Step::Working);
    QCOMPARE(action("waiting for user response to ProcessingShaderCache ''"), Step::Preparing);
    QCOMPARE(action("waiting for user response to CreatingProcess ''"), Step::Working);
    QCOMPARE(action("waiting for user response to ShowInterstitials ''"), Step::Passing);
    QCOMPARE(action("continues with user response 'ShowInterstitials'"), Step::Working);
    QCOMPARE(action("waiting for user response to SynchronizingCloud 'syncfailed'"),
             Step::NeedsAnswer);
    QCOMPARE(action("waiting for user response to ShowEula ''"), Step::NeedsAnswer);
    QCOMPARE(action("waiting for user response to ShowCDKey ''"), Step::NeedsAnswer);
    QCOMPARE(action("changed task to Failed with ''"), Step::Failed);
    QCOMPARE(action("failed with AppError_11 with '/games/one'"), Step::Failed);
    QCOMPARE(action("changed task to Completed with ''"), Step::Started);
    // Another game's, and one whose number only starts the same.
    QCOMPARE(step("GameAction [AppID 5700, ActionID 1] : LaunchApp changed task to Failed with"),
             Step::Unknown);
    QCOMPARE(step("ExecuteSteamURL: 'steam://rungameid/5700'"), Step::Unknown);
  }

    void theWholeOpeningPlaysOncePerSignIn()
    {
        QTemporaryDir folder;
        QVERIFY(OpeningPlan(folder.filePath("games"), "2").first());
        QVERIFY(!OpeningPlan(folder.filePath("games"), "2").first());
        QVERIFY(OpeningPlan(folder.filePath("games"), "3").first());
        QVERIFY(!OpeningPlan(QString(), "4").first());
    }

    void theOpeningIsNotDrawnByTheProcessor()
    {
        QVERIFY(OpeningPlan::isSoftware("llvmpipe (LLVM 19.1.7, 256 bits)"));
        QVERIFY(!OpeningPlan::isSoftware("NVIDIA GeForce RTX 3090/PCIe/SSE2"));
        QVERIFY(!OpeningPlan::isSoftware("Mesa Intel(R) UHD Graphics 620 (KBL GT2)"));
    }

    void aKeyPressedDuringTheOpeningGoesNoFurther()
    {
        OpeningPlan plan({}, {});
        QObject window;
        QSignalSpy pressed(&plan, &OpeningPlan::pressed);
        const auto kept = [&](QEvent::Type type, bool repeat = false) {
            QKeyEvent event(type, Qt::Key_Return, Qt::NoModifier, QString(), repeat);
            return plan.eventFilter(&window, &event);
        };
        QVERIFY(!kept(QEvent::KeyPress));
        QVERIFY(!kept(QEvent::KeyRelease));
        plan.setPlaying(true);
        QVERIFY(kept(QEvent::ShortcutOverride));
        QVERIFY(kept(QEvent::KeyPress));
        QCOMPARE(pressed.count(), 1);
        plan.setPlaying(false);
        // Still held when the opening ends, and then let go.
        QVERIFY(kept(QEvent::KeyPress, true));
        QVERIFY(kept(QEvent::KeyRelease));
        QVERIFY(!kept(QEvent::KeyPress));
    }

    void theStrongestColourWins()
    {
        QImage picture(320, 180, QImage::Format_RGB32);
        picture.fill(QColor(0x20, 0x20, 0x24));
        QPainter painter(&picture);
        painter.fillRect(0, 0, 200, 90, QColor(0xd0, 0x30, 0x28));
        painter.fillRect(280, 0, 20, 20, QColor(0x20, 0x60, 0xe0));
        painter.end();
        const QColor picked = ArtColour::pick(picture);
        QVERIFY2(picked.hslHue() < 20 || picked.hslHue() > 340, qPrintable(picked.name()));
        // Light enough to read as small text on a dark picture.
        QVERIFY(picked.lightnessF() >= 0.6F);
    }

    void aPictureWithNoColourUsesTheStandIn()
    {
        QImage grey(64, 64, QImage::Format_RGB32);
        grey.fill(QColor(0x80, 0x80, 0x80));
        QCOMPARE(ArtColour::pick(grey), ArtColour::standIn());
        QCOMPARE(ArtColour::pick(QImage()), ArtColour::standIn());
    }

    void theStoresReplyIsReadAsPlainText()
    {
        const QByteArray reply = R"({"10":{"success":true,"data":{"short_description":"Dive &amp; <b>dig</b>.",)"
                                 R"("genres":[{"description":"Action"},{"description":"Indie"}]}}})";
        const QVariantMap text = StoreText::parse(reply, QStringLiteral("10"));
        QCOMPARE(text.value(QStringLiteral("text")).toString(), QStringLiteral("Dive & dig."));
        QCOMPARE(text.value(QStringLiteral("genres")).toStringList(), (QStringList{QStringLiteral("Action"), QStringLiteral("Indie")}));
        QVERIFY(StoreText::parse("not json", QStringLiteral("10")).value(QStringLiteral("text")).toString().isEmpty());
        QVERIFY(StoreText::parse(reply, QStringLiteral("11")).value(QStringLiteral("text")).toString().isEmpty());
    }

    void theTaglineIsTheFirstSentence()
    {
        QCOMPARE(GameShelves::firstSentence(QStringLiteral("Mr. Fox finds a lantern in the snow. Then he runs.")),
                 QStringLiteral("Mr. Fox finds a lantern in the snow."));
        QCOMPARE(GameShelves::firstSentence(QStringLiteral("Short one")), QStringLiteral("Short one"));
        QCOMPARE(GameShelves::firstSentence(QStringLiteral("A storm is coming. ") + QStringLiteral("word ").repeated(80)),
                 QStringLiteral("A storm is coming."));
        QCOMPARE(GameShelves::firstSentence(QStringLiteral("long ").repeated(20) + QStringLiteral("road, ") + QStringLiteral("word ").repeated(30)),
                 QStringLiteral("long ").repeated(20) + QStringLiteral("road") + QChar(0x2026));
        const QString cut = GameShelves::firstSentence(QStringLiteral("word ").repeated(80));
        QVERIFY(cut.size() <= 151);
        QVERIFY(cut.endsWith(QChar(0x2026)));
    }

    void protonIsNamedFromItsPrefix()
    {
        QTemporaryDir library;
        const QDir apps(library.filePath(QStringLiteral("steamapps")));
        QVERIFY(apps.mkpath(QStringLiteral("common/Game")));
        QVERIFY(apps.mkpath(QStringLiteral("compatdata/10")));
        const QString install = apps.filePath(QStringLiteral("common/Game"));
        QCOMPARE(GameShelves::protonVersion(install, QStringLiteral("10")), QString());
        const auto write = [&apps](const QByteArray &text) {
            QFile file(apps.filePath(QStringLiteral("compatdata/10/version")));
            return file.open(QIODevice::WriteOnly) && file.write(text) == text.size();
        };
        QVERIFY(write("10.0-203\n"));
        QCOMPARE(GameShelves::protonVersion(install, QStringLiteral("10")), QStringLiteral("Proton 10.0"));
        QVERIFY(write("GE-Proton10-4\n"));
        QCOMPARE(GameShelves::protonVersion(install, QStringLiteral("10")), QStringLiteral("GE-Proton10-4"));
    }

    void theLicenceFileNamesTheAccountsPackages()
    {
        // Two licences, for packages 5 and 300, and the checksum.
        const QByteArray plain = QByteArray::fromHex("0801" "12020805" "120308ac02" "00000000");
        const QByteArray kept = SteamLicences::scramble(plain, 1234567);
        QCOMPARE(SteamLicences::packages(kept, 1234567), (QSet<quint32>{5, 300}));
        QVERIFY(SteamLicences::packages(kept.first(6), 1234567).isEmpty());
    }

    void packagesNameTheirApps()
    {
        const auto package = [](quint32 id, quint32 app) {
            return number(id) + QByteArray(20, 'x') + number(1) + QByteArray(8, 0) + '\0' + text("5") + '\0'
                + text("appids") + '\2' + text("0") + number(app) + QByteArray(3, 8);
        };
        const QByteArray file = number(0x06565528) + number(1) + package(5, 700) + package(6, 900) + number(0xffffffff);
        QCOMPARE(SteamLicences::apps(file, {5}), QSet<quint32>{700});
        QVERIFY(SteamLicences::apps(file.first(40), {5}).isEmpty());
        QVERIFY(SteamLicences::apps("not steam's", {5}).isEmpty());
    }

    void appsAreDescribed()
    {
        const auto found = SteamLicences::describe(appInfo(), {700, 701, 702});
        QCOMPARE(found.size(), 2);
        QCOMPARE(found.value(700).title, QStringLiteral("Night Harbour"));
        QCOMPARE(found.value(700).type, QStringLiteral("game"));
        QCOMPARE(found.value(700).art.hero, QStringLiteral("a/hero_2x.jpg"));
        QCOMPARE(found.value(701).type, QStringLiteral("tool"));
    }

    void aDamagedAppFileIsSurvived()
    {
        const QByteArray whole = appInfo();
        for (qsizetype size = 0; size < whole.size(); ++size) {
            (void)SteamLicences::describe(whole.first(size), {700, 701});
        }
        for (qsizetype at = 0; at < whole.size(); ++at) {
            QByteArray wrong = whole;
            wrong[at] = char(0xff);
            (void)SteamLicences::describe(wrong, {700, 701});
        }
    }

    void cardsComeFromTheStoresReply()
    {
        const QByteArray reply = R"({"response":{"store_items":[
            {"appid":700,"assets":{"asset_url_format":"steam/apps/700/${FILENAME}?t=1","main_capsule":"b/c.jpg","main_capsule_2x":"b/c_2x.jpg"}},
            {"appid":701,"assets":{"asset_url_format":"steam/apps/701/${FILENAME}","main_capsule":"../c.jpg"}},
            {"appid":703,"screenshots":{"all_ages_screenshots":[{"filename":"steam/apps/703/a.jpg?t=2"}],"mature_content_screenshots":[{"filename":"b.jpg"}]}},
            {"appid":704,"content_descriptorids":[2,5],"screenshots":{"mature_content_screenshots":[{"filename":"c.jpg"}]}},
            {"appid":705,"content_descriptorids":[1,5],"screenshots":{"mature_content_screenshots":[{"filename":"d.jpg"}]}},
            {"appid":706,"screenshots":{"mature_content_screenshots":[{"filename":"e.jpg"}]}},
            {"id":702,"success":15}]}})";
        const auto cards = SteamArtwork::parseCards(reply);
        QCOMPARE(cards.size(), 3);
        QCOMPARE(cards.value(QStringLiteral("704")).shots, QStringList{QStringLiteral("c.jpg")});
        QCOMPARE(cards.value(QStringLiteral("703")).shots, QStringList{QStringLiteral("steam/apps/703/a.jpg?t=2")});
        QCOMPARE(cards.value(QStringLiteral("700")).banner.toString(),
                 QStringLiteral("https://shared.steamstatic.com/store_item_assets/steam/apps/700/b/c_2x.jpg?t=1"));
    }

    void aSceneIsUnlikeTheArtwork()
    {
        const auto scene = [](const QColor &sky, const QColor &ground) {
            QImage picture(600, 338, QImage::Format_RGB32);
            picture.fill(sky);
            QPainter painter(&picture);
            painter.fillRect(0, 200, 600, 138, ground);
            painter.end();
            return picture;
        };
        const QImage artwork = scene(QColor(200, 60, 40), QColor(40, 30, 30));
        const QImage meadow = scene(QColor(120, 170, 220), QColor(60, 120, 50));
        const QImage night = scene(QColor(6, 6, 12), QColor(3, 3, 5));
        QVERIFY(SteamArtwork::shotScore(artwork, artwork, 1) < 0);
        QVERIFY(SteamArtwork::shotScore(meadow, artwork, 1) > SteamArtwork::shotScore(night, artwork, 1));
        QVERIFY(SteamArtwork::shotScore(meadow, artwork, 1) > SteamArtwork::shotScore(meadow, artwork, 0));
        QImage film = meadow;
        QPainter painter(&film);
        painter.fillRect(0, 0, 600, 45, Qt::black);
        painter.fillRect(0, 293, 600, 45, Qt::black);
        painter.end();
        QVERIFY(SteamArtwork::shotScore(film, artwork, 1) < 0);
    }

    void aBlackLogoGetsALightCopy()
    {
        QImage logo(200, 100, QImage::Format_ARGB32);
        logo.fill(Qt::transparent);
        QPainter painter(&logo);
        painter.fillRect(0, 0, 200, 60, QColor(0x08, 0x05, 0x02));
        painter.fillRect(0, 60, 200, 30, QColor(0xc8, 0xa0, 0x40));
        painter.end();
        QVERIFY(LogoArt::isDark(logo));
        const QImage light = LogoArt::lightCopy(logo);
        QVERIFY(!LogoArt::isDark(light));
        QVERIFY(light.pixelColor(10, 10).lightness() > 240);
        QCOMPARE(light.pixelColor(10, 70), logo.pixelColor(10, 70));
        QCOMPARE(light.pixelColor(10, 95).alpha(), 0);
    }

    void rowsFollowTheLibrary()
    {
        QStandardItemModel steam;
        steam.appendRow(game(QStringLiteral("Older"), QStringLiteral("1"), true, 100, false));
        steam.appendRow(game(QStringLiteral("Newer"), QStringLiteral("2"), true, 200, false));
        steam.appendRow(game(QStringLiteral("Gone"), QStringLiteral("3"), false, 300, true));
        steam.appendRow(game(QStringLiteral("Unplayed"), QStringLiteral("4"), true, 0, false));
        UnifiedGameModel games;
        games.addSourceModel(&steam);
        StoreText store{QString()};
        GameShelves shelves(&games, QString(), &store);
        QTRY_COMPARE(shelves.gameCount(), 4);
        // A game that is no longer installed cannot be jumped back into.
        QCOMPARE(titles(shelves.rows(), QStringLiteral("recent")), (QStringList{QStringLiteral("Newer"), QStringLiteral("Older")}));
        QCOMPARE(titles(shelves.rows(), QStringLiteral("favourites")), QStringList{QStringLiteral("Gone")});
        QCOMPARE(titles(shelves.rows(), QStringLiteral("source:Steam")).size(), 4);

        QSignalSpy changed(&shelves, &GameShelves::rowsChanged);
        steam.item(1)->setData(50, GameRoles::LastPlayed);
        QTRY_VERIFY(!changed.isEmpty());
        QCOMPARE(titles(shelves.rows(), QStringLiteral("recent")).constFirst(), QStringLiteral("Older"));
    }

    void steamsProcessesSayWhatRuns()
    {
        QTemporaryDir processes;
        const auto process = [&processes](const QString &id, const QByteArrayList &arguments) {
            QVERIFY(QDir(processes.path()).mkpath(id));
            QFile file(processes.filePath(id + QStringLiteral("/cmdline")));
            QVERIFY(file.open(QIODevice::WriteOnly));
            file.write(arguments.join('\0') + '\0');
        };
        process(QStringLiteral("10"), {"/s/reaper", "SteamLaunch", "AppId=700", "--", "/g/run", "Install=1"});
        process(QStringLiteral("11"), {"/s/steam-launch-wrapper", "--", "/s/reaper", "SteamLaunch", "AppId=701", "Install=1", "--", "setup"});
        process(QStringLiteral("12"), {"grep", "SteamLaunch", "AppId=702"});
        process(QStringLiteral("13"), {"/s/reaper", "SteamLaunch", "AppId=x", "--", "run"});
        process(QStringLiteral("14"), {"/s/reaper"});
        const SteamWatch::Games games = SteamWatch::read(processes.path());
        QCOMPARE(games.running, QSet<QString>{QStringLiteral("700")});
        QCOMPARE(games.preparing, QSet<QString>{QStringLiteral("701")});
    }

    void aHiddenGameLeavesTheRowsButCanBeBroughtBack()
    {
        QStandardItemModel steam;
        steam.appendRow(game(QStringLiteral("Shown"), QStringLiteral("1"), true, 100, false));
        steam.appendRow(game(QStringLiteral("Tucked away"), QStringLiteral("2"), true, 200, true));
        steam.item(1)->setData(true, GameRoles::Hidden);
        UnifiedGameModel games;
        games.addSourceModel(&steam);
        StoreText store{QString()};
        GameShelves shelves(&games, QString(), &store);
        QTRY_COMPARE(shelves.gameCount(), 1);
        QCOMPARE(shelves.hiddenCount(), 1);
        QCOMPARE(titles(shelves.rows(), QStringLiteral("source:Steam")), QStringList{QStringLiteral("Shown")});
        const QVariantMap hidden = shelves.game(GameShelves::keyFor(QStringLiteral("Steam"), QString(), QStringLiteral("2")));
        QCOMPARE(hidden.value(QStringLiteral("title")).toString(), QStringLiteral("Tucked away"));
        QVERIFY(hidden.value(QStringLiteral("hidden")).toBool());
        steam.item(1)->setData(false, GameRoles::Hidden);
        QTRY_COMPARE(shelves.hiddenCount(), 0);
        QCOMPARE(shelves.gameCount(), 2);
    }

    // Through SDL itself, with a controller that exists only in this process.
    void everyControllerButtonAsksForSomething()
    {
        ControllerInput input;
        QSignalSpy connected(&input, &ControllerInput::controllerChanged);
        QSignalSpy menu(&input, &ControllerInput::startRequested);
        QSignalSpy fullScreen(&input, &ControllerInput::selectRequested);
        QSignalSpy play(&input, &ControllerInput::acceptRequested);
        input.start();
        SDL_VirtualJoystickDesc pad;
        SDL_INIT_INTERFACE(&pad);
        pad.type = SDL_JOYSTICK_TYPE_GAMEPAD;
        pad.naxes = SDL_GAMEPAD_AXIS_COUNT;
        pad.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
        QTRY_VERIFY(SDL_WasInit(SDL_INIT_GAMEPAD));
        const SDL_JoystickID id = SDL_AttachVirtualJoystick(&pad);
        QVERIFY2(id != 0, SDL_GetError());
        QTRY_VERIFY(input.connected());
        QCOMPARE(input.startGlyph(), QStringLiteral("Start"));
        SDL_Joystick *stick = SDL_OpenJoystick(id);
        QVERIFY(stick);
        for (const int button : {SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_BUTTON_BACK, SDL_GAMEPAD_BUTTON_SOUTH}) {
            QVERIFY(SDL_SetJoystickVirtualButton(stick, button, true));
            QTest::qWait(60);
            QVERIFY(SDL_SetJoystickVirtualButton(stick, button, false));
            QTest::qWait(60);
        }
        QCOMPARE(menu.count(), 1);
        QCOMPARE(fullScreen.count(), 1);
        QCOMPARE(play.count(), 1);
        SDL_CloseJoystick(stick);
        SDL_DetachVirtualJoystick(id);
        QTRY_VERIFY(!input.connected());
    }

    void installedGamesCanBeAdded()
    {
        QTemporaryDir folder;
        const QString applications = folder.filePath(QStringLiteral("applications"));
        QVERIFY(QDir().mkpath(applications));
        const QString flatpak = folder.filePath(QStringLiteral("flatpak"));
        const auto write = [](const QString &path, const QByteArray &text) {
            QFile file(path);
            return file.open(QIODevice::WriteOnly) && file.write(text) == text.size()
                && file.setPermissions(QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner);
        };
        QVERIFY(write(flatpak, "#!/bin/sh\n"));
        const auto entry = [&](const char *name, const QByteArray &exec, const QByteArray &rest) {
            return write(applications + QLatin1Char('/') + QLatin1String(name),
                         "[Desktop Entry]\nType=Application\nExec=" + exec + "\n" + rest);
        };
        const QByteArray run = flatpak.toUtf8() + " run --branch=stable --arch=x86_64 --command=game --file-forwarding ";
        QVERIFY(entry("net.game.Kart.desktop", run + "net.game.Kart @@u %U @@", "Name=Kart\nIcon=net.game.Kart\nCategories=Game;\n"));
        QVERIFY(entry("org.game.Chess.desktop", run + "org.game.Chess", "Name=Chess\nCategories=Game;BoardGame;\n"));
        QVERIFY(entry("org.app.Editor.desktop", run + "org.app.Editor", "Name=Editor\nCategories=Office;\n"));
        QVERIFY(entry("org.emu.Box.desktop", run + "org.emu.Box", "Name=Box\nCategories=Game;Emulator;\n"));
        QVERIFY(entry("com.valvesoftware.Steam.desktop", run + "com.valvesoftware.Steam", "Name=Steam\nCategories=Game;\n"));
        QVERIFY(entry("hidden.desktop", run + "org.game.Hidden", "Name=Hidden\nNoDisplay=true\nCategories=Game;\n"));
        const QByteArray home = qgetenv("XDG_DATA_HOME"), dirs = qgetenv("XDG_DATA_DIRS"), person = qgetenv("HOME");
        const auto restore = qScopeGuard([&] {
            home.isNull() ? qunsetenv("XDG_DATA_HOME") : qputenv("XDG_DATA_HOME", home);
            dirs.isNull() ? qunsetenv("XDG_DATA_DIRS") : qputenv("XDG_DATA_DIRS", dirs);
            qputenv("HOME", person);
        });
        qputenv("HOME", folder.path().toUtf8());
        qputenv("XDG_DATA_HOME", folder.path().toUtf8());
        qputenv("XDG_DATA_DIRS", folder.path().toUtf8());

        ManualGameModel manual(folder.filePath(QStringLiteral("library.sqlite3")));
        const auto titles = [&] {
            QStringList names;
            for (const QVariant &game : manual.installedGames()) {
                names.append(game.toMap().value(QStringLiteral("title")).toString());
            }
            return names;
        };
        QCOMPARE(titles(), (QStringList{QStringLiteral("Chess"), QStringLiteral("Kart")}));

        const QString id = manual.saveEntry(manual.installedGames().at(1).toMap());
        QVERIFY2(!id.isEmpty(), qPrintable(manual.lastError()));
        QCOMPARE(titles(), QStringList{QStringLiteral("Chess")});

        // Play, Stop and the time played all know it by its Flatpak name.
        const QVariantMap game{{QStringLiteral("source"), QStringLiteral("Manual")},
                               {QStringLiteral("launchTarget"), manual.index(0).data(GameRoles::LaunchTarget)}};
        QCOMPARE(GameStopService::identityFor(game).flatpakAppId, QStringLiteral("net.game.Kart"));
        QVERIFY(GameStopService::identityFor(game).flatpak);
        const QVariantMap saved = manual.get(id);
        LauncherInstalls::Record record;
        record.source = QStringLiteral("Manual");
        record.sessionKey = id;
        record.installPath = saved.value(QStringLiteral("directory")).toString();
        record.executablePath = saved.value(QStringLiteral("executable")).toString();
        record.launchArguments = saved.value(QStringLiteral("arguments")).toStringList();
        ProcessSnapshot process;
        process.pid = 7001;
        process.procStart = 100;
        process.comm = QStringLiteral("game");
        process.exePath = QStringLiteral("/app/bin/game");
        process.flatpakAppId = QStringLiteral("net.game.Kart");
        QCOMPARE(LauncherInstalls::matchProcesses({process}, {record}).size(), 1);
        ProcessSnapshot other = process;
        other.pid = 7002;
        other.flatpakAppId = QStringLiteral("org.game.Chess");
        const GameStop::Plan plan = GameStop::plan(GameStopService::identityFor(game), {process, other}, {}, {});
        QCOMPARE(plan.targets.size(), 1);
        QCOMPARE(plan.targets.first().kind, GameStop::TargetKind::FlatpakApp);
        QCOMPARE(plan.targets.first().appId, QStringLiteral("net.game.Kart"));
        process.flatpakAppId = QStringLiteral("org.game.Chess");
        QVERIFY(LauncherInstalls::matchProcesses({process}, {record}).isEmpty());
    }

    void theEngineStillSaysWhatIsTranslated()
    {
        QByteArray source;
        QDirIterator files(QStringLiteral(GAMES_SOURCE_DIR "/engine/src"), {QStringLiteral("*.cpp")}, QDir::Files,
                           QDirIterator::Subdirectories);
        while (files.hasNext()) {
            QFile file(files.next());
            QVERIFY(file.open(QIODevice::ReadOnly));
            source += file.readAll();
        }
        source.replace(QByteArray("\r"), QByteArray());
        const QString joined = QString::fromUtf8(source).replace(QRegularExpression(QStringLiteral("\"\\s*\"")), QString());
        for (const char *words : engineWords) {
            QVERIFY2(joined.contains(QLatin1Char('"') + QString::fromUtf8(words) + QLatin1Char('"')), words);
        }
    }

    void gameOptionsAreReadAndSaved()
    {
        QTemporaryDir folder;
        const QString tool = folder.filePath(QStringLiteral("tool"));
        QFile file(tool);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("#!/bin/sh\n"
                   "[ \"$2\" = 99 ] && exit 3\n"
                   "if [ \"$1\" = game ]; then echo '{\"supported\": true, \"steamRunning\": true, \"options\": \"-a\"}'\n"
                   "else cat > \"$0.$2\"; fi\n");
        file.close();
        file.setPermissions(QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner);

        GameOptions options(tool);
        QVERIFY(options.available());
        QSignalSpy changed(&options, &GameOptions::currentChanged);
        QSignalSpy saved(&options, &GameOptions::saved);
        QSignalSpy failed(&options, &GameOptions::failed);
        options.read(QStringLiteral("620"));
        QTRY_COMPARE(changed.count(), 2);
        QCOMPARE(options.current().value(QStringLiteral("options")).toString(), QStringLiteral("-a"));
        options.save(QStringLiteral("620"), QStringLiteral("proton_9"), QStringLiteral("-b \"c d\""), QString());
        QTRY_COMPARE(saved.count(), 1);
        QFile written(tool + QStringLiteral(".620"));
        QVERIFY(written.open(QIODevice::ReadOnly));
        QCOMPARE(QJsonDocument::fromJson(written.readAll()).object().value(QStringLiteral("options")).toString(),
                 QStringLiteral("-b \"c d\""));
        options.save(QStringLiteral("99"), QString(), QString(), QString());
        QTRY_COMPARE(failed.count(), 1);
        options.read(QStringLiteral("99"));
        QTRY_VERIFY(!options.busy());
        QCOMPARE(options.current().value(QStringLiteral("supported")).toBool(), false);

        GameOptions missing(folder.filePath(QStringLiteral("none")));
        QVERIFY(!missing.available());
    }

    // Titles and descriptions come from shops and files, so none may be read as markup.
    void allTextIsPlain()
    {
        QDirIterator files(QStringLiteral(GAMES_SOURCE_DIR "/app/qml"), {QStringLiteral("*.qml")});
        const QRegularExpression raw(QStringLiteral("^\\s*Text \\{"), QRegularExpression::MultilineOption);
        int looked = 0;
        while (files.hasNext()) {
            QFile file(files.next());
            QVERIFY(file.open(QIODevice::ReadOnly));
            const QString source = QString::fromUtf8(file.readAll());
            QVERIFY2(!source.contains(raw) || source.contains(QLatin1String("textFormat: Text.PlainText")),
                     qPrintable(file.fileName()));
            ++looked;
        }
        QVERIFY(looked > 15);
    }
};

QTEST_MAIN(GamesTests)
#include "games_test.moc"
