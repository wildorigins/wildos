#include "themefile.h"

#include <KZip>

#include <QBuffer>
#include <QColorSpace>
#include <QFile>
#include <QFileInfo>
#include <QImageReader>
#include <QJsonDocument>
#include <QRegularExpression>

#include <cmath>
#include <memory>

namespace
{
constexpr qint64 largestFile = 60 * 1024 * 1024;
constexpr qint64 largestText = 64 * 1024;
constexpr qint64 largestPicture = 40 * 1024 * 1024;
const QSize largestSize(3840, 3840);
const QString textEntry = QStringLiteral("theme.json");
const QString pictureEntry = QStringLiteral("wallpaper.jpg");

QString oneOf(const QJsonValue &value, const QStringList &allowed, const QString &otherwise)
{
    return allowed.contains(value.toString()) ? value.toString() : otherwise;
}

QColor plainColour(const QJsonValue &value)
{
    static const QRegularExpression hex(QStringLiteral("^#[0-9A-Fa-f]{6}$"));
    return hex.match(value.toString()).hasMatch() ? QColor(value.toString()) : QColor();
}

QImage decode(QIODevice *device)
{
    QImageReader reader(device);
    reader.setAutoTransform(true);
    reader.setDecideFormatFromContent(true);
    static const QList<QByteArray> formats{"jpeg", "png", "webp"};
    const QSize size = reader.size();
    if (!formats.contains(reader.format()) || !size.isValid() || qint64(size.width()) * size.height() > 120'000'000) {
        return {};
    }
    if (size.width() > largestSize.width() || size.height() > largestSize.height()) {
        reader.setScaledSize(size.scaled(largestSize, Qt::KeepAspectRatio));
    }
    return reader.read();
}
}

ThemeFile::Choices ThemeFile::fromJson(const QJsonObject &o)
{
    Choices c;
    QString name = o.value(QStringLiteral("name")).toString();
    static const QRegularExpression unprintable(QStringLiteral("[\\p{C}\\s]+"));
    c.name = name.replace(unprintable, QStringLiteral(" ")).trimmed().left(40).trimmed();
    static const QRegularExpression plain(QStringLiteral("^[a-z0-9-]{1,40}$"));
    const QString base = o.value(QStringLiteral("base")).toString();
    if (plain.match(base).hasMatch()) {
        c.base = base;
    }
    c.light = o.value(QStringLiteral("mode")).toString() == QLatin1String("light");
    c.shell = oneOf(o.value(QStringLiteral("taskbarMode")), {QStringLiteral("light"), QStringLiteral("dark")}, QString());
    c.accent = plainColour(o.value(QStringLiteral("accent")));
    c.taskbarBackground = o.value(QStringLiteral("taskbarBackground")).toBool(true);
    c.taskbarTransparency = qBound(0, o.value(QStringLiteral("taskbarTransparency")).toInt(50), 100);
    c.transparency = o.value(QStringLiteral("transparency")).toBool(true);
    const QJsonObject glow = o.value(QStringLiteral("underglow")).toObject();
    c.underglow = glow.value(QStringLiteral("on")).toBool();
    c.underglowColour = oneOf(glow.value(QStringLiteral("colour")), {QStringLiteral("accent"), QStringLiteral("custom"), QStringLiteral("rgb")}, c.underglowColour);
    c.underglowCustom = plainColour(glow.value(QStringLiteral("custom")));
    c.underglowEffect = c.underglowColour == QLatin1String("rgb")
        ? QStringLiteral("flowing")
        : oneOf(glow.value(QStringLiteral("effect")), {QStringLiteral("steady"), QStringLiteral("breathing")}, QStringLiteral("steady"));
    static const QRegularExpression wallpaper(QStringLiteral("^WildOS[A-Za-z0-9-]{0,60}$"));
    const QString paper = o.value(QStringLiteral("wallpaper")).toString();
    if (wallpaper.match(paper).hasMatch()) {
        c.wallpaperName = paper;
    }
    return c;
}

QJsonObject ThemeFile::toJson(const Choices &c)
{
    QJsonObject glow{
        {QStringLiteral("on"), c.underglow},
        {QStringLiteral("colour"), c.underglowColour},
        {QStringLiteral("effect"), c.underglowEffect},
    };
    if (c.underglowCustom.isValid()) {
        glow.insert(QStringLiteral("custom"), c.underglowCustom.name());
    }
    QJsonObject o{
        {QStringLiteral("version"), 1},
        {QStringLiteral("name"), c.name},
        {QStringLiteral("base"), c.base},
        {QStringLiteral("mode"), c.light ? QStringLiteral("light") : QStringLiteral("dark")},
        {QStringLiteral("taskbarBackground"), c.taskbarBackground},
        {QStringLiteral("taskbarTransparency"), c.taskbarTransparency},
        {QStringLiteral("transparency"), c.transparency},
        {QStringLiteral("underglow"), glow},
    };
    if (c.accent.isValid()) {
        o.insert(QStringLiteral("accent"), c.accent.name());
    }
    if (!c.shell.isEmpty()) {
        o.insert(QStringLiteral("taskbarMode"), c.shell);
    }
    if (!c.wallpaperName.isEmpty()) {
        o.insert(QStringLiteral("wallpaper"), c.wallpaperName);
    }
    return o;
}

