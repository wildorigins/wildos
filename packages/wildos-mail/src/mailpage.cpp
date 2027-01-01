#include "mailpage.h"

#include <QBuffer>
#include <QEventLoop>
#include <QFile>
#include <QImageReader>
#include <QNetworkReply>
#include <QPainter>
#include <QPrinter>
#include <QRegularExpression>
#include <QTimer>
#include <QUuid>

#include "darkmail.h"
#include "htmlview.h"
#include "printdialog.h"

using namespace Qt::StringLiterals;

namespace
{
constexpr auto Encoding = QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals;
constexpr qint64 Largest = 16 * 1024 * 1024;

QString css(const QColor &c)
{
    return u"rgba(%1,%2,%3,%4)"_s.arg(c.red()).arg(c.green()).arg(c.blue()).arg(c.alphaF(), 0, 'f', 3);
}

// Fonts mail names that this PC has under another name, or has the twin of.
QString fontTwins()
{
    static const QString rules = [] {
        const QList<QPair<QString, QStringList>> twins{
            {u"Albert Sans"_s, {u"Segoe UI"_s, u"Segoe UI Web (West European)"_s, u"SegoeUI"_s, u"-apple-system"_s, u"BlinkMacSystemFont"_s, u"system-ui"_s, u"Roboto"_s}},
            {u"Carlito"_s, {u"Calibri"_s, u"Aptos"_s}},
            {u"Caladea"_s, {u"Cambria"_s}},
            {u"Noto Serif"_s, {u"Georgia"_s}},
            {u"Noto Sans Mono"_s, {u"Consolas"_s, u"Menlo"_s, u"Monaco"_s, u"SFMono-Regular"_s}},
        };
        QString out;
        for (const auto &[have, names] : twins) {
            for (const QString &name : names) {
                out += u"@font-face{font-family:\"%1\";src:local(\"%1\"),local(\"%2\")}"_s.arg(name, have);
                out += u"@font-face{font-family:\"%1\";font-weight:700;src:local(\"%1 Bold\"),local(\"%2 Bold\")}"_s.arg(name, have);
            }
        }
        return out;
    }();
    return rules;
}

// The sender's own HTML, with the few things changed that mean something
// else in a mail program than on a web page.
QString ready(QString html, const QString &host)
{
    // Pictures the message carries.
    static const QRegularExpression cid(uR"re(((?:\bsrc|\bbackground)\s*=\s*["']?|url\(\s*(?:["']|&quot;|&#39;)?)\s*cid:([^"'\s>)&]+))re"_s,
                                        QRegularExpression::CaseInsensitiveOption);
    QString out;
    qsizetype done = 0;
    for (auto it = cid.globalMatch(html); it.hasNext();) {
        const auto m = it.next();
        out += QStringView(html).mid(done, m.capturedStart() - done);
        out += m.captured(1) + u"" WILDOS_MAIL_SCHEME "://"_s + host + u"/part/"_s + QString::fromLatin1(m.captured(2).toUtf8().toBase64(Encoding));
        done = m.capturedEnd();
    }
    out += QStringView(html).mid(done);

    // Only inside tags and style sheets, so a message about CSS keeps its
    // words.
    static const QRegularExpression markup(uR"(<style\b.*?</style\s*>|<[a-z](?:"[^"]*"|'[^']*'|[^'">])*>)"_s,
                                           QRegularExpression::CaseInsensitiveOption | QRegularExpression::DotMatchesEverythingOption);
    // The sheet under designed mail is always light when the sender's rules
    // are read, whatever the desktop is, and is turned dark here.
    static const QRegularExpression dark(uR"(\(\s*prefers-color-scheme\s*:\s*dark\s*\))"_s, QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression light(uR"(\(\s*prefers-color-scheme\s*:\s*light\s*\))"_s, QRegularExpression::CaseInsensitiveOption);
    // The page is as tall as its message, so a share of its height would
    // never settle.
    static const QRegularExpression tall(uR"(([\s:(,+*/-])(\d*\.?\d+)[dls]?vh\b)"_s, QRegularExpression::CaseInsensitiveOption);
    html = out;
    out.clear();
    done = 0;
    for (auto it = markup.globalMatch(html); it.hasNext();) {
        const auto m = it.next();
        QString piece = m.captured(0);
        if (!piece.contains("vh"_L1, Qt::CaseInsensitive) && !piece.contains("prefers-color-scheme"_L1, Qt::CaseInsensitive)) {
            continue;
        }
        piece.replace(dark, u"(max-width:0px)"_s).replace(light, u"(min-width:0px)"_s);
        for (auto v = tall.match(piece); v.hasMatch(); v = tall.match(piece, v.capturedStart() + 1)) {
            piece.replace(v.capturedStart(), v.capturedLength(), v.captured(1) + QString::number(v.captured(2).toDouble() * 6) + "px"_L1);
        }
        out += QStringView(html).mid(done, m.capturedStart() - done);
        out += piece;
        done = m.capturedEnd();
    }
    out += QStringView(html).mid(done);
    return out;
}
}

