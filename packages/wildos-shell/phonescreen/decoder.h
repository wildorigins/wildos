#pragma once

#include <QByteArray>
#include <QVideoFrame>

#include <functional>

struct AVBufferRef;
struct AVCodecContext;
struct AVFrame;
struct AVPacket;

// H.264 to pictures, on the graphics card where it can and on the processor
// where it cannot, each picture out as soon as it is in.
class Decoder
{
public:
    Decoder();
    ~Decoder();
    Decoder(const Decoder &) = delete;
    Decoder &operator=(const Decoder &) = delete;

    // Starts over with a stream's setup (its SPS and PPS).
    void setUp(const QByteArray &setup);
    // False when the picture could not be used and a whole one is needed.
    bool decode(const QByteArray &data, bool whole, const std::function<void(const QVideoFrame &, bool black)> &picture);
    // "vaapi", "cuda" or "software", for the log.
    QString how() const { return m_how; }

private:
    bool open(int type);
    bool openNext();
    void close();
    QVideoFrame copy(const AVFrame *frame, bool *black);

    AVCodecContext *m_context = nullptr;
    AVBufferRef *m_device = nullptr;
    AVFrame *m_frame;
    AVFrame *m_plain;
    AVPacket *m_packet;
    QByteArray m_setup;
    int m_way = 0;
    QString m_how;
};
