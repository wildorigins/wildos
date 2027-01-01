#include "cutter.h"
#include "paths.h"

#include <QCoreApplication>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryFile>

#include <algorithm>
#include <cmath>

#include <signal.h>
#include <sys/prctl.h>
#include <sys/resource.h>

namespace
{
Cutter *s_instance = nullptr;

// How far a cut may start from the chosen place and still be the same place
// to the eye: about a frame.
constexpr double closeEnough = 0.045;

// "file:" keeps ffmpeg from reading a name as an address.
QString named(const QString &path)
{
    return QStringLiteral("file:") + path;
}

QString seconds(double value)
{
    return QString::number(value, 'f', 6);
}

// NVENC takes H.264 up to 4096 across.
constexpr int nvidiaWidest = 4096;

bool nvidia()
{
    return QFile::exists(QStringLiteral("/dev/nvidiactl"));
}

int even(double value)
{
    return int(std::floor(value / 2.0)) * 2;
}
}

Cutter::Cutter(QObject *parent)
    : QObject(parent)
{
    s_instance = this;
}

Cutter::~Cutter()
{
    s_instance = nullptr;
    if (m_process) {
        m_process->disconnect(this);
        m_process->kill();
        m_process->waitForFinished(2000);
    }
    dropPartial();
}

Cutter *Cutter::instance()
{
    if (!s_instance) {
        new Cutter(QCoreApplication::instance());
    }
    return s_instance;
}

Cutter *Cutter::create(QQmlEngine *, QJSEngine *)
{
    Cutter *cutter = instance();
    QQmlEngine::setObjectOwnership(cutter, QQmlEngine::CppOwnership);
    return cutter;
}

void Cutter::save(const QString &path, double start, double end, double duration, const QRectF &crop)
{
    if (m_saving) {
        return;
    }
    m_path = path;
    m_start = start < closeEnough ? 0 : start;
    m_length = end >= duration - closeEnough ? 0 : end - m_start;
    m_whole = std::max(0.1, (m_length > 0 ? end : duration) - m_start);
    m_crop = crop.intersected(QRectF(0, 0, 1, 1));
    // The whole picture, give or take a pixel, is no crop.
    if (m_crop.isEmpty() || (m_crop.width() > 0.9985 && m_crop.height() > 0.9985)) {
        m_crop = {};
    }
    m_source = {};
    m_saving = true;
    setProgress(0);
    Q_EMIT savingChanged();
    run(QStringLiteral("ffprobe"),
        {QStringLiteral("-v"), QStringLiteral("error"), QStringLiteral("-show_entries"),
         QStringLiteral("stream=index,codec_type,codec_name,width,height,color_transfer,field_order,channels:stream_disposition=attached_pic"
                        ":stream_side_data=rotation:format=format_name,start_time"),
         QStringLiteral("-of"), QStringLiteral("json"), named(m_path)},
        &Cutter::readSource);
}

void Cutter::cancel()
{
    if (!m_saving) {
        return;
    }
    if (m_process) {
        m_process->disconnect(this);
        m_process->kill();
        m_process->waitForFinished(2000);
        m_process->deleteLater();
        m_process = nullptr;
    }
    dropPartial();
    m_saving = false;
    Q_EMIT savingChanged();
}

void Cutter::run(const QString &program, const QStringList &arguments, void (Cutter::*done)(int code))
{
    m_errors.clear();
    m_output.clear();
    m_frames = 0;
    auto *process = new QProcess(this);
    m_process = process;
    // Behind everything the person is doing, and gone if Videos is.
    process->setChildProcessModifier([] {
        ::setpriority(PRIO_PROCESS, 0, 10);
        ::prctl(PR_SET_PDEATHSIG, SIGKILL);
    });
    connect(process, &QProcess::readyReadStandardError, this, [this, process] {
        m_errors = (m_errors + process->readAllStandardError()).right(20000);
    });
    connect(process, &QProcess::readyReadStandardOutput, this, [this, process] {
        m_output += process->readAllStandardOutput();
        readProgress();
    });
    const auto over = [this, process, done](int code) {
        if (m_process != process) {
            return;
        }
        m_process = nullptr;
        process->deleteLater();
        (this->*done)(code);
    };
    connect(process, &QProcess::finished, this, [over](int code, QProcess::ExitStatus status) {
        over(status == QProcess::NormalExit ? code : -1);
    });
    connect(process, &QProcess::errorOccurred, this, [this, over](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            qWarning("Videos: ffmpeg could not be started");
            over(-1);
        }
    });
    process->start(program, arguments);
    process->closeWriteChannel();
}