QJsonObject ThemeFile::full(const QString &id, const Choices &c, const QJsonObject &base, const QString &wallpaper)
{
    const QString mode = c.light ? QStringLiteral("light") : QStringLiteral("dark");
    QJsonObject o{
        {QStringLiteral("id"), id},
        {QStringLiteral("name"), c.name},
        {QStringLiteral("mode"), mode},
        {QStringLiteral("wallpaper"), wallpaper},
        {QStringLiteral("underglow"), c.underglow},
        {QStringLiteral("choices"), toJson(c)},
    };
    // The glass and the Plasma style belong to one mode.
    if (base.value(QStringLiteral("mode")).toString() == mode) {
        for (const char *key : {"glass", "panelGlass", "taskbarGlass", "desktopTheme"}) {
            const QJsonValue value = base.value(QLatin1String(key));
            if (!value.isUndefined()) {
                o.insert(QLatin1String(key), value);
            }
        }
    }
    const QJsonObject baseAccent = base.value(QStringLiteral("accent")).toObject();
    const QColor theirs(baseAccent.value(QStringLiteral("colour")).toString());
    const QColor accent = c.accent.isValid() ? c.accent : theirs;
    if (accent == theirs) {
        // The text colours were picked for this accent; WildOS.UI works them
        // out for any other.
        o.insert(QStringLiteral("accent"), baseAccent);
        for (const char *key : {"textOnAccent", "accentText"}) {
            const QJsonValue value = base.value(QLatin1String(key));
            if (!value.isUndefined()) {
                o.insert(QLatin1String(key), value);
            }
        }
    } else {
        o.insert(QStringLiteral("accent"), QJsonObject{{QStringLiteral("colour"), accent.name()}});
    }
    if (base.value(QStringLiteral("wallpaper")).toString() == wallpaper && base.contains(QStringLiteral("wallpaperPlugin"))) {
        o.insert(QStringLiteral("wallpaperPlugin"), base.value(QStringLiteral("wallpaperPlugin")));
    }
    return o;
}

QImage ThemeFile::fitted(const QImage &picture)
{
    QImage out = picture;
    if (out.width() > largestSize.width() || out.height() > largestSize.height()) {
        out = out.scaled(largestSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
    // A new image, as text and dates from the camera travel with a copy.
    QImage clean(out.size(), QImage::Format_RGB32);
    clean.fill(Qt::black);
    clean.setColorSpace(out.colorSpace());
    const QImage opaque = out.convertToFormat(QImage::Format_ARGB32_Premultiplied);
    for (int y = 0; y < opaque.height(); ++y) {
        const auto *from = reinterpret_cast<const QRgb *>(opaque.constScanLine(y));
        auto *to = reinterpret_cast<QRgb *>(clean.scanLine(y));
        for (int x = 0; x < opaque.width(); ++x) {
            to[x] = from[x] | 0xff000000;
        }
    }
    return clean;
}

QImage ThemeFile::readPicture(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? decode(&file) : QImage();
}

bool ThemeFile::write(const QString &path, const Shared &theme)
{
    KZip zip(path);
    if (!zip.open(QIODevice::WriteOnly)) {
        return false;
    }
    bool ok = zip.writeFile(textEntry, QJsonDocument(toJson(theme.choices)).toJson());
    if (ok && !theme.wallpaper.isNull()) {
        QByteArray bytes;
        QBuffer buffer(&bytes);
        buffer.open(QIODevice::WriteOnly);
        ok = fitted(theme.wallpaper).save(&buffer, "JPEG", 92);
        zip.setCompression(KZip::NoCompression);
        ok = ok && zip.writeFile(pictureEntry, bytes);
    }
    return zip.close() && ok;
}

bool ThemeFile::read(const QString &path, Shared *theme)
{
    if (QFileInfo(path).size() > largestFile) {
        return false;
    }
    KZip zip(path);
    if (!zip.open(QIODevice::ReadOnly)) {
        return false;
    }
    const KArchiveFile *text = zip.directory()->file(textEntry);
    if (!text || text->size() > largestText) {
        return false;
    }
    // Read through a device and cut off at the limit: a zip can say one size
    // and hold another.
    const std::unique_ptr<QIODevice> words(text->createDevice());
    if (!words) {
        return false;
    }
    const QJsonDocument document = QJsonDocument::fromJson(words->read(largestText));
    if (!document.isObject()) {
        return false;
    }
    theme->choices = fromJson(document.object());
    if (theme->choices.name.isEmpty() || !theme->choices.accent.isValid()) {
        return false;
    }
    const KArchiveFile *picture = zip.directory()->file(pictureEntry);
    if (picture && picture->size() <= largestPicture) {
        const std::unique_ptr<QIODevice> device(picture->createDevice());
        QByteArray bytes = device ? device->read(largestPicture) : QByteArray();
        QBuffer buffer(&bytes);
        buffer.open(QIODevice::ReadOnly);
        theme->wallpaper = decode(&buffer);
    }
    return true;
}

QColor ThemeFile::inkOn(const QColor &colour)
{
    const auto linear = [](qreal v) {
        return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4);
    };
    const qreal light = 0.2126 * linear(colour.redF()) + 0.7152 * linear(colour.greenF()) + 0.0722 * linear(colour.blueF());
    return light > 0.18 ? QColor(0x10, 0x12, 0x16) : QColor(Qt::white);
}
