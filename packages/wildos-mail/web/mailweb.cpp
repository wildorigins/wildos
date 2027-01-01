#include "mailweb.h"

#include <QBuffer>
#include <QFile>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPageLayout>
#include <QPdfDocument>
#include <QQmlComponent>
#include <QQmlContext>
#include <QTimer>
#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QWebEngineScript>
#include <QWebEngineScriptCollection>
#include <QWebEngineSettings>
#include <QWebEngineUrlRequestInfo>
#include <QWebEngineUrlRequestJob>
#include <QWebEngineUrlScheme>

#include "../src/pagesource.h"

using namespace Qt::StringLiterals;

namespace
{
// As the plug-in is loaded: once QtWebEngine itself has been, the engine
// takes no more schemes.
const bool registered = [] {
    QWebEngineUrlScheme scheme(WILDOS_MAIL_SCHEME);
    scheme.setSyntax(QWebEngineUrlScheme::Syntax::Host);
    scheme.setFlags(QWebEngineUrlScheme::SecureScheme);
    QWebEngineUrlScheme::registerScheme(scheme);
    return true;
}();

class Gate : public QWebEngineUrlRequestInterceptor
{
public:
    explicit Gate(MailWeb *web)
        : QWebEngineUrlRequestInterceptor(web)
        , m_web(web)
    {
    }
    void interceptRequest(QWebEngineUrlRequestInfo &info) override
    {
        const QUrl wanted = info.requestUrl();
        if (wanted.scheme() == QLatin1String(WILDOS_MAIL_SCHEME) || wanted.scheme() == "data"_L1 || wanted == QUrl(u"about:blank"_s)) {
            return;
        }
        // A picture from the web is fetched by Mail, when it may be.
        if (info.resourceType() == QWebEngineUrlRequestInfo::ResourceTypeImage && info.requestMethod() == "GET") {
            const QString host = info.firstPartyUrl().host();
            if (const PageSource *source = m_web->sourceFor(host); source && source->allows(wanted)) {
                info.redirect(QUrl(QStringLiteral(WILDOS_MAIL_SCHEME "://%1/web/%2")
                                       .arg(host, QString::fromLatin1(wanted.toEncoded().toBase64(QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals)))));
                return;
            }
        }
        info.block(true);
    }

private:
    MailWeb *m_web;
};

class Answers : public QWebEngineUrlSchemeHandler
{
public:
    explicit Answers(MailWeb *web)
        : QWebEngineUrlSchemeHandler(web)
        , m_web(web)
    {
    }
    void requestStarted(QWebEngineUrlRequestJob *job) override
    {
        PageSource *source = m_web->sourceFor(job->requestUrl().host());
        if (!source || job->requestMethod() != "GET") {
            job->fail(QWebEngineUrlRequestJob::RequestDenied);
            return;
        }
        source->give(job->requestUrl(), [job = QPointer(job)](const QByteArray &type, const QByteArray &data) {
            if (!job) {
                return;
            }
            if (data.isEmpty()) {
                job->fail(QWebEngineUrlRequestJob::UrlNotFound);
                return;
            }
            auto *body = new QBuffer(job);
            body->setData(data);
            job->reply(type, body);
        });
    }

private:
    MailWeb *m_web;
};

// Never seen: only for its PDF, which a page in the window can't be given
// margins for.
class Sheet : public QWebEnginePage
{
public:
    using QWebEnginePage::QWebEnginePage;

protected:
    bool acceptNavigationRequest(const QUrl &url, NavigationType, bool) override
    {
        return url.scheme() == QLatin1String(WILDOS_MAIL_SCHEME);
    }
    void javaScriptConsoleMessage(JavaScriptConsoleMessageLevel, const QString &, int, const QString &) override
    {
    }
};
}

// The PDF, drawn a sheet at a time. Its MailPage owns it.
class Sheets : public QObject, public PaperSheets
{
    Q_OBJECT
    Q_INTERFACES(PaperSheets)

public:
    explicit Sheets(const QByteArray &pdf)
        : m_pdf(pdf)
    {
        m_buffer.setBuffer(&m_pdf);
        m_buffer.open(QIODevice::ReadOnly);
        m_document.load(&m_buffer);
    }
    int count() const override
    {
        return m_document.status() == QPdfDocument::Status::Ready ? m_document.pageCount() : 0;
    }
    QSizeF size(int sheet) const override
    {
        return m_document.pagePointSize(sheet);
    }
    QImage draw(int sheet, const QSize &dots) override
    {
        return m_document.render(sheet, dots);
    }

private:
    QByteArray m_pdf;
    QBuffer m_buffer;
    QPdfDocument m_document;
};

MailWeb::MailWeb(QObject *parent)
    : QObject(parent)
{
    m_profile = new QQuickWebEngineProfile(this);
    m_profile->setOffTheRecord(true);
    m_profile->setPersistentCookiesPolicy(QQuickWebEngineProfile::NoPersistentCookies);
    m_profile->setHttpCacheType(QQuickWebEngineProfile::NoCache);
    m_profile->setSpellCheckEnabled(false);
    m_profile->setUrlRequestInterceptor(new Gate(this));
    m_profile->installUrlSchemeHandler(WILDOS_MAIL_SCHEME, new Answers(this));
    connect(m_profile, &QQuickWebEngineProfile::downloadRequested, this, [](QQuickWebEngineDownloadRequest *) {
        // Left unanswered, a download is refused.
    });
}

