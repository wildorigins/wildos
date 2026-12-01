#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QVariantMap>

// The taskbar's end of Docked windows: the trail of groups each screen has
// stepped into, read from the KWin effect over org.wildos.Docked, and the
// calls back to step out or tell it where the trail's names are drawn.
class DockedTrail : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // {"<screen>": ["Desktop", "Group 1", ...]}
    Q_PROPERTY(QVariantMap trails READ trails NOTIFY trailsChanged)

public:
    explicit DockedTrail(QObject *parent = nullptr);

    QVariantMap trails() const;

    Q_INVOKABLE QStringList names(const QString &screen) const;
    Q_INVOKABLE void stepTo(const QString &screen, int depth);
    Q_INVOKABLE void stepOut();
    Q_INVOKABLE void setGeometry(const QString &screen, qreal panelWidth, qreal panelHeight, const QVariantList &rects);

Q_SIGNALS:
    void trailsChanged();
    // While a window is carried and held over a name: that name's index, or
    // -1 when it moves off.
    void hot(const QString &screen, int index);

private Q_SLOTS:
    void onTrailsChanged(const QString &json);
    void onTrailHot(const QString &screen, int index);

private:
    void fetch();
    void call(const QString &method, const QVariantList &args);

    QVariantMap m_trails;
};