void Cutter::readSource(int code)
{
    const QJsonObject root = QJsonDocument::fromJson(m_output).object();
    const QJsonObject format = root.value(QStringLiteral("format")).toObject();
    m_source.container = format.value(QStringLiteral("format_name")).toString();
    m_source.startTime = format.value(QStringLiteral("start_time")).toString().toDouble();
    const QJsonArray streams = root.value(QStringLiteral("streams")).toArray();
    static const QStringList text{QStringLiteral("subrip"), QStringLiteral("ass"), QStringLiteral("ssa"), QStringLiteral("webvtt"),
                                  QStringLiteral("mov_text"), QStringLiteral("text")};
    for (const QJsonValue &value : streams) {
        const QJsonObject stream = value.toObject();
        const QString type = stream.value(QStringLiteral("codec_type")).toString();
        const QString codec = stream.value(QStringLiteral("codec_name")).toString();
        const int index = stream.value(QStringLiteral("index")).toInt();
        if (type == QLatin1String("video")) {
            if (m_source.video >= 0 || stream.value(QStringLiteral("disposition")).toObject().value(QStringLiteral("attached_pic")).toInt()) {
                continue;
            }
            m_source.video = index;
            m_source.width = stream.value(QStringLiteral("width")).toInt();
            m_source.height = stream.value(QStringLiteral("height")).toInt();
            const QString transfer = stream.value(QStringLiteral("color_transfer")).toString();
            m_source.hdr = transfer == QLatin1String("smpte2084") || transfer == QLatin1String("arib-std-b67");
            const QString order = stream.value(QStringLiteral("field_order")).toString();
            m_source.interlaced = !order.isEmpty() && order != QLatin1String("progressive") && order != QLatin1String("unknown");
            const QJsonArray sideData = stream.value(QStringLiteral("side_data_list")).toArray();
            for (const QJsonValue &side : sideData) {
                if (std::abs(side.toObject().value(QStringLiteral("rotation")).toInt()) % 180 == 90) {
                    std::swap(m_source.width, m_source.height);
                }
            }
        } else if (type == QLatin1String("audio")) {
            // A phone's extra sound track in a format nothing here reads.
            if (codec.isEmpty() || codec == QLatin1String("unknown") || codec == QLatin1String("none")) {
                continue;
            }
            m_source.audio.append(index);
            m_source.audioCodecs.append(codec);
            m_source.audioChannels.append(stream.value(QStringLiteral("channels")).toInt());
        } else if (type == QLatin1String("subtitle")) {
            m_source.subtitles.append(index);
            if (text.contains(codec)) {
                m_source.textSubtitles.append(index);
            }
        }
    }
    if (code != 0 || m_source.video < 0 || m_source.width < 2 || m_source.height < 2) {
        qWarning("Videos: ffprobe could not read the video: %s", m_errors.constData());
        fail(tr("%1 couldn't be read, so no copy was saved. The file may be damaged.").arg(QFileInfo(m_path).fileName()));
        return;
    }
    const bool copies = m_source.container.contains(QLatin1String("mp4")) || m_source.container.contains(QLatin1String("matroska"));
    if (!m_crop.isEmpty() || !copies) {
        write(nvidia() ? Way::Nvidia : Way::Software);
        return;
    }
    if (m_start <= 0) {
        write(Way::Copy);
        return;
    }
    // Reading from a time begins at the key frame before it.
    const double from = m_source.startTime + m_start;
    run(QStringLiteral("ffprobe"),
        {QStringLiteral("-v"), QStringLiteral("error"), QStringLiteral("-select_streams"), QString::number(m_source.video), QStringLiteral("-read_intervals"),
         seconds(from) + QStringLiteral("%") + seconds(from + 0.2), QStringLiteral("-show_entries"), QStringLiteral("packet=pts_time,flags"),
         QStringLiteral("-of"), QStringLiteral("json"), named(m_path)},
        &Cutter::findKeyFrame);
}

