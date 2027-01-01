#include "gameoptions.h"

#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>

GameOptions::GameOptions(const QString& tool, QObject* parent) : QObject(parent), m_tool(tool) {}

bool GameOptions::available() const { return QFileInfo(m_tool).isExecutable(); }

void GameOptions::setBusy(bool busy) {
  if (m_busy == busy) return;
  m_busy = busy;
  emit busyChanged();
}

void GameOptions::run(const QStringList& arguments, const QByteArray& input,
                      const std::function<void(bool, const QByteArray&)>& done) {
  auto* process = new QProcess(this);
  process->setProcessChannelMode(QProcess::ForwardedErrorChannel);
  connect(process, &QProcess::finished, this, [process, done](int code, QProcess::ExitStatus how) {
    process->deleteLater();
    done(how == QProcess::NormalExit && code == 0, process->readAllStandardOutput());
  });
  connect(process, &QProcess::errorOccurred, this, [process, done](QProcess::ProcessError error) {
    if (error != QProcess::FailedToStart) return;
    process->deleteLater();
    done(false, {});
  });
  process->start(m_tool, arguments);
  process->write(input);
  process->closeWriteChannel();
}

void GameOptions::read(const QString& appId) {
  m_current.clear();
  emit currentChanged();
  setBusy(true);
  // Another game may be asked for before this one answers.
  const int asked = ++m_asked;
  run({QStringLiteral("game"), appId}, {}, [this, asked](bool ok, const QByteArray& out) {
    if (asked != m_asked) return;
    m_current = ok ? QJsonDocument::fromJson(out).object().toVariantMap() : QVariantMap();
    if (m_current.isEmpty()) m_current.insert(QStringLiteral("supported"), false);
    setBusy(false);
    emit currentChanged();
  });
}

void GameOptions::save(const QString& appId, const QString& tool, const QString& options,
                       const QString& card) {
  const QJsonObject wanted{{QStringLiteral("tool"), tool},
                           {QStringLiteral("options"), options},
                           {QStringLiteral("card"), card}};
  setBusy(true);
  run({QStringLiteral("set-game"), appId}, QJsonDocument(wanted).toJson(QJsonDocument::Compact),
      [this](bool ok, const QByteArray&) {
        setBusy(false);
        if (ok)
          emit saved();
        else
          emit failed();
      });
}
