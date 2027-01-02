#include "arranger.h"

#include "document.h"

#include <poppler-qt6.h>

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QRunnable>
#include <QSaveFile>
#include <QStandardPaths>

#include <algorithm>
#include <atomic>

namespace
{
QString fileAt(int index)
{
    return QString::number(index) + QStringLiteral(".pdf");
}

const QString written = QStringLiteral("written.pdf");

class PageResponse : public QQuickImageResponse, public QRunnable
{
public:
    explicit PageResponse(const QStringList &parts)
        : m_parts(parts)
    {
        // QML deletes the response once it has finished, not the pool.
        setAutoDelete(false);
    }
    QQuickTextureFactory *textureFactory() const override
    {
        return QQuickTextureFactory::textureFactoryForImage(m_image);
    }
    void run() override
    {
        // A page scrolled past before its turn came is never drawn.
        if (!m_cancelled.load()) {
            m_image = Arranger::instance()->render(m_parts.value(0).toInt(), m_parts.value(1).toInt(), m_parts.value(2).toInt(), m_parts.value(3).toInt());
        }
        Q_EMIT finished();
    }
    void cancel() override
    {
        m_cancelled.store(true);
    }

private:
    QStringList m_parts;
    QImage m_image;
    std::atomic_bool m_cancelled{false};
};
}

Arranger *Arranger::instance()
{
    static auto *arranger = new Arranger(QCoreApplication::instance());
    return arranger;
}

Arranger *Arranger::create(QQmlEngine *, QJSEngine *)
{
    QQmlEngine::setObjectOwnership(instance(), QQmlEngine::CppOwnership);
    return instance();
}

Arranger::Arranger(QObject *parent)
    : QAbstractListModel(parent)
{
}

Arranger::~Arranger() = default;

int Arranger::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : int(m_order.size());
}

QVariant Arranger::data(const QModelIndex &index, int role) const
{
    if (!checkIndex(index, CheckIndexOption::IndexIsValid)) {
        return {};
    }
    const Item &item = m_order.at(index.row());
    switch (role) {
    case SourceRole:
        return QStringLiteral("image://arrange/%1/%2/%3/").arg(m_session).arg(item.file).arg(item.page);
    case ShapeRole:
        return m_files.at(item.file).shapes.value(item.page, 1.414);
    case FromRole:
        return m_files.at(item.file).name;
    case ChosenRole:
        return m_selected.contains(item.id);
    default:
        return {};
    }
}

QHash<int, QByteArray> Arranger::roleNames() const
{
    return {{SourceRole, "source"}, {ShapeRole, "shape"}, {FromRole, "from"}, {ChosenRole, "chosen"}};
}

int Arranger::count() const
{
    return int(m_order.size());
}

int Arranger::selectedCount() const
{
    return int(m_selected.size());
}

bool Arranger::several() const
{
    return m_files.size() > 1;
}

bool Arranger::changed() const
{
    return m_order != m_first;
}

bool Arranger::canUndo() const
{
    return !m_undo.isEmpty();
}

bool Arranger::canRedo() const
{
    return !m_redo.isEmpty();
}

bool Arranger::busy() const
{
    return m_busy;
}

QString Arranger::begin()
{
    end();
    PdfDocument *open = PdfDocument::instance();
    // Beside Reader's other working files and not in /tmp, which is memory:
    // a scanned book can be hundreds of megabytes.
    const QString cache = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    QDir().mkpath(cache);
    m_folder = std::make_unique<QTemporaryDir>(cache + QStringLiteral("/arrange-XXXXXX"));
    const QString copy = m_folder->filePath(fileAt(0));
    if (!m_folder->isValid() || !open->handOver(copy, m_password)) {
        const QString why = open->lastError();
        end();
        return why.isEmpty() ? tr("The PDF couldn't be written. The disk may be full.") : why;
    }
    std::unique_ptr<Poppler::Document> document = Poppler::Document::load(copy, m_password, m_password);
    if (!document || document->isLocked()) {
        end();
        return tr("%1 isn't a PDF that can be read, or it is damaged.").arg(open->fileName());
    }
    {
        QMutexLocker locker(&m_lock);
        m_files.push_back({open->fileName(), std::move(document), {}});
    }
    m_first = itemsOf(0);
    show(m_first);
    Q_EMIT orderChanged();
    return {};
}