void Cutter::findKeyFrame(int)
{
    const double from = m_source.startTime + m_start;
    const QJsonArray packets = QJsonDocument::fromJson(m_output).object().value(QStringLiteral("packets")).toArray();
    for (const QJsonValue &value : packets) {
        const QJsonObject packet = value.toObject();
        const double time = packet.value(QStringLiteral("pts_time")).toString().toDouble();
        if (packet.value(QStringLiteral("flags")).toString().startsWith(QLatin1Char('K')) && std::abs(time - from) <= closeEnough) {
            // A hair past it: rounded down, it would take the one before.
            m_start = std::max(0.0, time - m_source.startTime) + 0.00002;
            write(Way::Copy);
            return;
        }
    }
    write(nvidia() ? Way::Nvidia : Way::Software);
}

QString Cutter::suffix() const
{
    if (m_way != Way::Copy) {
        return QStringLiteral("mp4");
    }
    const QString own = QFileInfo(m_path).suffix().toLower();
    if (m_source.container.contains(QLatin1String("mp4"))) {
        return own == QLatin1String("mov") || own == QLatin1String("m4v") ? own : QStringLiteral("mp4");
    }
    return own == QLatin1String("webm") ? own : QStringLiteral("mkv");
}

QStringList Cutter::encoding() const
{
    QStringList filters;
    if (m_source.interlaced) {
        filters << QStringLiteral("bwdif=deint=interlaced");
    }
    // H.264 and HEVC store colour for pairs of pixels, so sides are even.
    const int width = std::max(2, even(m_crop.isEmpty() ? m_source.width : m_crop.width() * m_source.width + 0.5));
    const int height = std::max(2, even(m_crop.isEmpty() ? m_source.height : m_crop.height() * m_source.height + 0.5));
    if (width != m_source.width || height != m_source.height) {
        const int x = std::clamp(int(std::lround(m_crop.x() * m_source.width)), 0, m_source.width - width);
        const int y = std::clamp(int(std::lround(m_crop.y() * m_source.height)), 0, m_source.height - height);
        filters << QStringLiteral("crop=%1:%2:%3:%4:exact=1").arg(width).arg(height).arg(x).arg(y);
    }
    filters << (m_source.hdr ? QStringLiteral("format=yuv420p10le") : QStringLiteral("format=yuv420p"));

    QStringList out{QStringLiteral("-vf"), filters.join(QLatin1Char(','))};
    // Each frame keeps its own time: phones and screen recordings have no
    // steady rate.
    out << QStringLiteral("-fps_mode") << QStringLiteral("vfr") << QStringLiteral("-enc_time_base:v") << QStringLiteral("demux");
    if (m_source.hdr) {
        out << QStringLiteral("-c:v") << QStringLiteral("libx265") << QStringLiteral("-preset") << QStringLiteral("fast") << QStringLiteral("-crf")
            << QStringLiteral("19") << QStringLiteral("-tag:v") << QStringLiteral("hvc1") << QStringLiteral("-x265-params") << QStringLiteral("log-level=error");
    } else if (m_way == Way::Nvidia) {
        out << QStringLiteral("-c:v") << QStringLiteral("h264_nvenc") << QStringLiteral("-preset") << QStringLiteral("p5") << QStringLiteral("-tune")
            << QStringLiteral("hq") << QStringLiteral("-rc") << QStringLiteral("vbr") << QStringLiteral("-cq") << QStringLiteral("19")
            << QStringLiteral("-b:v") << QStringLiteral("0");
    } else {
        out << QStringLiteral("-c:v") << QStringLiteral("libx264") << QStringLiteral("-preset") << QStringLiteral("fast") << QStringLiteral("-crf")
            << QStringLiteral("18");
    }
    // Sound an MP4 holds and everything plays stays as it is, unless it is
    // cut into: copied sound starts where the video could be cut, so what
    // was trimmed off would still be in the file.
    static const QStringList keeps{QStringLiteral("aac"), QStringLiteral("mp3"), QStringLiteral("ac3"), QStringLiteral("eac3")};
    for (qsizetype i = 0; i < m_source.audio.size(); ++i) {
        out << QStringLiteral("-c:a:%1").arg(i);
        if (m_start <= 0 && keeps.contains(m_source.audioCodecs.at(i))) {
            out << QStringLiteral("copy");
        } else {
            out << QStringLiteral("aac") << QStringLiteral("-b:a:%1").arg(i)
                << QStringLiteral("%1k").arg(std::clamp(m_source.audioChannels.at(i), 1, 6) * 96);
        }
    }
    out << QStringLiteral("-c:s") << QStringLiteral("mov_text");
    return out;
}

