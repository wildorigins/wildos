#include "protectprint.h"

#include <QFontDatabase>
#include <QPainter>
#include <QPrintDialog>
#include <QPrinter>

ProtectPrint::ProtectPrint(QObject *parent)
    : QObject(parent)
{
}

bool ProtectPrint::print(const QString &title, const QStringList &lines, const QString &key, const QStringList &qr)
{
    QPrinter printer(QPrinter::HighResolution);
    printer.setDocName(title);
    QPrintDialog dialog(&printer);
    dialog.setWindowTitle(tr("Print"));
    if (dialog.exec() != QDialog::Accepted)
        return false;

    QPainter painter;
    if (!painter.begin(&printer))
        return false;

    const qreal dpi = printer.resolution();
    const auto mm = [dpi](qreal v) { return v * dpi / 25.4; };
    const qreal width = printer.pageLayout().paintRectPixels(printer.resolution()).width();
    qreal y = 0;

    const auto block = [&](const QFont &font, const QString &text, qreal gapAfter) {
        painter.setFont(font);
        const QRectF bounds = painter.boundingRect(QRectF(0, y, width, 1e6), Qt::AlignLeft | Qt::TextWordWrap, text);
        painter.drawText(bounds, Qt::AlignLeft | Qt::TextWordWrap, text);
        y = bounds.bottom() + gapAfter;
    };

    QFont heading(QStringLiteral("Albert Sans"));
    heading.setPointSizeF(18);
    heading.setWeight(QFont::DemiBold);
    block(heading, title, mm(6));

    QFont body(QStringLiteral("Albert Sans"));
    body.setPointSizeF(11);
    for (const QString &line : lines)
        block(body, line, mm(3));

    if (!key.isEmpty()) {
        QFont fixed = QFontDatabase::systemFont(QFontDatabase::FixedFont);
        fixed.setPointSizeF(20);
        y += mm(3);
        block(fixed, key, mm(8));
    }

    if (!qr.isEmpty()) {
        const qreal cell = mm(1.6);
        for (int row = 0; row < qr.size(); ++row) {
            const QString &modules = qr.at(row);
            for (int col = 0; col < modules.size(); ++col) {
                if (modules.at(col) == QLatin1Char('1'))
                    painter.fillRect(QRectF(col * cell, y + row * cell, cell, cell), Qt::black);
            }
        }
    }

    return painter.end();
}
