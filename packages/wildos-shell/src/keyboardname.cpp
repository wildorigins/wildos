#include "keyboardname.h"

#include <KConfig>
#include <KConfigGroup>

#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QHash>

namespace
{
const QString service = QStringLiteral("org.kde.keyboard");
const QString path = QStringLiteral("/Layouts");
const QString interface = QStringLiteral("org.kde.KeyboardLayouts");

QDBusMessage ask(const QString &method)
{
    return QDBusConnection::sessionBus().call(QDBusMessage::createMethodCall(service, path, interface, method), QDBus::Block, 500);
}

// KWin's own long name for the layout at index, from getLayoutsList's
// (short name, display name, long name) triples.
QString longName(uint index)
{
    const QDBusMessage reply = ask(QStringLiteral("getLayoutsList"));
    if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty()) {
        return {};
    }
    const QDBusArgument list = reply.arguments().constFirst().value<QDBusArgument>();
    list.beginArray();
    for (uint i = 0; !list.atEnd(); ++i) {
        QString shortName, displayName, name;
        list.beginStructure();
        list >> shortName >> displayName >> name;
        list.endStructure();
        if (i == index) {
            return name;
        }
    }
    return {};
}
}

KeyboardName::KeyboardName(QObject *parent)
    : QObject(parent)
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.connect(service, path, interface, QStringLiteral("layoutChanged"), this, SLOT(update()));
    bus.connect(service, path, interface, QStringLiteral("layoutListChanged"), this, SLOT(update()));
    update();
}

void KeyboardName::update()
{
    const QDBusMessage reply = ask(QStringLiteral("getLayout"));
    if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty()) {
        return;
    }
    const uint index = reply.arguments().constFirst().toUInt();
    // Read afresh each time: Settings changes the list while this runs.
    const KConfig kxkbrc(QStringLiteral("kxkbrc"), KConfig::NoGlobals);
    const QStringList methods = kxkbrc.group(QStringLiteral("Layout")).readEntry("WildOSInputMethods", QString()).split(QLatin1Char(','));
    const QString method = index < uint(methods.size()) ? methods.at(index) : QString();
    // The same names as Settings' Typing methods page (keyboard.cpp).
    static const QHash<QString, const char *> names = {
        {QStringLiteral("telex"), QT_TR_NOOP("Vietnamese (Telex)")},
        {QStringLiteral("vni"), QT_TR_NOOP("Vietnamese (VNI)")},
        {QStringLiteral("pinyin"), QT_TR_NOOP("Chinese (Simplified, Pinyin)")},
        {QStringLiteral("zhuyin"), QT_TR_NOOP("Chinese (Traditional, Zhuyin)")},
        {QStringLiteral("japanese"), QT_TR_NOOP("Japanese")},
        {QStringLiteral("korean"), QT_TR_NOOP("Korean")},
        {QStringLiteral("bangla-avro"), QT_TR_NOOP("Bangla (Avro Phonetic)")},
        {QStringLiteral("hindi"), QT_TR_NOOP("Hindi (phonetic)")},
        {QStringLiteral("marathi"), QT_TR_NOOP("Marathi (phonetic)")},
        {QStringLiteral("tamil"), QT_TR_NOOP("Tamil (phonetic)")},
        {QStringLiteral("telugu"), QT_TR_NOOP("Telugu (phonetic)")},
    };
    const auto known = names.constFind(method.trimmed());
    const QString name = known != names.cend() ? tr(known.value()) : longName(index);
    if (name != m_name) {
        m_name = name;
        Q_EMIT nameChanged();
    }
}