void Cutter::write(Way way)
{
    if (way == Way::Nvidia && (m_source.hdr || std::max(m_source.width, m_source.height) > nvidiaWidest)) {
        way = Way::Software;
    }
    m_way = way;
    if (m_partial.isEmpty() && !makePartial(suffix())) {
        fail(tr("There's nowhere to save the copy. Neither this video's folder nor your Videos folder can be written to."));
        return;
    }

    QStringList arguments{QStringLiteral("-nostdin"), QStringLiteral("-v"),        QStringLiteral("error"),  QStringLiteral("-nostats"),
                          QStringLiteral("-y"),       QStringLiteral("-progress"), QStringLiteral("pipe:1")};
    if (m_start > 0) {
        arguments << QStringLiteral("-ss") << seconds(m_start);
    }
    if (m_length > 0) {
        arguments << QStringLiteral("-t") << seconds(m_length);
    }
    arguments << QStringLiteral("-i") << named(m_path);
    arguments << QStringLiteral("-map") << QStringLiteral("0:%1").arg(m_source.video);
    for (int index : std::as_const(m_source.audio)) {
        arguments << QStringLiteral("-map") << QStringLiteral("0:%1").arg(index);
    }
    // An MP4 holds subtitles that are text; those that are pictures stay
    // behind when the copy is one and the original wasn't.
    const QList<int> subtitles = way == Way::Copy ? m_source.subtitles : m_source.textSubtitles;
    for (int index : subtitles) {
        arguments << QStringLiteral("-map") << QStringLiteral("0:%1").arg(index);
    }
    arguments << QStringLiteral("-map_metadata") << QStringLiteral("0");
    if (way == Way::Copy) {
        arguments << QStringLiteral("-c") << QStringLiteral("copy");
    } else {
        arguments << encoding();
    }
    const QString kind = suffix();
    QString muxer = QStringLiteral("mp4");
    if (kind == QLatin1String("mov") || kind == QLatin1String("webm")) {
        muxer = kind;
    } else if (kind == QLatin1String("mkv")) {
        muxer = QStringLiteral("matroska");
    } else if (way != Way::Copy) {
        // It starts playing before all of it has arrived, when it is shared.
        arguments << QStringLiteral("-movflags") << QStringLiteral("+faststart");
    }
    arguments << QStringLiteral("-f") << muxer << named(m_partial);
    run(QStringLiteral("ffmpeg"), arguments, &Cutter::written);
}

void Cutter::readProgress()
{
    qsizetype line = 0;
    // Only ffmpeg's lines are read as they come; ffprobe's answer is kept
    // whole.
    if (m_partial.isEmpty()) {
        return;
    }
    while ((line = m_output.indexOf('\n')) >= 0) {
        const QByteArray text = m_output.left(line).trimmed();
        m_output.remove(0, line + 1);
        if (text.startsWith("out_time_us=")) {
            bool ok = false;
            const qint64 done = text.mid(12).toLongLong(&ok);
            if (ok && done > 0) {
                setProgress(double(done) / 1e6 / m_whole);
            }
        } else if (text.startsWith("frame=")) {
            m_frames = text.mid(6).toLongLong();
        }
    }
}