MailPage::MailPage(QObject *parent)
    : QObject(parent)
    , m_host(u'm' + QUuid::createUuid().toString(QUuid::Id128))
{
}

MailPage::~MailPage()
{
    if (m_waiting) {
        m_waiting->quit();
    }
}

// Once for any number of changes together.
void MailPage::renew()
{
    Q_EMIT changed();
    if (m_renewing) {
        return;
    }
    m_renewing = true;
    QMetaObject::invokeMethod(
        this,
        [this] {
            m_renewing = false;
            ++m_generation;
            Q_EMIT addressChanged();
        },
        Qt::QueuedConnection);
}

void MailPage::setHtml(const QString &html)
{
    if (html != m_html) {
        m_html = html;
        m_fetched.clear();
        renew();
    }
}

void MailPage::setMessage(MessageView *message)
{
    if (message != m_message) {
        m_message = message;
        renew();
    }
}

void MailPage::setAllowRemote(bool allow)
{
    if (allow != m_allowRemote) {
        m_allowRemote = allow;
        renew();
    }
}

void MailPage::setDesigned(bool designed)
{
    if (designed != m_designed) {
        m_designed = designed;
        renew();
    }
}

void MailPage::setTextColor(const QColor &c)
{
    if (c != m_textColor) {
        m_textColor = c;
        renew();
    }
}

void MailPage::setLinkColor(const QColor &c)
{
    if (c != m_linkColor) {
        m_linkColor = c;
        renew();
    }
}

void MailPage::setQuoteColor(const QColor &c)
{
    if (c != m_quoteColor) {
        m_quoteColor = c;
        renew();
    }
}

QUrl MailPage::address() const
{
    return m_html.isEmpty() ? QUrl() : QUrl(u"" WILDOS_MAIL_SCHEME "://%1/screen/%2"_s.arg(m_host).arg(m_generation));
}

QUrl MailPage::paperAddress() const
{
    return m_html.isEmpty() ? QUrl() : QUrl(u"" WILDOS_MAIL_SCHEME "://%1/paper/%2"_s.arg(m_host).arg(m_generation));
}

bool MailPage::allows(const QUrl &address) const
{
    if (!m_allowRemote || (address.scheme() != "https"_L1 && address.scheme() != "http"_L1)) {
        return false;
    }
    // "Show pictures" shows pictures, not the read receipt hidden among them.
    return !m_message || !m_message->isTracker(address);
}

void MailPage::give(const QUrl &address, const Answer &answer)
{
    const QString kind = address.path().section(u'/', 1, 1);
    const QString name = address.path().section(u'/', 2);
    if (kind == "screen"_L1 || kind == "paper"_L1) {
        answer("text/html", document(kind == "paper"_L1));
    } else if (kind == "part"_L1) {
        const QString id = QString::fromUtf8(QByteArray::fromBase64(name.toLatin1(), Encoding));
        QByteArray bytes = m_message ? m_message->inlineBytes(id) : QByteArray();
        if (bytes.isEmpty() && m_message) {
            bytes = m_message->inlineBytes(QUrl::fromPercentEncoding(id.toUtf8()));
        }
        QBuffer buffer(&bytes);
        buffer.open(QIODevice::ReadOnly);
        const QByteArray format = QImageReader::imageFormat(&buffer);
        answer(format.startsWith("svg") ? QByteArray("image/svg+xml") : "image/" + format, format.isEmpty() ? QByteArray() : bytes);
        if (!format.isEmpty() && DarkMail::needsPlate(QImage::fromData(bytes))) {
            Q_EMIT plateWanted(address.toString());
        }
    } else if (kind == "web"_L1) {
        fetch(QString::fromUtf8(QByteArray::fromBase64(name.toLatin1(), Encoding)), answer);
    } else {
        answer({}, {});
    }
}

