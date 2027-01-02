#pragma once

#include <QAbstractListModel>
#include <QMutex>
#include <QQmlEngine>
#include <QQuickImageProvider>
#include <QSet>
#include <QTemporaryDir>
#include <QThreadPool>
#include <QUrl>

#include <memory>
#include <vector>

namespace Poppler
{
class Document;
}

// Arrange pages: the open PDF's pages and those of any PDF added to it, in
// the order they will have. Nothing is written until save(), which has qpdf
// put the pages together in a new file; the files they come from are only
// read.
class Arranger : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(int count READ count NOTIFY orderChanged)
    Q_PROPERTY(int selectedCount READ selectedCount NOTIFY selectionChanged)
    // More than one file, so each page says which it came from.
    Q_PROPERTY(bool several READ several NOTIFY orderChanged)
    Q_PROPERTY(bool changed READ changed NOTIFY orderChanged)
    Q_PROPERTY(bool canUndo READ canUndo NOTIFY orderChanged)
    Q_PROPERTY(bool canRedo READ canRedo NOTIFY orderChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)

public:
    enum Role { SourceRole = Qt::UserRole + 1, ShapeRole, FromRole, ChosenRole };

    static Arranger *instance();
    static Arranger *create(QQmlEngine *, QJSEngine *);
    ~Arranger() override;

    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const;
    int selectedCount() const;
    bool several() const;
    bool changed() const;
    bool canUndo() const;
    bool canRedo() const;
    bool busy() const;

    // Starts with the open PDF's pages as they are now, notes that are not
    // saved yet included. "" or why not.
    Q_INVOKABLE QString begin();
    Q_INVOKABLE void end();
    // Puts every page of these PDFs in before `at`, or at the end for -1,
    // and selects them. "" or why one of them was left out.
    Q_INVOKABLE QString add(const QList<QUrl> &urls, int at = -1);

    Q_INVOKABLE void selectOnly(int index);
    Q_INVOKABLE void toggle(int index);
    Q_INVOKABLE void selectTo(int index);
    Q_INVOKABLE void selectAll();
    Q_INVOKABLE bool isSelected(int index) const;
    // The first selected page, or -1.
    Q_INVOKABLE int firstSelected() const;
    // The selected pages go together before the page now at `at`.
    Q_INVOKABLE void moveSelected(int at);
    Q_INVOKABLE void stepSelected(int by);
    // False when nothing would be left.
    Q_INVOKABLE bool removeSelected();
    Q_INVOKABLE void undo();
    Q_INVOKABLE void redo();

    Q_INVOKABLE QUrl suggestedUrl() const;
    // Answers with saved().
    Q_INVOKABLE void save(const QUrl &url);

    // For ArrangeProvider, on a worker thread.
    QImage render(int session, int file, int page, int pixelWidth);

Q_SIGNALS:
    void orderChanged();
    void selectionChanged();
    void busyChanged();
    // "" when the file was written and opened, otherwise why not.
    void saved(const QString &error);

private:
    struct Item {
        int id = 0;
        int file = 0;
        int page = 0;
        bool operator==(const Item &) const = default;
    };
    struct File {
        QString name;
        std::unique_ptr<Poppler::Document> document;
        QList<double> shapes;
    };

    explicit Arranger(QObject *parent = nullptr);
    QList<Item> itemsOf(int file);
    void change(const QList<Item> &order);
    void show(const QList<Item> &order);
    void select(const QSet<int> &ids);
    void finish(const QString &target);
    void setBusy(bool busy);

    QMutex m_lock; // m_files and m_session, which the worker threads read
    std::vector<File> m_files;
    int m_session = 0;
    std::unique_ptr<QTemporaryDir> m_folder;
    QByteArray m_password;
    QList<Item> m_first;
    QList<Item> m_order;
    QList<QList<Item>> m_undo;
    QList<QList<Item>> m_redo;
    QSet<int> m_selected;
    int m_anchor = -1;
    int m_ids = 0;
    bool m_busy = false;
};

// image://arrange/<session>/<file>/<page>/<pixel width>
class ArrangeProvider : public QQuickAsyncImageProvider
{
public:
    ArrangeProvider();
    QQuickImageResponse *requestImageResponse(const QString &id, const QSize &requestedSize) override;

private:
    QThreadPool m_pool;
};
