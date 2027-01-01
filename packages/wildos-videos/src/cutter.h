#pragma once

#include <QObject>
#include <QProcess>
#include <QQmlEngine>
#include <QRectF>
#include <QStringList>

// Saves a copy of a video with its ends trimmed, its picture cropped, or
// both. The original is only read. ffmpeg does the work: the copy is written
// under a hidden name in the folder it belongs in and takes its own name
// once it is whole, so a half-made one is never left looking like a video.
//
// A trim on its own copies the video as it is, with no loss and within
// seconds, when the start is where the video can be cut (a key frame).
// Starting between two would begin with up to several seconds the person
// cut off, so then, and for every crop, the video is encoded again.
class Cutter : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool saving READ saving NOTIFY savingChanged)
    // 0 to 1.
    Q_PROPERTY(double progress READ progress NOTIFY progressChanged)

public:
    // No default constructor: QML would make a second one instead of
    // calling create().
    explicit Cutter(QObject *parent);
    ~Cutter() override;
    static Cutter *instance();
    static Cutter *create(QQmlEngine *, QJSEngine *);

    bool saving() const { return m_saving; }
    double progress() const { return m_progress; }

    // `start` and `end` in seconds, `crop` as parts of the picture as it is
    // shown (0, 0, 1, 1 is all of it).
    Q_INVOKABLE void save(const QString &path, double start, double end, double duration, const QRectF &crop);
    Q_INVOKABLE void cancel();

    // What is known of a file, from ffprobe.
    struct Source {
        QString container;
        double startTime = 0;
        // As shown, with the rotation applied.
        int width = 0;
        int height = 0;
        bool hdr = false;
        bool interlaced = false;
        // Streams by their place in the file, and their codecs.
        QList<int> audio;
        QStringList audioCodecs;
        QList<int> audioChannels;
        QList<int> textSubtitles;
        QList<int> subtitles;
        int video = -1;
    };

Q_SIGNALS:
    void savingChanged();
    void progressChanged();
    void saved(const QString &path);
    void failed(const QString &message);

private:
    enum class Way {
        Copy,
        Nvidia,
        Software,
    };

    void run(const QString &program, const QStringList &arguments, void (Cutter::*done)(int code));
    void readSource(int code);
    void findKeyFrame(int code);
    void write(Way way);
    void written(int code);
    void finish();
    void fail(const QString &message);
    void readProgress();
    void setProgress(double progress);
    // Makes the hidden file beside the original, or in the Videos folder.
    bool makePartial(const QString &suffix);
    void dropPartial();
    QStringList encoding() const;
    QString suffix() const;

    QProcess *m_process = nullptr;
    bool m_saving = false;
    double m_progress = 0;
    QString m_path;
    double m_start = 0;
    // 0 for up to the end of the video.
    double m_length = 0;
    double m_whole = 0;
    QRectF m_crop;
    Source m_source;
    Way m_way = Way::Software;
    QString m_partial;
    QByteArray m_errors;
    QByteArray m_output;
    qint64 m_frames = 0;
};
