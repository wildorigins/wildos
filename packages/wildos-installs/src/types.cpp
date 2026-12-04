#include "types.h"

#include <QDBusMetaType>

QDBusArgument &operator<<(QDBusArgument &arg, const Stage &stage)
{
    arg.beginStructure();
    arg << stage.title << stage.state;
    arg.endStructure();
    return arg;
}

const QDBusArgument &operator>>(const QDBusArgument &arg, Stage &stage)
{
    arg.beginStructure();
    arg >> stage.title >> stage.state;
    arg.endStructure();
    return arg;
}

void registerTypes()
{
    qDBusRegisterMetaType<Stage>();
    qDBusRegisterMetaType<Stages>();
    qDBusRegisterMetaType<JobMap>();
}

namespace
{
// What each property must be; anything else is dropped rather than
// published in a type the desktop does not expect.
const QMap<QString, QMetaType::Type> &known()
{
    static const QMap<QString, QMetaType::Type> types = {
        {QStringLiteral("app"), QMetaType::QString},
        {QStringLiteral("icon"), QMetaType::QString},
        {QStringLiteral("desktopId"), QMetaType::QString},
        {QStringLiteral("owner"), QMetaType::UInt},
        {QStringLiteral("state"), QMetaType::QString},
        {QStringLiteral("progress"), QMetaType::Double},
        {QStringLiteral("left"), QMetaType::QString},
        {QStringLiteral("right"), QMetaType::QString},
        {QStringLiteral("note"), QMetaType::QString},
        {QStringLiteral("stageHint"), QMetaType::QString},
        {QStringLiteral("retryable"), QMetaType::Bool},
        {QStringLiteral("source"), QMetaType::QString},
        {QStringLiteral("queuedBehind"), QMetaType::QString},
        // Raw figures behind left and right, for a desktop that would
        // rather word them itself in the person's language.
        {QStringLiteral("step"), QMetaType::UInt},
        {QStringLiteral("steps"), QMetaType::UInt},
        {QStringLiteral("bytes"), QMetaType::ULongLong},
        {QStringLiteral("totalBytes"), QMetaType::ULongLong},
        {QStringLiteral("speed"), QMetaType::ULongLong},
        // Kept by the service, never published.
        {QStringLiteral("pid"), QMetaType::UInt},
        {QStringLiteral("retryCommand"), QMetaType::QStringList},
        {QStringLiteral("command"), QMetaType::QStringList},
    };
    return types;
}
}

QVariantMap normaliseProps(const QVariantMap &props)
{
    QVariantMap out;
    for (auto it = props.cbegin(); it != props.cend(); ++it) {
        QVariant value = it.value();
        if (it.key() == QLatin1String("stages")) {
            if (value.canConvert<QDBusArgument>()) {
                out.insert(it.key(), QVariant::fromValue(qdbus_cast<Stages>(value.value<QDBusArgument>())));
            } else if (value.canConvert<Stages>()) {
                out.insert(it.key(), QVariant::fromValue(value.value<Stages>()));
            }
            continue;
        }
        const auto type = known().value(it.key(), QMetaType::UnknownType);
        if (type == QMetaType::UnknownType) {
            continue;
        }
        if (value.canConvert<QDBusArgument>()) {
            const QDBusArgument arg = value.value<QDBusArgument>();
            if (type == QMetaType::QStringList) {
                value = QVariant(qdbus_cast<QStringList>(arg));
            } else {
                continue;
            }
        }
        if (!value.convert(QMetaType(type))) {
            continue;
        }
        if (it.key() == QLatin1String("progress")) {
            const double p = value.toDouble();
            value = p < 0 ? -1.0 : std::min(p, 1.0);
        }
        out.insert(it.key(), value);
    }
    return out;
}