QQuickItem *MailWeb::makeView(QQuickItem *parent)
{
    QQmlEngine *engine = qmlEngine(this);
    if (!m_view) {
        m_view = new QQmlComponent(engine, u"WildOS.MailWeb"_s, u"PageView"_s, this);
    }
    auto *view = qobject_cast<QQuickItem *>(m_view->create(engine->rootContext()));
    if (!view) {
        qWarning().noquote() << m_view->errorString();
        return nullptr;
    }
    QQmlEngine::setObjectOwnership(view, QQmlEngine::CppOwnership);
    view->setParent(this);
    view->setParentItem(parent);
    return view;
}

void MailWeb::leave(QQuickItem *view)
{
    if (!view) {
        return;
    }
    view->setProperty("owner", QVariant::fromValue<QQuickItem *>(nullptr));
    view->setVisible(false);
    view->setParentItem(nullptr);
    QTimer::singleShot(3000, view, &QObject::deleteLater);
}

void MailWeb::paper(const QUrl &address, int pageSize, bool landscape, const QJSValue &done)
{
    if (!m_paperProfile) {
        m_paperProfile = new QWebEngineProfile(this);
        m_paperProfile->setUrlRequestInterceptor(new Gate(this));
        m_paperProfile->installUrlSchemeHandler(WILDOS_MAIL_SCHEME, new Answers(this));
    }
    auto *sheet = new Sheet(m_paperProfile, this);
    QWebEngineSettings *settings = sheet->settings();
    settings->setAttribute(QWebEngineSettings::JavascriptEnabled, false);
    settings->setAttribute(QWebEngineSettings::LocalStorageEnabled, false);
    settings->setAttribute(QWebEngineSettings::PluginsEnabled, false);
    settings->setAttribute(QWebEngineSettings::ErrorPageEnabled, false);
    settings->setAttribute(QWebEngineSettings::PrintElementBackgrounds, true);
    QWebEngineScript tidy;
    tidy.setSourceCode(script(QString()));
    tidy.setInjectionPoint(QWebEngineScript::DocumentReady);
    tidy.setWorldId(QWebEngineScript::ApplicationWorld);
    sheet->scripts().insert(tidy);

    const auto finish = [this, sheet, done](const QByteArray &pdf) {
        sheet->deleteLater();
        if (QJSEngine *engine = qjsEngine(this)) {
            QObject *sheets = nullptr;
            if (!pdf.isEmpty()) {
                sheets = new Sheets(pdf);
                QQmlEngine::setObjectOwnership(sheets, QQmlEngine::CppOwnership);
            }
            done.call({engine->toScriptValue(pdf), sheets ? engine->newQObject(sheets) : QJSValue(QJSValue::NullValue)});
        }
    };
    connect(sheet, &QWebEnginePage::loadFinished, this, [sheet, finish, pageSize, landscape](bool ok) {
        if (!ok) {
            finish({});
            return;
        }
        const QPageLayout layout(QPageSize(QPageSize::PageSizeId(pageSize)), landscape ? QPageLayout::Landscape : QPageLayout::Portrait, QMarginsF(12, 12, 12, 12), QPageLayout::Millimeter);
        sheet->printToPdf(finish, layout);
    });
    sheet->load(address);
}

void MailWeb::attach(QObject *page, const QString &host)
{
    m_pages.removeIf([](const auto &entry) {
        return !entry.value();
    });
    if (!host.isEmpty()) {
        m_pages.insert(host, page);
    }
}

PageSource *MailWeb::sourceFor(const QString &host) const
{
    return qobject_cast<PageSource *>(m_pages.value(host).data());
}

QString MailWeb::script(const QString &word) const
{
    QFile file(u":/qt/qml/WildOS/MailWeb/page.js"_s);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return QString::fromUtf8(file.readAll()).replace("@WORD@"_L1, word);
}

void PageInput::setPage(QQuickItem *page)
{
    if (page == m_page) {
        return;
    }
    m_page = page;
    if (page) {
        watch(page);
    }
    Q_EMIT pageChanged();
}

// The engine adds the item that takes its input later, and a new one when
// the page's process changes.
void PageInput::watch(QQuickItem *item)
{
    item->installEventFilter(this);
    connect(item, &QQuickItem::childrenChanged, this, [this, item] {
        const auto children = item->childItems();
        for (QQuickItem *child : children) {
            child->disconnect(this);
            watch(child);
        }
    });
    const auto children = item->childItems();
    for (QQuickItem *child : children) {
        watch(child);
    }
}

bool PageInput::eventFilter(QObject *watched, QEvent *event)
{
    switch (event->type()) {
    case QEvent::Wheel:
    case QEvent::NativeGesture:
    case QEvent::TouchBegin:
    case QEvent::TouchUpdate:
    case QEvent::TouchEnd:
    case QEvent::KeyRelease:
    case QEvent::InputMethod:
        event->ignore();
        return true;
    case QEvent::MouseButtonPress: {
        // A mouse chooses text; a finger drags the pane.
        const auto *mouse = static_cast<QMouseEvent *>(event);
        const bool finger = mouse->device() && mouse->device()->type() == QInputDevice::DeviceType::TouchScreen;
        if (auto *item = qobject_cast<QQuickItem *>(watched)) {
            item->setKeepMouseGrab(!finger && mouse->button() == Qt::LeftButton);
        }
        return false;
    }
    case QEvent::ShortcutOverride:
    case QEvent::KeyPress: {
        auto *key = static_cast<QKeyEvent *>(event);
        const bool copy = key->matches(QKeySequence::Copy);
        if (!copy && !key->matches(QKeySequence::SelectAll)) {
            event->ignore();
            return true;
        }
        event->accept();
        if (event->type() == QEvent::KeyPress) {
            copy ? Q_EMIT copyPressed() : Q_EMIT selectAllPressed();
        }
        return true;
    }
    default:
        return QObject::eventFilter(watched, event);
    }
}

#include "mailweb.moc"