void Arranger::end()
{
    beginResetModel();
    m_order.clear();
    m_first.clear();
    m_undo.clear();
    m_redo.clear();
    m_selected.clear();
    m_anchor = -1;
    endResetModel();
    {
        QMutexLocker locker(&m_lock);
        m_files.clear();
        ++m_session;
    }
    m_folder.reset();
    m_password.clear();
    Q_EMIT orderChanged();
    Q_EMIT selectionChanged();
}

QList<Arranger::Item> Arranger::itemsOf(int file)
{
    QMutexLocker locker(&m_lock);
    File &from = m_files.at(file);
    from.document->setRenderHint(Poppler::Document::Antialiasing);
    from.document->setRenderHint(Poppler::Document::TextAntialiasing);
    QList<Item> items;
    const int pages = from.document->numPages();
    for (int i = 0; i < pages; ++i) {
        const std::unique_ptr<Poppler::Page> page = from.document->page(i);
        const QSizeF size = page ? page->pageSizeF() : QSizeF();
        from.shapes << (size.width() > 0 && size.height() > 0 ? size.height() / size.width() : 1.414);
        items << Item{++m_ids, file, i};
    }
    return items;
}

QString Arranger::add(const QList<QUrl> &urls, int at)
{
    if (!m_folder || m_busy) {
        return {};
    }
    QString problem;
    QList<Item> added;
    for (const QUrl &url : urls) {
        const QString path = url.toLocalFile();
        const QString name = QFileInfo(path).fileName();
        std::unique_ptr<Poppler::Document> document = Poppler::Document::load(path);
        if (!document) {
            problem = tr("%1 isn't a PDF that can be read, or it is damaged.").arg(name);
            continue;
        }
        if (document->isLocked()) {
            problem = tr("%1 has a password, so its pages can't be added.").arg(name);
            continue;
        }
        if (!document->okToAssemble() && !document->okToChange()) {
            problem = tr("Whoever made %1 has set it so its pages can't be changed.").arg(name);
            continue;
        }
        const int file = int(m_files.size());
        if (!QFile::link(QFileInfo(path).absoluteFilePath(), m_folder->filePath(fileAt(file)))) {
            problem = tr("The PDF couldn't be written. The disk may be full.");
            continue;
        }
        {
            QMutexLocker locker(&m_lock);
            m_files.push_back({name, std::move(document), {}});
        }
        added += itemsOf(file);
    }
    if (!added.isEmpty()) {
        QList<Item> order = m_order;
        const int place = at < 0 || at > order.size() ? int(order.size()) : at;
        QSet<int> ids;
        for (int i = 0; i < added.size(); ++i) {
            order.insert(place + i, added.at(i));
            ids.insert(added.at(i).id);
        }
        change(order);
        select(ids);
        m_anchor = added.constFirst().id;
        // The pages from before have a name under them now too.
        Q_EMIT dataChanged(index(0), index(int(m_order.size()) - 1), {FromRole});
    }
    return problem;
}

void Arranger::change(const QList<Item> &order)
{
    if (order == m_order) {
        return;
    }
    m_undo << m_order;
    m_redo.clear();
    show(order);
    Q_EMIT orderChanged();
}

// Row by row, so the view keeps its place.
void Arranger::show(const QList<Item> &order)
{
    QSet<int> wanted;
    for (const Item &item : order) {
        wanted.insert(item.id);
    }
    for (int i = int(m_order.size()) - 1; i >= 0; --i) {
        if (!wanted.contains(m_order.at(i).id)) {
            beginRemoveRows({}, i, i);
            m_order.removeAt(i);
            endRemoveRows();
        }
    }
    for (int i = 0; i < order.size(); ++i) {
        if (i < m_order.size() && m_order.at(i) == order.at(i)) {
            continue;
        }
        const int from = int(m_order.indexOf(order.at(i), i));
        if (from < 0) {
            beginInsertRows({}, i, i);
            m_order.insert(i, order.at(i));
            endInsertRows();
        } else {
            beginMoveRows({}, from, from, {}, i);
            m_order.move(from, i);
            endMoveRows();
        }
    }
    select(m_selected & wanted);
}

