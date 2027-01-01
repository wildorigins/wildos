#pragma once

#include <QByteArray>
#include <QImage>
#include <QObject>
#include <QUrl>

#include <functional>

// What the page that shows a message (web/, a plug-in so that the browser
// engine is only loaded for mail that needs it) gets from Mail: the message
// itself, the pictures it carries, and pictures from the web that Mail has
// decided may be fetched, and fetches itself.
class PageSource
{
public:
    using Answer = std::function<void(const QByteArray &type, const QByteArray &data)>;

    virtual ~PageSource() = default;
    // Empty data means there is nothing to show for it.
    virtual void give(const QUrl &address, const Answer &answer) = 0;
    // Whether the page may have something from the web at all.
    virtual bool allows(const QUrl &address) const = 0;
};

// A message laid out for paper, sheet by sheet. Read by the plug-in too: the
// PDF reader belongs to the browser engine's packages, and Mail itself would
// be tied to one exact version of them.
class PaperSheets
{
public:
    virtual ~PaperSheets() = default;
    virtual int count() const = 0;
    // In points, 72 to the inch.
    virtual QSizeF size(int sheet) const = 0;
    virtual QImage draw(int sheet, const QSize &dots) = 0;
};

#define WILDOS_MAIL_SCHEME "wildmail"

Q_DECLARE_INTERFACE(PageSource, "org.wildos.Mail.PageSource/1")
Q_DECLARE_INTERFACE(PaperSheets, "org.wildos.Mail.PaperSheets/1")
