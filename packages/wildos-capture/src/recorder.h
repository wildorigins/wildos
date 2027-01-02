#pragma once

#include <QElapsedTimer>
#include <QList>
#include <QObject>
#include <QQmlEngine>
#include <QRect>
#include <QTimer>
#include <array>
#include <memory>

class PipeWireRecord;
class QProcess;
class Screencasting;
class ScreencastStream;
class QScreen;
class SoundLevel;

// Screen recording, as Snipping Tool's record button does it: KWin streams
// the chosen area, window or screen into PipeWire (its screencast protocol,
// offered to programs whose desktop file lists zkde_screencast_unstable_v1)
// and KPipeWire encodes the stream to a video file. KPipeWire has no sound,
// so pw-record keeps what the speakers play and the microphone hears in WAV
// files beside it, and ffmpeg adds them to the video once it is written.
class Recorder : public QObject
{
    Q_OBJECT
    QML_ANONYMOUS
    Q_PROPERTY(bool available READ available CONSTANT)
    Q_PROPERTY(bool recording READ recording NOTIFY recordingChanged)
    Q_PROPERTY(bool finishing READ finishing NOTIFY recordingChanged)
    Q_PROPERTY(int seconds READ seconds NOTIFY secondsChanged)
    // Seconds after which a recording stops by itself; 0 for no limit.
    Q_PROPERTY(int limit READ limit NOTIFY recordingChanged)
    // KWin is still sending frames, so whatever is on screen is in the video.
    Q_PROPERTY(bool filming READ filming NOTIFY recordingChanged)
    // Shown while recording: 0 for silence to 4 for loud, or -1 for a sound
    // that isn't being recorded.
    Q_PROPERTY(int systemLevel READ systemLevel NOTIFY levelsChanged)
    Q_PROPERTY(int microphoneLevel READ microphoneLevel NOTIFY levelsChanged)
    // Nothing heard for a few seconds.
    Q_PROPERTY(bool systemSilent READ systemSilent NOTIFY levelsChanged)
    Q_PROPERTY(bool microphoneSilent READ microphoneSilent NOTIFY levelsChanged)

public:
    explicit Recorder(QObject *parent = nullptr);
    ~Recorder() override;

    bool available() const;
    bool recording() const { return m_recording; }
    bool finishing() const { return m_finishing; }
    int seconds() const { return m_elapsed.isValid() ? int(m_elapsed.elapsed() / 1000) : 0; }

    // Global logical coordinates.
    void recordArea(const QRect &area, qreal scale);
    void recordWindow(const QString &id);
    void recordScreen(QScreen *screen);
    Q_INVOKABLE void stop();

    bool filming() const { return m_stream; }
    int systemLevel() const { return m_meters[System].shown; }
    int microphoneLevel() const { return m_meters[Microphone].shown; }
    bool systemSilent() const { return m_meters[System].quiet >= QuietTicks; }
    bool microphoneSilent() const { return m_meters[Microphone].quiet >= QuietTicks; }

    // Read when a recording starts. `device` is the microphone's PipeWire
    // name; empty for the one Settings > Sound has chosen.
    void setAudio(bool system, bool microphone, const QString &device);
    // Off when the recording bar is hidden, with nothing to show them in.
    void setMetering(bool on) { m_metering = on; }
    int limit() const { return m_limit; }
    void setLimit(int seconds) { m_limit = seconds; }
    // For another app (Report a problem): the video goes to `stem` plus
    // "-recording" and its extension, small enough to attach to a report,
    // instead of Videos. Empty for an ordinary recording.
    void setOutputStem(const QString &stem) { m_outputStem = stem; }

Q_SIGNALS:
    void recordingChanged();
    void secondsChanged();
    void levelsChanged();
    void finished(const QString &path);
    void failed(const QString &message);

private:
    enum Sound { System, Microphone };
    struct Meter {
        std::unique_ptr<SoundLevel> level;
        int shown = -1;
        int quiet = 0;
    };
    static constexpr int QuietTicks = 3;

    void readLevels();
    void attach(ScreencastStream *stream);
    void dropStream();
    QString nextPath(const QString &extension) const;
    void startAudio();
    void stopAudio();
    void putTogether();
    void done();

    std::unique_ptr<Screencasting> m_casting;
    ScreencastStream *m_stream = nullptr;
    PipeWireRecord *m_record = nullptr;
    QString m_path;
    bool m_recording = false;
    bool m_finishing = false;
    bool m_systemAudio = true;
    bool m_microphone = false;
    QString m_device;
    bool m_metering = true;
    std::array<Meter, 2> m_meters;
    int m_shownSeconds = 0;
    QList<QProcess *> m_audio;
    QStringList m_audioFiles;
    int m_limit = 0;
    QString m_outputStem;
    QElapsedTimer m_elapsed;
    qint64 m_length = 0;
    QTimer m_tick;
};
