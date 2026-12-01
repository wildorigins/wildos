#include "appsconfig.h"

#include <KConfigGroup>

AppsConfig::AppsConfig(QObject *parent)
    : QObject(parent)
    , m_config(KSharedConfig::openConfig(QStringLiteral("wildosedgewidgetsrc")))
    , m_watcher(KConfigWatcher::create(m_config))
{
    connect(m_watcher.data(), &KConfigWatcher::configChanged, this, [this](const KConfigGroup &changedGroup) {
        if (changedGroup.name() == m_widgetId) {
            Q_EMIT changed();
        }
    });
}

void AppsConfig::setWidgetId(const QString &id)
{
    if (id == m_widgetId) {
        return;
    }
    m_widgetId = id;
    Q_EMIT changed();
}

KConfigGroup AppsConfig::group() const
{
    return m_config->group(QStringLiteral("Widget")).group(m_widgetId);
}

QString AppsConfig::text(const QString &key, const QString &fallback) const
{
    return m_widgetId.isEmpty() ? fallback : group().readEntry(key, fallback);
}

QStringList AppsConfig::list(const QString &key) const
{
    return m_widgetId.isEmpty() ? QStringList() : group().readEntry(key, QStringList());
}

void AppsConfig::setText(const QString &key, const QString &value)
{
    if (m_widgetId.isEmpty()) {
        return;
    }
    KConfigGroup g = group();
    if (value.isEmpty()) {
        g.deleteEntry(key, KConfig::Notify);
    } else {
        g.writeEntry(key, value, KConfig::Notify);
    }
    m_config->sync();
    Q_EMIT changed();
}

void AppsConfig::setList(const QString &key, const QStringList &value)
{
    if (m_widgetId.isEmpty()) {
        return;
    }
    KConfigGroup g = group();
    if (value.isEmpty()) {
        g.deleteEntry(key, KConfig::Notify);
    } else {
        g.writeEntry(key, value, KConfig::Notify);
    }
    m_config->sync();
    Q_EMIT changed();
}
