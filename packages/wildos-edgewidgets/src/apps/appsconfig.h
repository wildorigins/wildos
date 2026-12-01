#pragma once

#include <KConfigGroup>
#include <KConfigWatcher>
#include <KSharedConfig>

#include <QObject>
#include <QQmlEngine>
#include <QVariant>

// One widget's own settings, in [Widget][<widgetId>] of
// ~/.config/wildosedgewidgetsrc (the clock's cities, the weather's place).
// Lists are written as KConfig lists. A change made by another copy of the
// widget, or by hand, comes back through changed().
class AppsConfig : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString widgetId READ widgetId WRITE setWidgetId NOTIFY changed)

public:
    explicit AppsConfig(QObject *parent = nullptr);

    QString widgetId() const { return m_widgetId; }
    void setWidgetId(const QString &id);

    Q_INVOKABLE QString text(const QString &key, const QString &fallback = {}) const;
    Q_INVOKABLE QStringList list(const QString &key) const;
    Q_INVOKABLE void setText(const QString &key, const QString &value);
    Q_INVOKABLE void setList(const QString &key, const QStringList &value);

Q_SIGNALS:
    void changed();

private:
    KConfigGroup group() const;

    KSharedConfig::Ptr m_config;
    KConfigWatcher::Ptr m_watcher;
    QString m_widgetId;
};
