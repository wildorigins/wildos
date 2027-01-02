#include "soundlevel.h"

#include <QtEndian>

#include <algorithm>
#include <cstdlib>

int SoundLevel::step(int peak)
{
    // 16-bit peaks at about -48, -36, -24 and -12 dB. A quiet room stays
    // under the first.
    return peak < 130 ? 0 : peak < 520 ? 1 : peak < 2070 ? 2 : peak < 8230 ? 3 : 4;
}

int SoundLevel::read()
{
    constexpr qint64 Header = 44;
    // A second of 48 kHz stereo.
    constexpr qint64 Most = 192000;
    int peak = 0;
    if (m_file.isOpen() || m_file.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        const qint64 size = (m_file.size() - Header) / 2 * 2 + Header;
        if (size > Header && size > m_seen) {
            m_file.seek(std::max({Header, m_seen, size - Most}));
            const QByteArray end = m_file.read(size - m_file.pos());
            for (qsizetype i = 0; i + 1 < end.size(); i += 2) {
                peak = std::max(peak, std::abs(int(qFromLittleEndian<qint16>(end.constData() + i))));
            }
            m_seen = size;
        }
    }
    return step(peak);
}
