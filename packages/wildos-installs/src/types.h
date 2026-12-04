#pragma once

#include <QDBusArgument>
#include <QList>
#include <QMap>
#include <QMetaType>
#include <QString>
#include <QVariantMap>

// One step of a long setup, as the card lists it: (title, state), the state
// being pending, active, done or failed.
struct Stage {
    QString title;
    QString state;
    bool operator==(const Stage &other) const { return title == other.title && state == other.state; }
};
using Stages = QList<Stage>;
using JobMap = QMap<QString, QVariantMap>;

Q_DECLARE_METATYPE(Stage)
Q_DECLARE_METATYPE(Stages)
Q_DECLARE_METATYPE(JobMap)

QDBusArgument &operator<<(QDBusArgument &arg, const Stage &stage);
const QDBusArgument &operator>>(const QDBusArgument &arg, Stage &stage);

void registerTypes();

// Properties that arrive over D-Bus hold structures as QDBusArgument; these
// turn them into the types the service keeps and compares.
QVariantMap normaliseProps(const QVariantMap &props);
