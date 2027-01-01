#pragma once

#include <QObject>
#include <QVariantMap>

#include <functional>

// What one Steam game runs with: its Proton version, launch options and graphics card. Wild
// OS's Proton tool reads and writes them in Steam's own files, and waits for Steam to close
// when it has to, so a change here shows in Steam as well.
class GameOptions final : public QObject {
  Q_OBJECT
  Q_PROPERTY(bool available READ available CONSTANT)
  // {supported, waiting, steamRunning, tool, options, card, tools: [{id, name}],
  // cards: [{id, name}]}, empty until read.
  Q_PROPERTY(QVariantMap current READ current NOTIFY currentChanged)
  Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)

public:
  explicit GameOptions(const QString& tool = QStringLiteral("/usr/bin/wildos-proton"),
                       QObject* parent = nullptr);

  [[nodiscard]] bool available() const;
  [[nodiscard]] QVariantMap current() const { return m_current; }
  [[nodiscard]] bool busy() const { return m_busy; }

  Q_INVOKABLE void read(const QString& appId);
  Q_INVOKABLE void save(const QString& appId, const QString& tool, const QString& options,
                        const QString& card);

signals:
  void currentChanged();
  void busyChanged();
  void saved();
  void failed();

private:
  void run(const QStringList& arguments, const QByteArray& input,
           const std::function<void(bool, const QByteArray&)>& done);
  void setBusy(bool busy);

  QString m_tool;
  QVariantMap m_current;
  bool m_busy = false;
  int m_asked = 0;
};
