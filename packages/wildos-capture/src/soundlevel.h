#pragma once

#include <QFile>

// How loud the end of a WAV file still being written is. pw-record writes
// the recording's sound to one anyway, so the level costs a short read of it
// and says what really reaches the recording.
class SoundLevel
{
public:
    explicit SoundLevel(const QString &path)
        : m_file(path)
    {
    }

    // 0 for silence to 4 for loud, from the loudest moment of the last second.
    int read();

    static int step(int peak);

private:
    QFile m_file;
    qint64 m_seen = 0;
};