void MailPage::fetch(const QString &address, const Answer &answer)
{
    if (!allows(QUrl(address))) {
        answer({}, {});
        return;
    }
    QNetworkReply *reply = HtmlView::ask(address);
    connect(reply, &QNetworkReply::finished, this, [this, reply, address, answer] {
        reply->deleteLater();
        QByteArray type = reply->header(QNetworkRequest::ContentTypeHeader).toByteArray();
        type = type.left(qMax(qsizetype(0), type.indexOf(';') < 0 ? type.size() : type.indexOf(';'))).trimmed().toLower();
        if (reply->error() != QNetworkReply::NoError) {
            answer({}, {});
            return;
        }
        QByteArray bytes = reply->read(Largest);
        QBuffer buffer(&bytes);
        buffer.open(QIODevice::ReadOnly);
        const QByteArray format = QImageReader::imageFormat(&buffer);
        // Nothing but pictures, whatever it says it is.
        if (!format.isEmpty()) {
            type = format.startsWith("svg") ? QByteArray("image/svg+xml") : "image/" + format;
        } else if (!type.startsWith("image/")) {
            answer({}, {});
            return;
        }
        if (bytes.size() < 4 * 1024 * 1024) {
            m_fetched.insert(address, bytes);
        }
        answer(type, bytes);
        if (DarkMail::needsPlate(QImage::fromData(bytes))) {
            Q_EMIT plateWanted(address);
        }
    });
}

QHash<QString, QImage> MailPage::pictures() const
{
    QHash<QString, QImage> out;
    for (auto it = m_fetched.cbegin(); it != m_fetched.cend(); ++it) {
        const QImage image = QImage::fromData(it.value());
        if (!image.isNull()) {
            out.insert(it.key(), image);
        }
    }
    return out;
}

void MailPage::copyWords(const QString &words) const
{
    if (m_message) {
        m_message->copyWords(words);
    } else {
        MessageView::copyToClipboard(words);
    }
}

QByteArray MailPage::document(bool paper) const
{
    const bool designed = m_designed || paper;
    const QString ink = designed ? u"#1f2125"_s : css(m_textColor);
    const QString link = designed ? u"#1a5fd0"_s : css(m_linkColor);
    const QString quote = designed ? u"#5b6275"_s : css(m_quoteColor);
    // Nothing runs and nothing loads but from Mail itself. The engine has
    // scripts off and its requests are checked besides.
    QString head = u"<meta charset=\"utf-8\"><meta http-equiv=\"Content-Security-Policy\" content=\"default-src 'none';"
                   "img-src " WILDOS_MAIL_SCHEME ": https: http: data:;style-src 'unsafe-inline';form-action 'none';base-uri 'none'\">"
                   "<meta name=\"viewport\" content=\"width=device-width\">"
                   "<meta name=\"referrer\" content=\"no-referrer\">"_s;
    // Ahead of the sender's own rules, which win.
    head += u"<style>"_s + fontTwins()
        + u":root{color-scheme:light;overflow:hidden}"
          "body{margin:0;color:%1;font-family:'Albert Sans','Segoe UI',Arial,sans-serif;font-size:14.5px;overflow-wrap:break-word}"
          "a{color:%2}a:hover{text-decoration:underline}"
          "blockquote{margin:0 0 0 4px;padding-left:12px;border-left:2px solid %3;color:%3}"
          "p{margin:0 0 15px}"
          ".plain{line-height:1.6}"_s.arg(ink, link, quote);
    // Over the sender's: what keeps the message inside the pane.
    const QString over = u"<style>html,body{height:auto!important;min-height:0!important}pre{white-space:pre-wrap!important}%1</style>"_s;
    QString top;
    if (paper) {
        head += u"#wildos-top{font-family:'Albert Sans',sans-serif;color:#5b6275;font-size:13px;line-height:1.35;"
                "border-bottom:1px solid #5b6275;padding-bottom:10px;margin-bottom:17px;text-align:left}"
                "#wildos-top b{display:block;color:#1f2125;font-size:20px;font-weight:600;margin-bottom:8px;line-height:1.25}"_s;
        if (m_message) {
            const QString subject = m_message->subject().isEmpty() ? HtmlView::tr("(No subject)") : m_message->subject();
            const QString from = m_message->fromName().isEmpty() || m_message->fromName() == m_message->fromAddress()
                ? m_message->fromAddress()
                : u"%1 <%2>"_s.arg(m_message->fromName(), m_message->fromAddress());
            QStringList lines{HtmlView::tr("From: %1").arg(from), HtmlView::tr("To: %1").arg(m_message->to())};
            if (!m_message->cc().isEmpty()) {
                lines << HtmlView::tr("Cc: %1").arg(m_message->cc());
            }
            lines << HtmlView::tr("Sent: %1").arg(m_message->date());
            top = u"<div id=\"wildos-top\"><b>"_s + subject.toHtmlEscaped() + u"</b>"_s;
            for (const QString &line : std::as_const(lines)) {
                top += u"<div>"_s + line.toHtmlEscaped() + u"</div>"_s;
            }
            top += u"</div>"_s;
        }
    }
    head += u"</style>"_s;

    QString html = ready(m_html, m_host);
    // The sender's doctype decides how browsers space the pictures in its
    // tables, so it stays. Mail without one is read by today's rules, as
    // other mail programs on the web do.
    static const QRegularExpression doctype(uR"(^\s*(?:<\?xml[^>]*>\s*)?<!doctype\b[^>]*>)"_s, QRegularExpression::CaseInsensitiveOption);
    QString kind = u"<!DOCTYPE html>"_s;
    if (const auto m = doctype.match(html); m.hasMatch()) {
        kind = m.captured(0);
        html.remove(0, m.capturedEnd());
    }
    static const QRegularExpression start(uR"(<html\b[^>]*>\s*(?:<head\b[^>]*>)?|<head\b[^>]*>)"_s, QRegularExpression::CaseInsensitiveOption);
    if (const auto m = start.match(html); m.hasMatch()) {
        html.insert(m.capturedEnd(), head);
    } else {
        html.prepend(head);
    }
    if (!top.isEmpty()) {
        static const QRegularExpression body(uR"(<body\b(?:"[^"]*"|'[^']*'|[^'">])*>)"_s, QRegularExpression::CaseInsensitiveOption);
        if (const auto m = body.match(html); m.hasMatch()) {
            html.insert(m.capturedEnd(), top);
        } else {
            html.insert(html.indexOf(head) + head.size(), top);
        }
    }
    return (kind + html + over.arg(paper ? u"body{width:auto!important}"_s : QString())).toUtf8();
}

