#include "themefile.h"

#include <KZip>

#include <QJsonDocument>
#include <QTemporaryDir>
#include <QTest>

using namespace ThemeFile;

class ThemeFileTest : public QObject
{
    Q_OBJECT

    QTemporaryDir m_dir;

    QString zip(const QByteArray &json, const QByteArray &picture = {})
    {
        static int n = 0;
        const QString path = m_dir.filePath(QStringLiteral("t%1.wildostheme").arg(++n));
        KZip out(path);
        out.open(QIODevice::WriteOnly);
        out.writeFile(QStringLiteral("theme.json"), json);
        out.writeFile(QStringLiteral("../../escape.json"), "{}");
        if (!picture.isEmpty()) {
            out.writeFile(QStringLiteral("wallpaper.jpg"), picture);
        }
        out.close();
        return path;
    }

private Q_SLOTS:
    void comesBackTheSame()
    {
        Shared a;
        a.choices.name = QStringLiteral("Sea & sand <b>");
        a.choices.base = QStringLiteral("estuary");
        a.choices.light = true;
        a.choices.shell = QStringLiteral("dark");
        a.choices.accent = QColor(0x12, 0x34, 0x56);
        a.choices.taskbarBackground = false;
        a.choices.taskbarTransparency = 35;
        a.choices.transparency = false;
        a.choices.underglow = true;
        a.choices.underglowColour = QStringLiteral("custom");
        a.choices.underglowCustom = QColor(0xff, 0x2d, 0x95);
        a.choices.underglowEffect = QStringLiteral("breathing");
        a.wallpaper = QImage(5000, 2500, QImage::Format_ARGB32);
        a.wallpaper.fill(QColor(200, 30, 30));
        a.wallpaper.setText(QStringLiteral("GPSLatitude"), QStringLiteral("51.5"));
        const QString path = m_dir.filePath(QStringLiteral("same.wildostheme"));
        QVERIFY(write(path, a));

        Shared b;
        QVERIFY(read(path, &b));
        QCOMPARE(toJson(b.choices), toJson(a.choices));
        QCOMPARE(b.wallpaper.size(), QSize(3840, 1920));
        QVERIFY(qAbs(qRed(b.wallpaper.pixel(100, 100)) - 200) < 4);
        QVERIFY(b.wallpaper.textKeys().isEmpty());
    }

    void refusesWhatIsNotATheme()
    {
        Shared t;
        QVERIFY(!read(m_dir.filePath(QStringLiteral("missing")), &t));
        QFile text(m_dir.filePath(QStringLiteral("text.wildostheme")));
        QVERIFY(text.open(QIODevice::WriteOnly));
        text.write("hello");
        text.close();
        QVERIFY(!read(text.fileName(), &t));
        QVERIFY(!read(zip("[1]"), &t));
        QVERIFY(!read(zip("{\"name\":\"No accent\"}"), &t));
        QVERIFY(!read(zip("{\"accent\":\"#112233\"}"), &t));
        QVERIFY(!read(zip("{\"name\":\"Big\",\"accent\":\"#112233\",\"x\":\"" + QByteArray(100000, 'a') + "\"}"), &t));
    }

    void keepsOnlyWhatIsAllowed()
    {
        Shared t;
        QVERIFY(read(zip("{\"name\":\"  A\\n\\u202eb  \",\"accent\":\"#112233\",\"base\":\"../../etc\",\"wallpaper\":\"WildOS/../../x\","
                         "\"taskbarTransparency\":900,\"taskbarMode\":\"pink\",\"desktopTheme\":\"evil\",\"wallpaperPlugin\":\"evil\","
                         "\"underglow\":{\"on\":true,\"colour\":\"rgb\",\"effect\":\"steady\",\"custom\":\"red; rm\"}}",
                         "not a picture"),
                     &t));
        QCOMPARE(t.choices.name, QStringLiteral("A b"));
        QCOMPARE(t.choices.base, QStringLiteral("dawn"));
        QVERIFY(t.choices.wallpaperName.isEmpty());
        QCOMPARE(t.choices.taskbarTransparency, 100);
        QVERIFY(t.choices.shell.isEmpty());
        QCOMPARE(t.choices.underglowEffect, QStringLiteral("flowing"));
        QVERIFY(!t.choices.underglowCustom.isValid());
        QVERIFY(t.wallpaper.isNull());
        const QByteArray all = QJsonDocument(full(QStringLiteral("mine-00000001"), t.choices, {}, QStringLiteral("/w"))).toJson();
        QVERIFY(!all.contains("evil"));
    }

    void takesTheGlassOnlyInItsOwnMode()
    {
        const QJsonObject base = QJsonDocument::fromJson("{\"mode\":\"dark\",\"glass\":\"#111111\",\"desktopTheme\":\"wildos\",\"textOnAccent\":\"#000001\","
                                                         "\"accent\":{\"name\":\"Glacier\",\"colour\":\"#8fb4ff\"},\"wallpaper\":\"/a\",\"wallpaperPlugin\":\"p\"}")
                                     .object();
        Choices c;
        c.name = QStringLiteral("x");
        c.accent = QColor(0x8f, 0xb4, 0xff);
        QJsonObject o = full(QStringLiteral("i"), c, base, QStringLiteral("/a"));
        QVERIFY(o.contains(QLatin1String("glass")) && o.contains(QLatin1String("textOnAccent")) && o.contains(QLatin1String("wallpaperPlugin")));
        c.light = true;
        c.accent = QColor(Qt::red);
        o = full(QStringLiteral("i"), c, base, QStringLiteral("/b"));
        QVERIFY(!o.contains(QLatin1String("glass")) && !o.contains(QLatin1String("textOnAccent")) && !o.contains(QLatin1String("wallpaperPlugin")));
    }

    void inkCanBeRead()
    {
        QVERIFY(inkOn(Qt::white).lightnessF() < 0.3);
        QVERIFY(inkOn(QColor(0x10, 0x20, 0x60)).lightnessF() > 0.9);
    }
};

QTEST_GUILESS_MAIN(ThemeFileTest)
#include "themefile_test.moc"
