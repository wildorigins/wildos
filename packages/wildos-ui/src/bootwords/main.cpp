// boot-words FOLDER: the sentences of the start-up screen, the disk unlock
// prompt and the shutdown screen in the computer's language, as pictures.
//
// Plymouth draws neither text nor most of the world's scripts inside the
// initramfs, so wildos-branding ships its words drawn at package build
// (tools/render-boot-assets.py), in English. Doing the same for every
// language would add 12 MB, and the build has no fonts for half of them, so
// this draws the one in use on the PC itself, when the language changes.
// Canvases, baselines and colours are the ones in render-boot-assets.py;
// change them there and here together.
//
// Writes FOLDER/s080 ... FOLDER/s240, and nothing for English.
//
// boot-words --layouts FOLDER LAYOUT:VARIANT...: the names of the keyboard
// layouts the unlock prompt offers, numbered from 0 in that order, each in
// the list's size (N.png), dimmed beside "Change keyboard layout" (N-m.png)
// and for the corner (N-s.png). wildos-branding's 94wildos-unlock runs it
// while the start-up files are made.

#include "uilanguage.h"

#include <QDir>
#include <QFile>
#include <QFontMetricsF>
#include <QGuiApplication>
#include <QHash>
#include <QImage>
#include <QPainter>
#include <QPainterPath>
#include <QTranslator>
#include <QXmlStreamReader>
#include <QtMath>

#include <cstdio>