void Arranger::select(const QSet<int> &ids)
{
    if (ids == m_selected) {
        return;
    }
    m_selected = ids;
    if (!m_order.isEmpty()) {
        Q_EMIT dataChanged(index(0), index(int(m_order.size()) - 1), {ChosenRole});
    }
    Q_EMIT selectionChanged();
}

void Arranger::selectOnly(int index)
{
    if (index < 0 || index >= m_order.size()) {
        select({});
        return;
    }
    m_anchor = m_order.at(index).id;
    select({m_anchor});
}

void Arranger::toggle(int index)
{
    if (index < 0 || index >= m_order.size()) {
        return;
    }
    m_anchor = m_order.at(index).id;
    QSet<int> ids = m_selected;
    if (!ids.remove(m_anchor)) {
        ids.insert(m_anchor);
    }
    select(ids);
}

void Arranger::selectTo(int index)
{
    if (index < 0 || index >= m_order.size()) {
        return;
    }
    int from = index;
    for (int i = 0; i < m_order.size(); ++i) {
        if (m_order.at(i).id == m_anchor) {
            from = i;
        }
    }
    QSet<int> ids;
    for (int i = std::min(from, index); i <= std::max(from, index); ++i) {
        ids.insert(m_order.at(i).id);
    }
    select(ids);
}

void Arranger::selectAll()
{
    QSet<int> ids;
    for (const Item &item : std::as_const(m_order)) {
        ids.insert(item.id);
    }
    select(ids);
}

bool Arranger::isSelected(int index) const
{
    return index >= 0 && index < m_order.size() && m_selected.contains(m_order.at(index).id);
}

int Arranger::firstSelected() const
{
    for (int i = 0; i < m_order.size(); ++i) {
        if (m_selected.contains(m_order.at(i).id)) {
            return i;
        }
    }
    return -1;
}

void Arranger::moveSelected(int at)
{
    if (m_busy) {
        return;
    }
    QList<Item> moved;
    QList<Item> order;
    int place = 0;
    for (int i = 0; i < m_order.size(); ++i) {
        const Item &item = m_order.at(i);
        if (m_selected.contains(item.id)) {
            moved << item;
        } else {
            order << item;
            if (i < at) {
                ++place;
            }
        }
    }
    for (int i = 0; i < moved.size(); ++i) {
        order.insert(place + i, moved.at(i));
    }
    change(order);
}

void Arranger::stepSelected(int by)
{
    const int first = firstSelected();
    if (first < 0) {
        return;
    }
    if (by < 0) {
        moveSelected(std::max(0, first - 1));
        return;
    }
    int last = first;
    for (int i = first; i < m_order.size(); ++i) {
        if (m_selected.contains(m_order.at(i).id)) {
            last = i;
        }
    }
    moveSelected(std::min(int(m_order.size()), last + 2));
}

bool Arranger::removeSelected()
{
    if (m_busy || m_selected.isEmpty()) {
        return true;
    }
    QList<Item> order;
    for (const Item &item : std::as_const(m_order)) {
        if (!m_selected.contains(item.id)) {
            order << item;
        }
    }
    if (order.isEmpty()) {
        return false;
    }
    const int first = firstSelected();
    change(order);
    selectOnly(std::min(first, int(m_order.size()) - 1));
    return true;
}

void Arranger::undo()
{
    if (m_undo.isEmpty() || m_busy) {
        return;
    }
    m_redo << m_order;
    show(m_undo.takeLast());
    Q_EMIT orderChanged();
}

void Arranger::redo()
{
    if (m_redo.isEmpty() || m_busy) {
        return;
    }
    m_undo << m_order;
    show(m_redo.takeLast());
    Q_EMIT orderChanged();
}

QUrl Arranger::suggestedUrl() const
{
    const QFileInfo info(PdfDocument::instance()->path());
    const QString name = tr("%1 (arranged)").arg(info.completeBaseName());
    QString candidate = info.absolutePath() + QLatin1Char('/') + name + QStringLiteral(".pdf");
    for (int n = 2; QFileInfo::exists(candidate) && n < 100; ++n) {
        candidate = info.absolutePath() + QLatin1Char('/') + name + QStringLiteral(" %1.pdf").arg(n);
    }
    return QUrl::fromLocalFile(candidate);
}

void Arranger::setBusy(bool busy)
{
    if (busy != m_busy) {
        m_busy = busy;
        Q_EMIT busyChanged();
    }
}

