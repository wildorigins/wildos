#pragma once

#include <QHash>
#include <QObject>
#include <QPointer>
#include <QSet>
#include <QStringList>

namespace PackageKit
{
class Transaction;
}
class Service;

// PackageKit's install transactions, whoever started them (the Store,
// Settings, Discover, pkcon), as jobs. Updates and lookups are left out.
class PkWatch : public QObject
{
    Q_OBJECT

public:
    explicit PkWatch(Service *service, QObject *parent = nullptr);

    bool running() const { return m_running; }

private Q_SLOTS:
    void onListChanged(const QStringList &tids);

private:
    struct Tracked {
        QPointer<PackageKit::Transaction> transaction;
        QString jobId;
        QStringList packages;
        QHash<QString, QString> summaries;
        quint64 totalBytes = 0;
        QString error;
        bool skipped = false;
    };

    void listChanged(const QStringList &tids);
    void track(const QString &tid);
    void update(const QString &tid);
    void onPackage(const QString &tid, uint info, const QString &packageId, const QString &summary);
    void onFinished(const QString &tid, uint exit);
    void name(Tracked &t);

    Service *m_service;
    QHash<QString, Tracked> m_tracked;
    bool m_running = false;
};
