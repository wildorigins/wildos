#pragma once

#include <QHash>
#include <QLibrary>
#include <QObject>
#include <QStringList>

class QQmlEngine;

// The host: loads every part found in the parts folder and serves
// org.wildos.Session so units, Settings and the parts' wrappers can start
// and stop one.
class Host : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.wildos.Session")

public:
    explicit Host(QQmlEngine *engine, QObject *parent = nullptr);
    void loadAll();

protected:
    // Gives each window the app id of the part that shows it.
    bool eventFilter(QObject *watched, QEvent *event) override;

public Q_SLOTS:
    Q_SCRIPTABLE bool StartPart(const QString &name);
    Q_SCRIPTABLE void StopPart(const QString &name);
    Q_SCRIPTABLE QStringList Parts() const;

private:
    struct Part {
        QLibrary *library = nullptr;
        bool (*start)() = nullptr;
        void (*stop)() = nullptr;
    };
    QQmlEngine *m_engine;
    QHash<QString, Part> m_parts;
};
