#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QStringList>
#include <QVariantList>

#include <functional>

class QImage;

// Reads the text in a picture with Tesseract, on this PC. English comes with
// Capture and the languages an account uses come by themselves
// (data/20-reading.tsv); any other is fetched from Debian when it is added.
class TextReader : public QObject
{
    Q_OBJECT
    QML_ANONYMOUS
    // [{ code, name, here }], each named in itself.
    Q_PROPERTY(QVariantList languages READ languages NOTIFY languagesChanged)
    // The language being fetched, by name.
    Q_PROPERTY(QString adding READ adding NOTIFY addingChanged)

public:
    using Then = std::function<void(bool ok, const QString &text)>;

    using QObject::QObject;
    ~TextReader() override;

    // `scale` is how many of its pixels the screen gave one.
    void read(const QImage &image, qreal scale, const Then &then);

    QVariantList languages() const;
    QString adding() const { return m_adding; }
    bool busy() const { return m_reading > 0 || !m_adding.isEmpty(); }
    Q_INVOKABLE void add(const QString &code);

    // What is read, the PC's own language first.
    static QStringList codes(const QStringList &here, const QStringList &uiLanguages);
    static QString tidy(const QString &text);

Q_SIGNALS:
    void languagesChanged();
    void addingChanged();
    // `state` is "added", "failed", or "cancelled" when the password was not
    // given.
    void added(const QString &name, const QString &state);
    void idle();

private:
    static QStringList here();
    void endAdding(const QString &state);

    int m_reading = 0;
    QString m_adding;
};
