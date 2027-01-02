#include "textreader.h"

#include <Daemon>
#include <Transaction>

#include <QCollator>
#include <QDir>
#include <QImage>
#include <QLocale>
#include <QProcess>
#include <QProcessEnvironment>
#include <QRegularExpression>
#include <QTimer>

#include <algorithm>
#include <cmath>
#include <memory>

using namespace PackageKit;
using namespace Qt::StringLiterals;

namespace
{
struct Language {
    // As Tesseract names it, and as Qt does.
    const char *code;
    const char *locale;
};
// Wild OS's own languages, and others people are likely to have on screen.
constexpr Language Languages[] = {
    {"afr", "af"},     {"ara", "ar"}, {"aze", "az"}, {"bel", "be"}, {"ben", "bn"},     {"bos", "bs"},     {"bul", "bg"}, {"cat", "ca"},
    {"ces", "cs"},     {"cym", "cy"}, {"dan", "da"}, {"deu", "de"}, {"ell", "el"},     {"eng", "en"},     {"est", "et"}, {"eus", "eu"},
    {"fas", "fa"},     {"fil", "fil"}, {"fin", "fi"}, {"fra", "fr"}, {"gle", "ga"},    {"glg", "gl"},     {"guj", "gu"}, {"heb", "he"},
    {"hin", "hi"},     {"hrv", "hr"}, {"hun", "hu"}, {"hye", "hy"}, {"ind", "id"},     {"isl", "is"},     {"ita", "it"}, {"jpn", "ja"},
    {"kan", "kn"},     {"kat", "ka"}, {"kaz", "kk"}, {"khm", "km"}, {"kor", "ko"},     {"lao", "lo"},     {"lav", "lv"}, {"lit", "lt"},
    {"mal", "ml"},     {"mar", "mr"}, {"mkd", "mk"}, {"mon", "mn"}, {"msa", "ms"},     {"mya", "my"},     {"nep", "ne"}, {"nld", "nl"},
    {"nor", "nb"},     {"pan", "pa"}, {"pol", "pl"}, {"por", "pt"}, {"ron", "ro"},     {"rus", "ru"},     {"sin", "si"}, {"slk", "sk"},
    {"slv", "sl"},     {"spa", "es"}, {"sqi", "sq"}, {"srp", "sr"}, {"srp_latn", "sr_Latn"}, {"swa", "sw"}, {"swe", "sv"}, {"tam", "ta"},
    {"tel", "te"},     {"tha", "th"}, {"tur", "tr"}, {"ukr", "uk"}, {"urd", "ur"},     {"vie", "vi"},     {"chi_sim", "zh_CN"}, {"chi_tra", "zh_TW"},
};

QString nameOf(const Language &language)
{
    const QString code = QString::fromLatin1(language.locale);
    const QLocale locale(code);
    QString name = locale.nativeLanguageName();
    // Qt calls both of them only "Chinese" and "Serbian".
    if (code == "zh_CN"_L1) {
        name = u"简体中文"_s;
    } else if (code == "zh_TW"_L1) {
        name = u"繁體中文"_s;
    } else if (code == "sr_Latn"_L1) {
        name = u"srpski (latinica)"_s;
    } else if (code == "es"_L1) {
        name = u"Español"_s;
    } else if (code == "en"_L1) {
        name = u"English"_s;
    }
    if (name.isEmpty()) {
        name = QLocale::languageToString(locale.language());
    }
    return locale.toUpper(name.left(1)) + name.mid(1);
}

QStringList dataFolders()
{
    if (qEnvironmentVariableIsSet("TESSDATA_PREFIX")) {
        return {qEnvironmentVariable("TESSDATA_PREFIX")};
    }
    const QDir root(u"/usr/share/tesseract-ocr"_s);
    QStringList folders;
    const QStringList versions = root.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString &version : versions) {
        folders.append(root.filePath(version) + u"/tessdata"_s);
    }
    return folders;
}
}

TextReader::~TextReader() = default;

