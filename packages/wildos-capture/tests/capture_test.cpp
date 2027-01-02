// The parts of Capture that can be checked without a screen: the microphone
// list, the sound level and what Copy text does with what Tesseract says.
#include "../src/audioinputs.h"
#include "../src/soundlevel.h"
#include "../src/textreader.h"

#include <QCoreApplication>
#include <QTemporaryDir>

#include <cstdio>

using namespace Qt::StringLiterals;

static int failed = 0;
#define CHECK(what) \
    do { \
        const bool ok = (what); \
        std::printf("%s  %s\n", ok ? "ok    " : "FAILED", #what); \
        failed += !ok; \
    } while (false)

static void append(const QString &path, int samples, qint16 loudest)
{
    QFile file(path);
    (void)file.open(QIODevice::Append);
    QByteArray sound;
    for (int i = 0; i < samples; ++i) {
        const qint16 value = i % 2 ? loudest : -loudest;
        sound.append(reinterpret_cast<const char *>(&value), 2);
    }
    file.write(sound);
}

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);

    const QString nodes = u"	id 53, type PipeWire:Interface:Node/3\n"
                          " 		node.description = \"Built-in Speakers\"\n"
                          " 		node.name = \"alsa_output.pci\"\n"
                          " 		media.class = \"Audio/Sink\"\n"
                          "	id 54, type PipeWire:Interface:Node/3\n"
                          " 		node.description = \"Yeti \"Blue\" = Stereo\"\n"
                          " 		node.name = \"alsa_input.usb-Blue\"\n"
                          " 		priority.session = \"2009\"\n"
                          " 		media.class = \"Audio/Source\"\n"
                          "	id 60, type PipeWire:Interface:Node/3\n"
                          " 		node.name = \"bluez_input.AA\"\n"
                          " 		media.class = \"Audio/Source/Virtual\"\n"
                          "	id 61, type PipeWire:Interface:Node/3\n"
                          " 		node.name = \"Stream\"\n"
                          " 		media.class = \"Stream/Input/Audio\"\n"_s;
    const QVariantList list = AudioInputs::parseNodes(nodes);
    CHECK(list.size() == 2);
    CHECK(list.value(0).toMap().value(u"id"_s) == u"bluez_input.AA"_s);
    CHECK(list.value(0).toMap().value(u"name"_s) == u"bluez_input.AA"_s);
    CHECK(list.value(1).toMap().value(u"name"_s) == u"Yeti \"Blue\" = Stereo"_s);
    CHECK(list.value(1).toMap().value(u"priority"_s).toInt() == 2009);
    CHECK(list.value(0).toMap().value(u"priority"_s).toInt() == 0);
    CHECK(AudioInputs::parseNodes(QString()).isEmpty());
    CHECK(AudioInputs::parseDefault(u"update: id:0 key:'default.audio.source' value:'{\"name\":\"alsa_input.usb-Blue\"}' type:'Spa:String:JSON'"_s)
          == u"alsa_input.usb-Blue"_s);
    CHECK(AudioInputs::parseDefault(u"Found \"default\" metadata 40"_s).isEmpty());

    CHECK(SoundLevel::step(0) == 0);
    CHECK(SoundLevel::step(100) == 0);
    CHECK(SoundLevel::step(300) == 1);
    CHECK(SoundLevel::step(32767) == 4);
    QTemporaryDir folder;
    const QString wav = folder.filePath(u"a.wav"_s);
    SoundLevel level(wav);
    CHECK(level.read() == 0);
    append(wav, 22, 32000);
    CHECK(level.read() == 0); // The header alone is no sound.
    append(wav, 24000, 20000);
    CHECK(level.read() == 4);
    append(wav, 24000, 0);
    CHECK(level.read() == 0);
    append(wav, 24000, 1000);
    CHECK(level.read() == 2);
    // The microphone was unplugged, so nothing more is written.
    CHECK(level.read() == 0);
    // Long gaps read only the end.
    append(wav, 200000, 20000);
    append(wav, 96000, 0);
    CHECK(level.read() == 0);

    CHECK(TextReader::codes({u"osd"_s, u"eng"_s, u"rus"_s, u"deu"_s}, {u"de-DE"_s, u"de"_s}) == QStringList({u"deu"_s, u"eng"_s, u"rus"_s}));
    CHECK(TextReader::codes({u"eng"_s, u"chi_tra"_s, u"chi_sim"_s}, {u"zh-TW"_s}).first() == u"chi_tra"_s);
    CHECK(TextReader::codes({u"osd"_s}, {u"en-GB"_s}).isEmpty());
    CHECK(TextReader::tidy(u"  one  \n\n\n\ntwo \n\f"_s) == u"one\n\ntwo"_s);
    CHECK(TextReader::tidy(u"网 络 和 Internet 设 置。 好"_s) == u"网络和 Internet 设置。好"_s);
    CHECK(TextReader::tidy(u"two words"_s) == u"two words"_s);
    CHECK(TextReader::tidy(u" \n \f"_s).isEmpty());

    std::printf("%s\n", failed ? "FAILED" : "all passed");
    return failed > 0;
}