void Cutter::setProgress(double progress)
{
    progress = std::clamp(progress, 0.0, 1.0);
    if (progress != m_progress) {
        m_progress = progress;
        Q_EMIT progressChanged();
    }
}

void Cutter::written(int code)
{
    if (code == 0 && m_frames > 0) {
        finish();
        return;
    }
    qWarning("Videos: ffmpeg stopped (%d): %s", code, m_errors.constData());
    if (m_errors.contains("No space left on device") || m_errors.contains("Disk quota exceeded")) {
        const QString folder = QFileInfo(m_partial).absolutePath();
        dropPartial();
        fail(tr("There isn't enough free space in %1 for the copy, so nothing was saved.").arg(QFileInfo(folder).fileName()));
        return;
    }
    // A graphics card whose encoder is busy or missing, or a stream its own
    // kind of file won't take back: the processor makes the copy.
    if (m_way != Way::Software) {
        dropPartial();
        setProgress(0);
        write(m_way == Way::Copy && nvidia() ? Way::Nvidia : Way::Software);
        return;
    }
    dropPartial();
    fail(tr("The copy couldn't be saved. The original hasn't changed."));
}

bool Cutter::makePartial(const QString &kind)
{
    const QStringList folders{QFileInfo(m_path).absolutePath(), VideosPaths::videosFolder()};
    for (const QString &folder : folders) {
        QDir().mkpath(folder);
        QTemporaryFile file(folder + QStringLiteral("/.wildos-videos-XXXXXX.") + kind + QStringLiteral(".part"));
        file.setAutoRemove(false);
        if (file.open()) {
            m_partial = file.fileName();
            return true;
        }
    }
    return false;
}

void Cutter::dropPartial()
{
    if (!m_partial.isEmpty()) {
        QFile::remove(m_partial);
        m_partial.clear();
    }
}

void Cutter::finish()
{
    // A temporary file is private; the copy is as open as the original.
    QFile::setPermissions(m_partial, QFile::permissions(m_path) | QFile::ReadOwner | QFile::WriteOwner);

    const QString folder = QFileInfo(m_partial).absolutePath();
    const bool cropped = !m_crop.isEmpty() && m_start <= 0 && m_length <= 0;
    QString base = QFileInfo(m_path).completeBaseName();
    QString path;
    for (int number = 1; number < 10000; ++number) {
        QString name;
        do {
            if (cropped) {
                name = number == 1 ? tr("%1 (cropped)").arg(base) : tr("%1 (cropped %2)").arg(base).arg(number);
            } else {
                name = number == 1 ? tr("%1 (trimmed)").arg(base) : tr("%1 (trimmed %2)").arg(base).arg(number);
            }
            name += QLatin1Char('.') + suffix();
            // 255 bytes is the longest name a disk takes.
            if (QFile::encodeName(name).size() <= 255) {
                break;
            }
            base.chop(base.back().isLowSurrogate() ? 2 : 1);
        } while (!base.isEmpty());
        const QString to = folder + QLatin1Char('/') + name;
        // Never over a file that is there: rename() refuses.
        if (!QFileInfo::exists(to) && QFile::rename(m_partial, to)) {
            path = to;
            break;
        }
        if (!QFileInfo::exists(to)) {
            break;
        }
    }
    if (path.isEmpty()) {
        dropPartial();
        fail(tr("The copy couldn't be saved. The original hasn't changed."));
        return;
    }
    m_partial.clear();
    setProgress(1);
    m_saving = false;
    Q_EMIT savingChanged();
    Q_EMIT saved(path);
}

void Cutter::fail(const QString &message)
{
    m_saving = false;
    Q_EMIT savingChanged();
    Q_EMIT failed(message);
}