namespace
{
struct Words {
    const char *file;
    const char *text;
    QRectF canvas;
    qreal size;
    qreal top;
    qreal opacity;
    bool lock;
};

const QRectF prompt(-200, -35, 400, 25);

// The shutdown screen's line and the quieter one under it.
const QRectF ending(-200, 90, 400, 30);
const QRectF reason(-200, 120, 400, 25);

const Words sentences[] = {
    {"status-i", QT_TRANSLATE_NOOP("BootScreen", "Starting securely"), {-100, 100, 200, 25}, 14, 102, 0.85, false},
    {"status-u", QT_TRANSLATE_NOOP("BootScreen", "Starting securely"), {-100, 95, 200, 25}, 14, 98, 0.85, false},
    {"prompt", QT_TRANSLATE_NOOP("BootScreen", "Enter your disk password to start"), prompt, 14, -31, 0.85, false},
    {"prompt-retry", QT_TRANSLATE_NOOP("BootScreen", "That password did not work. Try again."), prompt, 14, -31, 0.85, false},
    {"prompt-pin", QT_TRANSLATE_NOOP("BootScreen", "Enter your PIN to start"), prompt, 14, -31, 0.85, false},
    {"prompt-pin-retry", QT_TRANSLATE_NOOP("BootScreen", "That PIN did not work. Try again."), prompt, 14, -31, 0.85, false},
    {"prompt-key", QT_TRANSLATE_NOOP("BootScreen", "Enter your security key's PIN"), prompt, 14, -31, 0.85, false},
    {"prompt-key-retry", QT_TRANSLATE_NOOP("BootScreen", "That PIN did not work. Try again."), prompt, 14, -31, 0.85, false},
    {"prompt-touch", QT_TRANSLATE_NOOP("BootScreen", "Touch your security key"), prompt, 14, -31, 0.85, false},
    {"prompt-lockdown", QT_TRANSLATE_NOOP("BootScreen", "Enter your lockdown password"), prompt, 14, -31, 0.85, false},
    {"prompt-lockdown-retry", QT_TRANSLATE_NOOP("BootScreen", "That password did not work. Try again."), prompt, 14, -31, 0.85, false},
    {"prompt-begin", QT_TRANSLATE_NOOP("BootScreen", "Enter your new disk password to start encrypting"), prompt, 14, -31, 0.85, false},
    {"prompt-begin-retry", QT_TRANSLATE_NOOP("BootScreen", "That password did not work. Try again."), prompt, 14, -31, 0.85, false},
    {"hint-begin", QT_TRANSLATE_NOOP("BootScreen", "Leave it empty to start without encrypting"), {-200, 70, 400, 20}, 12, 74, 0.786, false},
    {"hint", QT_TRANSLATE_NOOP("BootScreen", "Your files are encrypted until this is entered"), {-200, 70, 400, 20}, 12, 74, 0.786, true},
    {"hint-forgotten", QT_TRANSLATE_NOOP("BootScreen", "Forgotten it? Press Esc to use your recovery key"), {-200, 70, 400, 20}, 12, 74, 0.786, false},
    {"hint-recovery", QT_TRANSLATE_NOOP("BootScreen", "The long key you saved when you protected this PC"), {-200, 70, 400, 20}, 12, 74, 0.786, false},
    {"prompt-other", QT_TRANSLATE_NOOP("BootScreen", "Other ways to start"), prompt, 14, -31, 0.85, false},
    {"prompt-layout", QT_TRANSLATE_NOOP("BootScreen", "Keyboard layout"), prompt, 14, -31, 0.85, false},
    {"prompt-recovery", QT_TRANSLATE_NOOP("BootScreen", "Enter your recovery key"), prompt, 14, -31, 0.85, false},
    {"prompt-recovery-retry", QT_TRANSLATE_NOOP("BootScreen", "That key did not work. Try again."), prompt, 14, -31, 0.85, false},
    {"ending-shutdown", QT_TRANSLATE_NOOP("BootScreen", "Shutting down"), ending, 17, 93, 1, false},
    {"ending-restart", QT_TRANSLATE_NOOP("BootScreen", "Restarting"), ending, 17, 93, 1, false},
    {"ending-firmware", QT_TRANSLATE_NOOP("BootScreen", "Restarting to firmware settings"), ending, 17, 93, 1, false},
    {"ending-menu", QT_TRANSLATE_NOOP("BootScreen", "Restarting to the boot menu"), ending, 17, 93, 1, false},
    {"ending-program", QT_TRANSLATE_NOOP("BootScreen", "Waiting for a program to close"), reason, 13, 126, 0.72, false},
    {"ending-updating", QT_TRANSLATE_NOOP("BootScreen", "Installing updates. Keep your PC on"), reason, 13, 126, 0.72, false},
    {"ending-slow", QT_TRANSLATE_NOOP("BootScreen", "This is taking longer than usual"), reason, 13, 126, 0.72, false},
};

// The labels beside the keys, in the corner and in the list: each picture is
// as wide as its words, up to the width there is for it.
struct Label {
    const char *file;
    const char *text;
    qreal size;
    qreal opacity;
    qreal room;
};

constexpr qreal small = 12.5;
constexpr qreal row = 14;
constexpr qreal muted = 0.786;

const Label labels[] = {
    {"label-caps", QT_TRANSLATE_NOOP("BootScreen", "Caps Lock is on"), small, 1, 330},
    {"label-show", QT_TRANSLATE_NOOP("BootScreen", "Show what you typed"), small, muted, 330},
    {"label-hide", QT_TRANSLATE_NOOP("BootScreen", "Hide what you typed"), small, muted, 330},
    {"label-other", QT_TRANSLATE_NOOP("BootScreen", "Other ways to start"), small, muted, 330},
    {"label-back", QT_TRANSLATE_NOOP("BootScreen", "Back"), small, muted, 330},
    {"label-unlock", QT_TRANSLATE_NOOP("BootScreen", "Unlock"), small, muted, 330},
    {"label-password", QT_TRANSLATE_NOOP("BootScreen", "Back to password"), small, muted, 330},
    {"menu-recovery", QT_TRANSLATE_NOOP("BootScreen", "Use your recovery key"), row, 1, 275},
    {"menu-layout", QT_TRANSLATE_NOOP("BootScreen", "Change keyboard layout"), row, 1, 170},
    {"menu-restart", QT_TRANSLATE_NOOP("BootScreen", "Restart"), row, 1, 275},
    {"menu-shutdown", QT_TRANSLATE_NOOP("BootScreen", "Shut down"), row, 1, 275},
    {"menu-inuse", QT_TRANSLATE_NOOP("BootScreen", "In use"), row, muted, 90},
};
constexpr qreal labelHeight = 20;

constexpr qreal scales[] = {0.8, 1.0, 1.2, 1.6, 2.0, 2.4};

// The padlock before the hint, 14 pixels of a 24 unit icon.
constexpr qreal lockWidth = 22;

void drawLock(QPainter &p, qreal x, qreal y)
{
    p.save();
    p.translate(x, y);
    p.scale(14.0 / 24, 14.0 / 24);
    p.setPen(QPen(QColor(0x8f, 0xb4, 0xff), 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(QRectF(5, 11, 14, 10), 2, 2);
    QPainterPath shackle(QPointF(8, 11));
    shackle.lineTo(8, 8);
    shackle.arcTo(QRectF(8, 4, 8, 8), 180, -180);
    shackle.lineTo(16, 11);
    p.drawPath(shackle);
    p.restore();
}

QImage draw(const Words &words, const QString &text, qreal scale)
{
    QImage image(qRound(words.canvas.width() * scale), qRound(words.canvas.height() * scale), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter p(&image);
    p.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    p.scale(scale, scale);
    p.translate(-words.canvas.topLeft());

    QFont font(QStringLiteral("Albert Sans"));
    font.setHintingPreference(QFont::PreferNoHinting);
    font.setLetterSpacing(QFont::AbsoluteSpacing, -0.006 * words.size);
    const qreal before = words.lock ? lockWidth : 0;
    // A sentence longer than its canvas is set smaller rather than cut.
    qreal size = words.size;
    qreal width = 0;
    for (;; size -= 0.5) {
        // Painted at the scale, so the size stays in artboard pixels.
        font.setPixelSize(100);
        width = QFontMetricsF(font).horizontalAdvance(text) * size / 100;
        if (before + width <= words.canvas.width() - 2 || size <= 7)
            break;
    }
    const qreal baseline = words.top + words.size * 0.95 + (qRound(words.size * 1.2) - words.size * 1.2) / 2;
    const bool rightToLeft = text.isRightToLeft();
    const qreal left = -(before + width) / 2;
    if (words.lock)
        drawLock(p, rightToLeft ? left + width + before - 14 : left, words.top + (qRound(words.size * 1.2) - 14) / 2.0);

    p.setPen(QColor::fromRgbF(1, 1, 1, words.opacity));
    p.translate(rightToLeft ? left : left + before, baseline);
    p.scale(size / 100, size / 100);
    p.setFont(font);
    p.drawText(QPointF(0, 0), text);
    return image;
}

QImage drawLabel(const QString &text, qreal size, qreal opacity, qreal room, qreal scale)
{
    QFont font(QStringLiteral("Albert Sans"));
    font.setHintingPreference(QFont::PreferNoHinting);
    font.setPixelSize(100);
    font.setLetterSpacing(QFont::AbsoluteSpacing, -0.6);
    const QFontMetricsF metrics(font);
    const QString shown = metrics.elidedText(text, Qt::ElideRight, room * 100 / qMax(9.0, size * 0.72));
    const qreal drawn = qMin(size, room * 100 / metrics.horizontalAdvance(shown));
    const qreal width = metrics.horizontalAdvance(shown) * drawn / 100;

    QImage image(qCeil(width * scale) + 1, qRound(labelHeight * scale), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter p(&image);
    p.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    p.scale(scale, scale);
    p.setPen(QColor::fromRgbF(1, 1, 1, opacity));
    const qreal line = qRound(size * 1.2);
    p.translate(0, (labelHeight - line) / 2 + size * 0.95 + (line - size * 1.2) / 2);
    p.scale(drawn / 100, drawn / 100);
    p.setFont(font);
    p.drawText(QPointF(0, 0), shown);
    return image;
}

QString scaleFolder(const QDir &out, qreal scale)
{
    const QString folder = out.filePath(QStringLiteral("s%1").arg(qRound(scale * 100), 3, 10, QLatin1Char('0')));
    return QDir().mkpath(folder) ? folder + QLatin1Char('/') : QString();
}

// "gb:" to "English (UK)", as Settings > Keyboard names them.
QHash<QString, QString> layoutNames()
{
    QHash<QString, QString> names;
    QFile file(QStringLiteral("/usr/share/X11/xkb/rules/evdev.xml"));
    if (!file.open(QIODevice::ReadOnly))
        return names;
    QXmlStreamReader xml(&file);
    QString layout;
    QString name;
    bool inLayouts = false;
    bool inVariant = false;
    while (!xml.atEnd()) {
        xml.readNext();
        if (xml.isEndElement() && xml.name() == QLatin1String("layoutList"))
            break;
        if (!xml.isStartElement())
            continue;
        const auto tag = xml.name();
        if (tag == QLatin1String("layoutList")) {
            inLayouts = true;
        } else if (tag == QLatin1String("layout")) {
            inVariant = false;
        } else if (tag == QLatin1String("variant")) {
            inVariant = true;
        } else if (inLayouts && tag == QLatin1String("name")) {
            name = xml.readElementText();
            if (!inVariant)
                layout = name;
        } else if (inLayouts && tag == QLatin1String("description")) {
            names.insert(layout + QLatin1Char(':') + (inVariant ? name : QString()), xml.readElementText());
        }
    }
    return names;
}

int drawLayouts(const QDir &out, const QStringList &layouts)
{
    const QHash<QString, QString> names = layoutNames();
    for (const qreal scale : scales) {
        const QString folder = scaleFolder(out, scale);
        if (folder.isEmpty())
            return 1;
        for (int i = 0; i < layouts.size(); ++i) {
            const QString text = names.value(layouts.at(i), layouts.at(i).section(QLatin1Char(':'), 0, 0));
            const QString file = folder + QString::number(i);
            if (!drawLabel(text, row, 1, 210, scale).save(file + QStringLiteral(".png"))
                || !drawLabel(text, row, muted, 105, scale).save(file + QStringLiteral("-m.png"))
                || !drawLabel(text, small, muted, 220, scale).save(file + QStringLiteral("-s.png"))) {
                std::fprintf(stderr, "boot-words: could not write %s\n", qPrintable(folder));
                return 1;
            }
        }
    }
    return 0;
}
}

int main(int argc, char *argv[])
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QGuiApplication app(argc, argv);
    const QStringList arguments = app.arguments();
    if (arguments.size() > 3 && arguments.at(1) == QLatin1String("--layouts"))
        return drawLayouts(QDir(arguments.at(2)), arguments.mid(3));
    if (arguments.size() != 2) {
        std::fputs("usage: boot-words FOLDER\n       boot-words --layouts FOLDER LAYOUT:VARIANT...\n", stderr);
        return 2;
    }

    const QString translations = UiLanguage::directory();
    QTranslator translator;
    bool found = false;
    for (const QString &code : UiLanguage::codes(UiLanguage::chosen())) {
        if (translator.load(translations + QStringLiteral("/wildos-ui_") + code + QStringLiteral(".qm"))) {
            found = true;
            break;
        }
    }
    if (!found)
        return 0;

    const QDir out(arguments.at(1));
    for (const qreal scale : scales) {
        const QString folder = scaleFolder(out, scale);
        if (folder.isEmpty())
            return 1;
        for (const Words &words : sentences) {
            const QString text = translator.translate("BootScreen", words.text);
            if (text.isEmpty())
                continue;
            if (!draw(words, text, scale).save(folder + QLatin1String(words.file) + QStringLiteral(".png"))) {
                std::fprintf(stderr, "boot-words: could not write %s\n", qPrintable(folder));
                return 1;
            }
        }
        for (const Label &label : labels) {
            const QString text = translator.translate("BootScreen", label.text);
            if (!text.isEmpty() && !drawLabel(text, label.size, label.opacity, label.room, scale).save(folder + QLatin1String(label.file) + QStringLiteral(".png"))) {
                std::fprintf(stderr, "boot-words: could not write %s\n", qPrintable(folder));
                return 1;
            }
        }
    }
    return 0;
}
