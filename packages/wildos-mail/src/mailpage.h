#pragma once

#include <QColor>
#include <QHash>
#include <QImage>
#include <QObject>
#include <QPointer>
#include <QSet>
#include <QUrl>
#include <QtQml/qqmlregistration.h>

#include <memory>

#include "messageview.h"
#include "pagesource.h"

class QEventLoop;

// A message as a page for the browser engine: its HTML dressed for the
// window, and everything the page asks for, which only ever comes from here.
class MailPage : public QObject, public PageSource
{
    Q_OBJECT
    Q_INTERFACES(PageSource)
    QML_ELEMENT

    Q_PROPERTY(QString html MEMBER m_html WRITE setHtml NOTIFY changed)
    Q_PROPERTY(MessageView *message MEMBER m_message WRITE setMessage NOTIFY changed)
    Q_PROPERTY(bool allowRemote MEMBER m_allowRemote WRITE setAllowRemote NOTIFY changed)
    // Designed mail, dark text on white, turned dark by the page afterwards
    // when darken is set. The rest takes the window's own type and colours.
    Q_PROPERTY(bool designed MEMBER m_designed WRITE setDesigned NOTIFY changed)
    Q_PROPERTY(QColor textColor MEMBER m_textColor WRITE setTextColor NOTIFY changed)
    Q_PROPERTY(QColor linkColor MEMBER m_linkColor WRITE setLinkColor NOTIFY changed)
    Q_PROPERTY(QColor quoteColor MEMBER m_quoteColor WRITE setQuoteColor NOTIFY changed)
    // Where the page is. A new one each time anything above changes.
    Q_PROPERTY(QUrl address READ address NOTIFY addressChanged)
    // The same message for paper, with who it is from above it.
    Q_PROPERTY(QUrl paperAddress READ paperAddress NOTIFY addressChanged)

public:
    explicit MailPage(QObject *parent = nullptr);
    ~MailPage() override;

    void setHtml(const QString &html);
    void setMessage(MessageView *message);
    void setAllowRemote(bool allow);
    void setDesigned(bool designed);
    void setTextColor(const QColor &c);
    void setLinkColor(const QColor &c);
    void setQuoteColor(const QColor &c);
    QUrl address() const;
    QUrl paperAddress() const;

    void give(const QUrl &address, const Answer &answer) override;
    bool allows(const QUrl &address) const override;

    // The pictures from the web that have arrived, by the address the
    // message gives them.
    QHash<QString, QImage> pictures() const;

    // Asks which printer, then prints. False only when the printer couldn't
    // be started; closing the dialog is not a failure.
    Q_INVOKABLE bool print();
    // The answer to pdfWanted. Empty when it couldn't be made.
    Q_INVOKABLE void takePdf(const QByteArray &pdf, QObject *sheets = nullptr);
    // Words from the message onto the clipboard, kept out of its history
    // when the message was encrypted.
    Q_INVOKABLE void copyWords(const QString &words) const;

Q_SIGNALS:
    void changed();
    void addressChanged();
    // A picture drawn in dark ink on nothing, which the dark sheet would
    // swallow.
    void plateWanted(const QString &address);
    void pdfWanted(int pageSize, bool landscape);

private:
    void renew();
    QByteArray document(bool paper) const;
    void fetch(const QString &address, const Answer &answer);

    QString m_html;
    QPointer<MessageView> m_message;
    bool m_allowRemote = false;
    bool m_designed = false;
    QColor m_textColor = QColor(238, 241, 248);
    QColor m_linkColor = QColor(143, 180, 255);
    QColor m_quoteColor = QColor(238, 241, 248, 158);
    QString m_host;
    int m_generation = 0;
    bool m_renewing = false;
    QHash<QString, QByteArray> m_fetched;
    QByteArray m_pdf;
    std::unique_ptr<QObject> m_sheets;
    QPointer<QEventLoop> m_waiting;
};
