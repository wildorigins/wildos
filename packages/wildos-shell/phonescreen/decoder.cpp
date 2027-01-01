#include "decoder.h"

#include <QVideoFrameFormat>

#include <algorithm>
#include <cstring>
#include <iterator>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/hwcontext.h>
#include <libavutil/log.h>
}

namespace
{
constexpr int Ways[] = {AV_HWDEVICE_TYPE_VAAPI, AV_HWDEVICE_TYPE_CUDA, AV_HWDEVICE_TYPE_NONE};

AVPixelFormat choose(AVCodecContext *context, const AVPixelFormat *offered)
{
    const auto wanted = AVPixelFormat(reinterpret_cast<intptr_t>(context->opaque));
    for (const AVPixelFormat *format = offered; *format != AV_PIX_FMT_NONE; ++format) {
        if (*format == wanted) {
            return wanted;
        }
    }
    // The card does not take this stream. Failing here moves on to the next way.
    return AV_PIX_FMT_NONE;
}

// An app that hides its screen leaves the bars at the top and bottom as they
// are, so only what is between them counts.
bool allBlack(const uchar *luma, int stride, int width, int height)
{
    constexpr int Dark = 18;
    for (int y = height / 12; y < height - height / 12; y += 4) {
        const uchar *line = luma + qsizetype(y) * stride;
        for (int x = 0; x < width; x += 4) {
            if (line[x] > Dark) {
                return false;
            }
        }
    }
    return true;
}
}

Decoder::Decoder()
    : m_frame(av_frame_alloc())
    , m_plain(av_frame_alloc())
    , m_packet(av_packet_alloc())
{
    av_log_set_level(AV_LOG_FATAL);
}

Decoder::~Decoder()
{
    close();
    av_buffer_unref(&m_device);
    av_packet_free(&m_packet);
    av_frame_free(&m_plain);
    av_frame_free(&m_frame);
}

void Decoder::close()
{
    avcodec_free_context(&m_context);
}

void Decoder::setUp(const QByteArray &setup)
{
    m_setup = setup;
    close();
    openNext();
}

bool Decoder::openNext()
{
    while (m_way < int(std::size(Ways))) {
        if (open(Ways[m_way])) {
            return true;
        }
        ++m_way;
    }
    return false;
}

bool Decoder::open(int type)
{
    const AVCodec *codec = avcodec_find_decoder(AV_CODEC_ID_H264);
    if (!codec) {
        return false;
    }
    AVPixelFormat format = AV_PIX_FMT_NONE;
    const auto device = AVHWDeviceType(type);
    if (device != AV_HWDEVICE_TYPE_NONE) {
        for (int i = 0; const AVCodecHWConfig *config = avcodec_get_hw_config(codec, i); ++i) {
            if (config->device_type == device && (config->methods & AV_CODEC_HW_CONFIG_METHOD_HW_DEVICE_CTX)) {
                format = config->pix_fmt;
            }
        }
        if (format == AV_PIX_FMT_NONE) {
            return false;
        }
        if (!m_device && av_hwdevice_ctx_create(&m_device, device, nullptr, nullptr, 0) < 0) {
            return false;
        }
    }
    m_context = avcodec_alloc_context3(codec);
    m_context->flags |= AV_CODEC_FLAG_LOW_DELAY;
    m_context->flags2 |= AV_CODEC_FLAG2_FAST;
    if (m_device) {
        m_context->hw_device_ctx = av_buffer_ref(m_device);
        m_context->opaque = reinterpret_cast<void *>(intptr_t(format));
        m_context->get_format = choose;
    } else {
        // By frame would hold pictures back.
        m_context->thread_type = FF_THREAD_SLICE;
        m_context->thread_count = 4;
    }
    if (avcodec_open2(m_context, codec, nullptr) < 0) {
        close();
        av_buffer_unref(&m_device);
        return false;
    }
    m_how = device == AV_HWDEVICE_TYPE_NONE ? QStringLiteral("software") : QString::fromLatin1(av_hwdevice_get_type_name(device));
    return true;
}

bool Decoder::decode(const QByteArray &data, bool whole, const std::function<void(const QVideoFrame &, bool)> &picture)
{
    // The setup goes ahead of each whole picture, so one is enough to start on.
    QByteArray in = whole ? m_setup + data : data;
    const qsizetype size = in.size();
    in.append(AV_INPUT_BUFFER_PADDING_SIZE, '\0');
    while (m_context) {
        m_packet->data = reinterpret_cast<uint8_t *>(in.data());
        m_packet->size = int(size);
        bool good = avcodec_send_packet(m_context, m_packet) >= 0;
        bool any = false;
        while (good) {
            const int got = avcodec_receive_frame(m_context, m_frame);
            if (got == AVERROR(EAGAIN)) {
                break;
            }
            if (got < 0) {
                good = false;
                break;
            }
            const AVFrame *from = m_frame;
            if (m_frame->hw_frames_ctx) {
                av_frame_unref(m_plain);
                if (av_hwframe_transfer_data(m_plain, m_frame, 0) < 0) {
                    good = false;
                    break;
                }
                from = m_plain;
            }
            bool black = false;
            const QVideoFrame out = copy(from, &black);
            if (out.isValid()) {
                any = true;
                picture(out, black);
            }
        }
        if (good) {
            return true;
        }
        if (any || !whole) {
            return false;
        }
        // Not even a whole picture: this way does not work here.
        close();
        av_buffer_unref(&m_device);
        ++m_way;
        if (!openNext()) {
            return false;
        }
    }
    return false;
}

QVideoFrame Decoder::copy(const AVFrame *frame, bool *black)
{
    const bool nv12 = frame->format == AV_PIX_FMT_NV12;
    if (!nv12 && frame->format != AV_PIX_FMT_YUV420P && frame->format != AV_PIX_FMT_YUVJ420P) {
        return {};
    }
    QVideoFrameFormat format(QSize(frame->width, frame->height), nv12 ? QVideoFrameFormat::Format_NV12 : QVideoFrameFormat::Format_YUV420P);
    const bool old = frame->colorspace == AVCOL_SPC_SMPTE170M || frame->colorspace == AVCOL_SPC_BT470BG;
    format.setColorSpace(old ? QVideoFrameFormat::ColorSpace_BT601 : QVideoFrameFormat::ColorSpace_BT709);
    format.setColorRange(frame->color_range == AVCOL_RANGE_JPEG ? QVideoFrameFormat::ColorRange_Full : QVideoFrameFormat::ColorRange_Video);
    format.setColorTransfer(QVideoFrameFormat::ColorTransfer_BT709);
    QVideoFrame out(format);
    if (!out.map(QVideoFrame::WriteOnly)) {
        return {};
    }
    for (int plane = 0; plane < (nv12 ? 2 : 3); ++plane) {
        const int lines = plane == 0 ? frame->height : (frame->height + 1) / 2;
        const int half = (frame->width + 1) / 2;
        const int wide = plane == 0 ? frame->width : nv12 ? half * 2 : half;
        for (int y = 0; y < lines; ++y) {
            std::memcpy(out.bits(plane) + qsizetype(y) * out.bytesPerLine(plane), frame->data[plane] + qsizetype(y) * frame->linesize[plane],
                        size_t(std::min(wide, out.bytesPerLine(plane))));
        }
    }
    *black = allBlack(frame->data[0], frame->linesize[0], frame->width, frame->height);
    out.unmap();
    return out;
}
