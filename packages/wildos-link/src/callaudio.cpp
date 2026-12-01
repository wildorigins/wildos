#include "callaudio.h"

#include "packet.h"

#include <QProcess>
#include <QSslSocket>
#include <QtEndian>

#include <opus/opus.h>

namespace
{
constexpr int Rate = 48000;
constexpr int FrameSamples = Rate / 50;
constexpr int FrameBytes = FrameSamples * 2;
// A call frame is far smaller; anything bigger is not one.
constexpr int MaxOpus = 1500;

QStringList command(const char *variable, const QString &fallback)
{
    const QString custom = qEnvironmentVariable(variable);
    return QProcess::splitCommand(custom.isEmpty() ? fallback : custom);
}
}

CallAudio::CallAudio(QSslSocket *socket, bool opener, QObject *parent)
    : QObject(parent)
    , m_socket(socket)
    , m_opener(opener)
{
    socket->setParent(this);
    connect(socket, &QSslSocket::readyRead, this, &CallAudio::onSocket);
    connect(socket, &QSslSocket::disconnected, this, &CallAudio::stop);
    connect(socket, &QSslSocket::errorOccurred, this, &CallAudio::stop);
}

CallAudio::~CallAudio()
{
    stop();
    if (m_encoder) {
        opus_encoder_destroy(m_encoder);
    }
    if (m_decoder) {
        opus_decoder_destroy(m_decoder);
    }
}

void CallAudio::start()
{
    int error = 0;
    m_encoder = opus_encoder_create(Rate, 1, OPUS_APPLICATION_VOIP, &error);
    m_decoder = opus_decoder_create(Rate, 1, &error);
    if (!m_encoder || !m_decoder) {
        stop();
        return;
    }
    opus_encoder_ctl(m_encoder, OPUS_SET_BITRATE(32000));
    opus_encoder_ctl(m_encoder, OPUS_SET_INBAND_FEC(1));
    if (!m_opener) {
        m_socket->write(Packet::make(QStringLiteral("wildos.stream.start")).serialise());
        m_started = true;
    }
    if (!m_echo) {
        const QStringList rec = command("WILDOS_LINK_RECORD", QStringLiteral("pw-record --rate 48000 --channels 1 --format s16 --media-role Communication -"));
        const QStringList play = command("WILDOS_LINK_PLAY", QStringLiteral("pw-play --rate 48000 --channels 1 --format s16 --media-role Communication -"));
        m_record = new QProcess(this);
        m_record->setReadChannel(QProcess::StandardOutput);
        connect(m_record, &QProcess::readyReadStandardOutput, this, &CallAudio::onRecorded);
        m_record->start(rec.first(), rec.mid(1));
        m_play = new QProcess(this);
        m_play->start(play.first(), play.mid(1));
    }
    onSocket();
}

void CallAudio::stop()
{
    if (m_stopped) {
        return;
    }
    m_stopped = true;
    for (QProcess *process : {m_record, m_play}) {
        if (process) {
            process->disconnect(this);
            process->kill();
            process->waitForFinished(500);
        }
    }
    if (m_socket) {
        m_socket->disconnect(this);
        m_socket->abort();
    }
    Q_EMIT finished();
}

void CallAudio::onRecorded()
{
    m_pcm += m_record->readAllStandardOutput();
    while (m_pcm.size() >= FrameBytes) {
        opus_int16 samples[FrameSamples];
        for (int i = 0; i < FrameSamples; ++i) {
            samples[i] = qFromLittleEndian<qint16>(m_pcm.constData() + 2 * i);
        }
        m_pcm.remove(0, FrameBytes);
        unsigned char packet[MaxOpus];
        const int size = opus_encode(m_encoder, samples, FrameSamples, packet, MaxOpus);
        if (size > 0) {
            sendFrame(QByteArray(reinterpret_cast<const char *>(packet), size));
        }
    }
}

void CallAudio::sendFrame(const QByteArray &opus)
{
    // Frames recorded before the other side is ready are dropped, not
    // queued: late sound is worse than a moment of none.
    if (!m_started || m_stopped) {
        return;
    }
    char length[2];
    qToBigEndian<quint16>(quint16(opus.size()), length);
    m_socket->write(length, 2);
    m_socket->write(opus);
}

void CallAudio::onSocket()
{
    if (m_stopped || !m_decoder) {
        return;
    }
    if (!m_started) {
        while (m_socket->canReadLine()) {
            if (Packet::parse(m_socket->readLine(MaxPacketLine)).type == QLatin1String("wildos.stream.start")) {
                m_started = true;
                break;
            }
        }
        if (!m_started) {
            return;
        }
    }
    m_incoming += m_socket->readAll();
    while (m_incoming.size() >= 2) {
        const int size = qFromBigEndian<quint16>(m_incoming.constData());
        if (size == 0 || size > MaxOpus) {
            stop();
            return;
        }
        if (m_incoming.size() < 2 + size) {
            break;
        }
        const QByteArray opus = m_incoming.mid(2, size);
        m_incoming.remove(0, 2 + size);
        ++m_framesIn;
        if (m_echo) {
            sendFrame(opus);
            continue;
        }
        opus_int16 samples[FrameSamples * 3];
        const int decoded = opus_decode(m_decoder, reinterpret_cast<const unsigned char *>(opus.constData()), opus.size(), samples,
                                        FrameSamples * 3, 0);
        if (decoded > 0 && m_play) {
            QByteArray pcm(decoded * 2, Qt::Uninitialized);
            for (int i = 0; i < decoded; ++i) {
                qToLittleEndian<qint16>(samples[i], pcm.data() + 2 * i);
            }
            m_play->write(pcm);
        }
    }
}