void Arranger::save(const QUrl &url)
{
    const QString target = url.toLocalFile();
    if (!m_folder || m_busy || target.isEmpty() || m_order.isEmpty()) {
        return;
    }
    setBusy(true);
    // One argument a line on its input, so a password is never on a command
    // line for the rest of the PC to see. The open PDF comes first: what
    // belongs to the whole document, its protection too, is kept from it.
    QByteArray arguments = fileAt(0).toUtf8() + '\n';
    if (!m_password.isEmpty()) {
        arguments += "--password=" + m_password + '\n';
    }
    arguments += "--pages\n";
    for (int i = 0; i < m_order.size();) {
        const int file = m_order.at(i).file;
        QByteArrayList pages;
        for (; i < m_order.size() && m_order.at(i).file == file; ++i) {
            pages << QByteArray::number(m_order.at(i).page + 1);
        }
        arguments += (file == 0 ? QByteArray(".") : fileAt(file).toUtf8()) + '\n' + pages.join(',') + '\n';
    }
    arguments += "--\n" + written.toUtf8() + '\n';

    auto *process = new QProcess(this);
    process->setWorkingDirectory(m_folder->path());
    process->setStandardOutputFile(QProcess::nullDevice());
    connect(process, &QProcess::errorOccurred, this, [this, process](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            process->deleteLater();
            setBusy(false);
            Q_EMIT saved(tr("The PDF couldn't be written."));
        }
    });
    connect(process, &QProcess::finished, this, [this, process, target](int code, QProcess::ExitStatus status) {
        process->deleteLater();
        // 3 is a PDF with small faults that were put right on the way.
        if (status != QProcess::NormalExit || (code != 0 && code != 3)) {
            qWarning().noquote() << "qpdf:" << process->readAllStandardError().trimmed();
            setBusy(false);
            Q_EMIT saved(tr("The PDF couldn't be written."));
            return;
        }
        finish(target);
    });
    process->start(QStringLiteral("qpdf"), {QStringLiteral("@-")});
    process->write(arguments);
    process->closeWriteChannel();
}

void Arranger::finish(const QString &target)
{
    const QString made = m_folder->filePath(written);
    const auto failed = [this](const QString &why) {
        setBusy(false);
        Q_EMIT saved(why);
    };
    // Every page is there before anything is written over.
    const std::unique_ptr<Poppler::Document> check = Poppler::Document::load(made, m_password, m_password);
    if (!check || check->isLocked() || check->numPages() != m_order.size()) {
        failed(tr("The PDF couldn't be written."));
        return;
    }
    QFile from(made);
    QSaveFile to(target);
    if (!from.open(QIODevice::ReadOnly) || !to.open(QIODevice::WriteOnly)) {
        failed(tr("Reader can't write to that folder. Try saving it somewhere else, such as Documents."));
        return;
    }
    while (!from.atEnd()) {
        const QByteArray part = from.read(4 * 1024 * 1024);
        if (part.isEmpty() || to.write(part) != part.size()) {
            to.cancelWriting();
            break;
        }
    }
    if (!to.commit()) {
        failed(tr("The PDF couldn't be written. The disk may be full."));
        return;
    }
    from.close();
    setBusy(false);
    Q_EMIT saved(PdfDocument::instance()->openWritten(target));
}

QImage Arranger::render(int session, int file, int index, int pixelWidth)
{
    QMutexLocker locker(&m_lock);
    if (session != m_session || file < 0 || file >= int(m_files.size()) || pixelWidth <= 0) {
        return {};
    }
    const std::unique_ptr<Poppler::Page> page = m_files.at(file).document->page(index);
    const QSizeF size = page ? page->pageSizeF() : QSizeF();
    if (size.width() <= 0 || size.height() <= 0) {
        return {};
    }
    const double dpi = 72.0 * std::min(pixelWidth, 1000) / size.width();
    return page->renderToImage(dpi, dpi);
}

ArrangeProvider::ArrangeProvider()
{
    m_pool.setMaxThreadCount(1);
}

QQuickImageResponse *ArrangeProvider::requestImageResponse(const QString &id, const QSize &)
{
    auto *response = new PageResponse(id.split(QLatin1Char('/')));
    m_pool.start(response);
    return response;
}
