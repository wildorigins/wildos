#include <KConfigGroup>
#include <KSharedConfig>

#include <QColor>
#include <QMetaProperty>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QStandardPaths>
#include <QTest>

#include <memory>

// Every glass colour in Style is solid while Transparency effects are off,
// and glass again the moment they are turned on (#456).
class TransparencyTest : public QObject
{
    Q_OBJECT

private:
    // As Settings writes it.
    static void setTransparency(bool on)
    {
        auto config = KSharedConfig::openConfig(QStringLiteral("kwinrc"));
        config->group(QStringLiteral("Plugins")).writeEntry("blurEnabled", on, KConfig::Notify);
        config->sync();
    }

    static void setTaskbar(const char *key, const QVariant &value)
    {
        auto config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
        config->group(QStringLiteral("Taskbar")).writeEntry(key, value, KConfig::Notify);
        config->sync();
    }

    static QStringList seeThrough(const QObject *style)
    {
        QStringList names;
        const QMetaObject *meta = style->metaObject();
        for (int i = 0; i < meta->propertyCount(); ++i) {
            const QMetaProperty property = meta->property(i);
            const QString name = QString::fromLatin1(property.name());
            if ((name.startsWith(QLatin1String("glass")) || name == QLatin1String("taskbarDocked") || name == QLatin1String("taskbarFloating"))
                && name != QLatin1String("glassTint") && name != QLatin1String("glassReference")
                && property.metaType() == QMetaType::fromType<QColor>() && property.read(style).value<QColor>().alphaF() < 1) {
                names << name;
            }
        }
        return names;
    }

private Q_SLOTS:
    void glassFollowsTheSwitch_data()
    {
        QTest::addColumn<QString>("scheme");
        QTest::newRow("dark") << QStringLiteral("dark");
        QTest::newRow("light") << QStringLiteral("light");
    }

    void glassFollowsTheSwitch()
    {
        QFETCH(QString, scheme);
        QStandardPaths::setTestModeEnabled(true);
        setTransparency(false);

        QQmlEngine engine;
        engine.addImportPath(QStringLiteral(WILDOS_UI_QML_DIR));
        QQmlComponent component(&engine);
        component.setData("import QtQml\nimport WildOS.UI\nQtObject { property QtObject style: Style; property QtObject theme: Theme }", QUrl());
        std::unique_ptr<QObject> root(component.create());
        QVERIFY2(root, qPrintable(component.errorString()));
        root->property("theme").value<QObject *>()->setProperty("appScheme", scheme);
        const QObject *style = root->property("style").value<QObject *>();
        QVERIFY(style);

        QCOMPARE(seeThrough(style), QStringList());
        setTransparency(true);
        QTRY_VERIFY(seeThrough(style).contains(QLatin1String("glassMenu")));
        QVERIFY(seeThrough(style).size() > 10);
        setTransparency(false);
        QTRY_COMPARE(seeThrough(style), QStringList());
    }

    // Off, the taskbar is solid until it is given a transparency of its own,
    // and nothing else follows it.
    void taskbarOnItsOwn()
    {
        QStandardPaths::setTestModeEnabled(true);
        setTaskbar("Transparency", 80);
        setTransparency(false);

        QQmlEngine engine;
        engine.addImportPath(QStringLiteral(WILDOS_UI_QML_DIR));
        QQmlComponent component(&engine);
        component.setData("import QtQml\nimport WildOS.UI\nQtObject { property QtObject style: Style; property QtObject theme: Theme }", QUrl());
        std::unique_ptr<QObject> root(component.create());
        QVERIFY2(root, qPrintable(component.errorString()));
        const QObject *style = root->property("style").value<QObject *>();
        QCOMPARE(seeThrough(style), QStringList());

        setTaskbar("TransparencyPlain", 60);
        const QStringList bar{QStringLiteral("taskbarDocked"), QStringLiteral("taskbarFloating")};
        QTRY_COMPARE(seeThrough(style), bar);
        KSharedConfig::openConfig(QStringLiteral("wildosrc"))->deleteGroup(QStringLiteral("Taskbar"));
        KSharedConfig::openConfig(QStringLiteral("wildosrc"))->sync();
    }

    // Without a background what is on the bar follows the wallpaper; with
    // one, the scheme.
    void inkOnTheBar()
    {
        QStandardPaths::setTestModeEnabled(true);
        setTaskbar("Background", true);

        QQmlEngine engine;
        engine.addImportPath(QStringLiteral(WILDOS_UI_QML_DIR));
        QQmlComponent component(&engine);
        component.setData("import QtQml\nimport WildOS.UI\nQtObject { property QtObject style: Style; property QtObject bar: BarStyle; property QtObject theme: Theme }", QUrl());
        std::unique_ptr<QObject> root(component.create());
        QVERIFY2(root, qPrintable(component.errorString()));
        QObject *theme = root->property("theme").value<QObject *>();
        const QObject *style = root->property("style").value<QObject *>();
        const QObject *bar = root->property("bar").value<QObject *>();
        QVERIFY(theme && style && bar);
        theme->setProperty("appScheme", QStringLiteral("dark"));

        theme->setProperty("taskbarOnPale", true);
        const QMetaObject *meta = style->metaObject();
        for (int i = 0; i < meta->propertyCount(); ++i) {
            if (meta->property(i).metaType() == QMetaType::fromType<QColor>()) {
                const char *name = meta->property(i).name();
                QVERIFY2(style->property(name) == bar->property(name), name);
            }
        }

        setTaskbar("Background", false);
        QTRY_VERIFY(bar->property("bare").toBool());
        QCOMPARE(bar->property("dark").toBool(), false);
        QVERIFY(bar->property("ink").value<QColor>().lightnessF() < 0.2);
        QVERIFY(style->property("ink").value<QColor>().lightnessF() > 0.9);
        theme->setProperty("taskbarOnPale", false);
        QVERIFY(bar->property("ink").value<QColor>().lightnessF() > 0.9);
        theme->setProperty("appScheme", QStringLiteral("light"));
        QCOMPARE(bar->property("dark").toBool(), true);
        setTaskbar("Background", true);
        QTRY_COMPARE(bar->property("dark").toBool(), false);
    }
};

QTEST_MAIN(TransparencyTest)
#include "transparency_test.moc"
