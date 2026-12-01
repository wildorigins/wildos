#include "keyboardname.h"

#include <KConfig>
#include <KConfigGroup>

#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>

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
    const QString name = method == QLatin1String("telex") ? tr("Vietnamese (Telex)")
        : method == QLatin1String("vni")                  ? tr("Vietnamese (VNI)")
                                                          : longName(index);
    if (name != m_name) {
        m_name = name;
        Q_EMIT nameChanged();
    }
}
