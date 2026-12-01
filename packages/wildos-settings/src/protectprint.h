#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QStringList>

// Printing for Protect this PC: a new recovery key with its QR code, and
// the summary at the end. Drawn straight onto the printer here, so the key
// is never written to a file by Settings (the print system spools the job
// as it does any other).
class ProtectPrint : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit ProtectPrint(QObject *parent = nullptr);

    // A title, lines of text, then `key` large in a fixed-width face and
    // the QR code as rows of '1' (dark) and '0'; either may be empty.
    // False when the person cancelled or printing failed.
    Q_INVOKABLE bool print(const QString &title, const QStringList &lines, const QString &key, const QStringList &qr);
};