QStringList TextReader::here()
{
    QStringList found;
    const QStringList folders = dataFolders();
    for (const QString &folder : folders) {
        const QStringList files = QDir(folder).entryList({u"*.traineddata"_s}, QDir::Files);
        for (const QString &file : files) {
            found.append(file.chopped(12));
        }
    }
    found.removeDuplicates();
    return found;
}

QStringList TextReader::codes(const QStringList &here, const QStringList &uiLanguages)
{
    QStringList wanted;
    // Only languages: Tesseract's own pack for which way up a page is, and
    // ones for a whole script, sit in the same folder.
    for (const Language &language : Languages) {
        const QString code = QString::fromLatin1(language.code);
        if (here.contains(code)) {
            wanted.append(code);
        }
    }
    const auto rank = [&uiLanguages](const QString &code) {
        for (const Language &language : Languages) {
            if (code != QLatin1String(language.code)) {
                continue;
            }
            const QString locale = QString::fromLatin1(language.locale).replace(u'_', u'-');
            for (qsizetype i = 0; i < uiLanguages.size(); ++i) {
                if (uiLanguages[i] == locale || uiLanguages[i].startsWith(locale + u'-')) {
                    return i;
                }
            }
        }
        return uiLanguages.size();
    };
    std::stable_sort(wanted.begin(), wanted.end(), [&rank](const QString &a, const QString &b) {
        return rank(a) < rank(b);
    });
    return wanted;
}

QString TextReader::tidy(const QString &text)
{
    QString out = text;
    out.remove(u'\f');
    // It puts a space between characters that are written without one.
    static const QRegularExpression apart(
        u"(?<=[\\p{Han}\\p{Hiragana}\\p{Katakana}\\x{3000}-\\x{303F}\\x{FF00}-\\x{FFEF}]) (?=[\\p{Han}\\p{Hiragana}\\p{Katakana}\\x{3000}-\\x{303F}\\x{FF00}-\\x{FFEF}])"_s,
        QRegularExpression::UseUnicodePropertiesOption);
    out.remove(apart);
    static const QRegularExpression trailing(u"[ \\t]+$"_s, QRegularExpression::MultilineOption);
    out.remove(trailing);
    static const QRegularExpression gaps(u"\\n{3,}"_s);
    out.replace(gaps, u"\n\n"_s);
    return out.trimmed();
}

