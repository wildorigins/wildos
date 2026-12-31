#pragma once

#include <QByteArray>
#include <QObject>

class QProcess;
class QSslSocket;
struct OpusEncoder;
struct OpusDecoder;

// One call's audio, both ways, on its own TLS stream: 48 kHz mono Opus in
// 20 ms frames, each sent as a 2-byte big-endian length and the packet.
// Before the frames, the side that accepted the stream sends one line,
// wildos.stream.start; the side that opened it skips lines until then.
//
// Sound comes from and goes to the computer's default microphone and
// speakers through PipeWire's pw-record and pw-play, which run only for
// the call. WILDOS_LINK_RECORD and WILDOS_LINK_PLAY replace those two
// commands (raw 48 kHz mono s16 on stdout and stdin) for tests.
class CallAudio : public QObject
{
    Q_OBJECT

public:
    // opener: this side dialled the stream. The object takes the socket.
    CallAudio(QSslSocket *socket, bool opener, QObject *parent = nullptr);
    ~CallAudio() override;

    void start();
    void stop();
    // Loopback for wildos-link-peer: frames received are sent straight
    // back, with no sound devices.
    void setEcho(bool echo) { m_echo = echo; }
    qint64 framesReceived() const { return m_framesIn; }

Q_SIGNALS:
    void finished();

private:
    void onSocket();
    void onRecorded();
    void sendFrame(const QByteArray &opus);

    QSslSocket *m_socket;
    bool m_opener;
    bool m_started = false;
    bool m_echo = false;
    bool m_stopped = false;
    QProcess *m_record = nullptr;
    QProcess *m_play = nullptr;
    OpusEncoder *m_encoder = nullptr;
    OpusDecoder *m_decoder = nullptr;
    QByteArray m_pcm;
    QByteArray m_incoming;
    qint64 m_framesIn = 0;
};