void MailPage::takePdf(const QByteArray &pdf, QObject *sheets)
{
    m_pdf = pdf;
    m_sheets.reset(sheets);
    if (m_waiting) {
        m_waiting->quit();
    }
}

bool MailPage::print()
{
    QPrinter printer(QPrinter::HighResolution);
    printer.setDocName(m_message && !m_message->subject().isEmpty() ? m_message->subject() : HtmlView::tr("(No subject)"));
    PrintDialog dialog(&printer);
    dialog.setWindowTitle(HtmlView::tr("Print"));

    // The page is laid out for the paper once, and again only when the paper
    // changes.
    QPair<int, bool> made{-1, false};
    QByteArray pdf;
    const auto make = [&](const QPrinter &target) {
        const int known = target.pageLayout().pageSize().id();
        const QPair<int, bool> wanted{known == QPageSize::Custom ? int(QPageSize::A4) : known, target.pageLayout().orientation() == QPageLayout::Landscape};
        if (made == wanted) {
            return !pdf.isEmpty();
        }
        QEventLoop loop;
        m_waiting = &loop;
        m_pdf.clear();
        m_sheets.reset();
        QTimer::singleShot(20000, &loop, &QEventLoop::quit);
        Q_EMIT pdfWanted(wanted.first, wanted.second);
        loop.exec(QEventLoop::ExcludeUserInputEvents);
        pdf = m_pdf;
        made = wanted;
        return !pdf.isEmpty();
    };
    const QPointer<MailPage> self(this);
    if (!make(printer) || !self) {
        return false;
    }

    const auto paint = [&](QPrinter *target) {
        if (!make(*target)) {
            return false;
        }
        auto *sheets = qobject_cast<PaperSheets *>(m_sheets.get());
        QPainter painter;
        if (!sheets || sheets->count() == 0 || !painter.begin(target)) {
            return false;
        }
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        // Whole sheets: their margins are in them already.
        const QRectF sheet = target->paperRect(QPrinter::DevicePixel);
        const QPointF corner = target->pageRect(QPrinter::DevicePixel).topLeft();
        const int dots = dialog.isPreview(target) ? 110 : 300;
        const QPageRanges ranges = target->pageRanges();
        bool first = true;
        for (int i = 0; i < sheets->count(); ++i) {
            if (!ranges.isEmpty() && !ranges.contains(i + 1)) {
                continue;
            }
            if (!first) {
                target->newPage();
            }
            first = false;
            const QImage image = sheets->draw(i, (sheets->size(i) * dots / 72.0).toSize());
            painter.fillRect(QRectF(-corner, sheet.size()), Qt::white);
            painter.drawImage(QRectF(-corner, sheet.size()), image);
        }
        return painter.end();
    };
    connect(&dialog, &PrintDialog::paintRequested, this, paint);
    if (dialog.exec() != QDialog::Accepted) {
        return true;
    }
    // Into a file it goes as it is, so its words can still be chosen there.
    if (printer.outputFormat() == QPrinter::PdfFormat && printer.pageRanges().isEmpty() && !printer.outputFileName().isEmpty() && make(printer)) {
        QFile file(printer.outputFileName());
        return file.open(QIODevice::WriteOnly) && file.write(pdf) == pdf.size();
    }
    return paint(&printer);
}