void TextReader::read(const QImage &image, qreal scale, const Then &then)
{
    const QStringList wanted = codes(here(), QLocale().uiLanguages());
    if (image.isNull() || wanted.isEmpty()) {
        then(false, {});
        return;
    }
    // See-through parts, as round a freeform shape, are paper.
    QImage page(image.size(), QImage::Format_RGB32);
    page.fill(Qt::white);
    {
        QImage solid = image.convertToFormat(QImage::Format_ARGB32_Premultiplied);
        for (int y = 0; y < page.height(); ++y) {
            const auto *from = reinterpret_cast<const QRgb *>(solid.constScanLine(y));
            auto *to = reinterpret_cast<QRgb *>(page.scanLine(y));
            for (int x = 0; x < page.width(); ++x) {
                const int paper = 255 - qAlpha(from[x]);
                to[x] = qRgb(qRed(from[x]) + paper, qGreen(from[x]) + paper, qBlue(from[x]) + paper);
            }
        }
    }
    // Text on a screen is a third of the size Tesseract was taught on. Large
    // pictures grow less, so a whole screen still takes a few seconds.
    constexpr double MostPixels = 36e6;
    const double most = std::sqrt(MostPixels / (double(page.width()) * page.height()));
    const double grow = std::clamp(3.0 / std::max(1.0, scale), 1.0, std::max(1.0, most));
    page = page.convertToFormat(QImage::Format_Grayscale8).scaled(page.size() * grow, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QByteArray sheet = "P5\n" + QByteArray::number(page.width()) + ' ' + QByteArray::number(page.height()) + "\n255\n";
    sheet.reserve(sheet.size() + qsizetype(page.width()) * page.height());
    for (int y = 0; y < page.height(); ++y) {
        sheet.append(reinterpret_cast<const char *>(page.constScanLine(y)), page.width());
    }

    ++m_reading;
    auto *tesseract = new QProcess(this);
    QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
    // More threads than this only wait on each other.
    environment.insert(u"OMP_THREAD_LIMIT"_s, u"2"_s);
    tesseract->setProcessEnvironment(environment);
    const auto done = [this, tesseract, then](bool ok, const QString &text) {
        disconnect(tesseract, nullptr, this, nullptr);
        tesseract->deleteLater();
        --m_reading;
        then(ok, text);
        Q_EMIT idle();
    };
    connect(tesseract, &QProcess::finished, this, [tesseract, done](int code, QProcess::ExitStatus status) {
        const bool ok = status == QProcess::NormalExit && code == 0;
        if (!ok) {
            qWarning("Reading text: %s", tesseract->readAllStandardError().constData());
        }
        done(ok, ok ? tidy(QString::fromUtf8(tesseract->readAllStandardOutput())) : QString());
    });
    connect(tesseract, &QProcess::errorOccurred, this, [done](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            qWarning("Reading text: tesseract is missing");
            done(false, {});
        }
    });
    QTimer::singleShot(90'000, tesseract, &QProcess::kill);
    tesseract->start(u"tesseract"_s, {u"-"_s, u"-"_s, u"-l"_s, wanted.join(u'+'), u"--dpi"_s, u"300"_s});
    tesseract->write(sheet);
    tesseract->closeWriteChannel();
}

QVariantList TextReader::languages() const
{
    const QStringList have = here();
    QVariantList list;
    for (const Language &language : Languages) {
        const QString code = QString::fromLatin1(language.code);
        list.append(QVariantMap{{u"code"_s, code}, {u"name"_s, nameOf(language)}, {u"here"_s, have.contains(code)}});
    }
    QCollator order;
    std::sort(list.begin(), list.end(), [&order](const QVariant &a, const QVariant &b) {
        return order.compare(a.toMap().value(u"name"_s).toString(), b.toMap().value(u"name"_s).toString()) < 0;
    });
    return list;
}

void TextReader::add(const QString &code)
{
    const auto language = std::find_if(std::begin(Languages), std::end(Languages), [&code](const Language &l) {
        return code == QLatin1String(l.code);
    });
    if (language == std::end(Languages) || !m_adding.isEmpty()) {
        return;
    }
    m_adding = nameOf(*language);
    Q_EMIT addingChanged();
    // Without this PackageKit does not ask for the password and refuses at
    // once.
    Daemon::global()->setHints(QStringList{u"interactive=true"_s});
    const QString package = u"tesseract-ocr-"_s + QString(code).replace(u'_', u'-');
    const auto id = std::make_shared<QString>();
    const auto there = std::make_shared<bool>(false);
    Transaction *resolve = Daemon::resolve(package, Transaction::FilterNewest);
    connect(resolve, &Transaction::package, this, [id, there](Transaction::Info info, const QString &found) {
        *there = *there || info == Transaction::InfoInstalled;
        *id = found;
    });
    connect(resolve, &Transaction::finished, this, [this, id, there] {
        if (*there || id->isEmpty()) {
            endAdding(*there ? u"added"_s : u"failed"_s);
            return;
        }
        Transaction *install = Daemon::installPackages({*id}, Transaction::TransactionFlagOnlyTrusted);
        const auto refused = std::make_shared<bool>(false);
        connect(install, &Transaction::errorCode, this, [refused](Transaction::Error error) {
            *refused = *refused || error == Transaction::ErrorNotAuthorized || error == Transaction::ErrorTransactionCancelled;
        });
        connect(install, &Transaction::finished, this, [this, refused](Transaction::Exit status) {
            endAdding(status == Transaction::ExitSuccess ? u"added"_s : *refused || status == Transaction::ExitCancelled ? u"cancelled"_s : u"failed"_s);
        });
    });
}

void TextReader::endAdding(const QString &state)
{
    const QString name = std::exchange(m_adding, QString());
    Q_EMIT addingChanged();
    Q_EMIT languagesChanged();
    Q_EMIT added(name, state);
    Q_EMIT idle();
}
