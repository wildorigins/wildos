// phone:/ in Files and every KDE app: the linked phone's shared folders,
// read-only, through the phone link. Listing asks the phone with
// wildos.files.browse {path} and takes its wildos.files.listing {path,
// entries, error}; opening a file asks with wildos.files.fetch {path} and
// takes wildos.files.file {path, size} with the file as payload.

#include <KIO/WorkerBase>

#include <QCoreApplication>
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusUnixFileDescriptor>
#include <QEventLoop>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMimeDatabase>
#include <QStandardPaths>
#include <QTemporaryFile>
#include <QTimer>

#include <sys/stat.h>

class KIOPluginForMetaData : public QObject
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "org.kde.kio.worker.phone" FILE "phone.json")
};

namespace
{
const QString Service = QStringLiteral("org.wildos.Link");
const QString Path = QStringLiteral("/org/wildos/Link");
constexpr int AnswerMs = 15000;
}

// Waits for one packet of a type from the phone whose body matches.
class Waiter : public QObject
{
    Q_OBJECT

public:
    Waiter(const QString &type, const QString &path)
        : m_type(type)
        , m_path(path)
    {
        QDBusConnection::sessionBus().connect(Service, Path, Service, QStringLiteral("PacketReceived"), {type}, QString(), this,
                                              SLOT(onPacket(QString, QString, QString, qlonglong, bool)));
    }

    bool wait()
    {
        QEventLoop loop;
        connect(this, &Waiter::done, &loop, &QEventLoop::quit);
        QTimer::singleShot(AnswerMs, &loop, &QEventLoop::quit);
        if (!m_got) {
            loop.exec();
        }
        return m_got;
    }

    QJsonObject body;
    qint64 packetId = 0;
    bool hasPayload = false;

Q_SIGNALS:
    void done();

private Q_SLOTS:
    void onPacket(const QString &type, const QString &, const QString &json, qlonglong id, bool payload)
    {
        const QJsonObject object = QJsonDocument::fromJson(json.toUtf8()).object();
        if (m_got || type != m_type || object.value(QStringLiteral("path")).toString() != m_path) {
            return;
        }
        body = object;
        packetId = id;
        hasPayload = payload;
        m_got = true;
        Q_EMIT done();
    }

private:
    QString m_type;
    QString m_path;
    bool m_got = false;
};

class PhoneWorker : public KIO::WorkerBase
{
public:
    PhoneWorker(const QByteArray &pool, const QByteArray &app)
        : WorkerBase(QByteArrayLiteral("phone"), pool, app)
    {
    }

    KIO::WorkerResult listDir(const QUrl &url) override
    {
        QJsonObject listing;
        if (const KIO::WorkerResult result = ask(url, QStringLiteral("wildos.files.browse"), QStringLiteral("wildos.files.listing"), listing);
            !result.success()) {
            return result;
        }
        for (const QJsonValue &value : listing.value(QStringLiteral("entries")).toArray()) {
            listEntry(entryFor(value.toObject()));
        }
        KIO::UDSEntry dot;
        dot.fastInsert(KIO::UDSEntry::UDS_NAME, QStringLiteral("."));
        dot.fastInsert(KIO::UDSEntry::UDS_FILE_TYPE, S_IFDIR);
        dot.fastInsert(KIO::UDSEntry::UDS_ACCESS, 0500);
        listEntry(dot);
        return KIO::WorkerResult::pass();
    }

    KIO::WorkerResult stat(const QUrl &url) override
    {
        const QString path = clean(url);
        if (path == QLatin1String("/")) {
            KIO::UDSEntry root;
            root.fastInsert(KIO::UDSEntry::UDS_NAME, QStringLiteral("."));
            root.fastInsert(KIO::UDSEntry::UDS_DISPLAY_NAME, m_phoneName.isEmpty() ? QStringLiteral("Phone") : m_phoneName);
            root.fastInsert(KIO::UDSEntry::UDS_FILE_TYPE, S_IFDIR);
            root.fastInsert(KIO::UDSEntry::UDS_ACCESS, 0500);
            statEntry(root);
            return KIO::WorkerResult::pass();
        }
        // The phone lists the folder it is in, which says what it is.
        QUrl parent = url.adjusted(QUrl::RemoveFilename | QUrl::StripTrailingSlash);
        if (parent.path().isEmpty()) {
            parent.setPath(QStringLiteral("/"));
        }
        QJsonObject listing;
        if (const KIO::WorkerResult result = ask(parent, QStringLiteral("wildos.files.browse"), QStringLiteral("wildos.files.listing"), listing);
            !result.success()) {
            return result;
        }
        const QString name = path.section(QLatin1Char('/'), -1);
        for (const QJsonValue &value : listing.value(QStringLiteral("entries")).toArray()) {
            if (value.toObject().value(QStringLiteral("name")).toString() == name) {
                statEntry(entryFor(value.toObject()));
                return KIO::WorkerResult::pass();
            }
        }
        return KIO::WorkerResult::fail(KIO::ERR_DOES_NOT_EXIST, url.toDisplayString());
    }

    KIO::WorkerResult get(const QUrl &url) override
    {
        const QString phone = phoneId();
        if (phone.isEmpty()) {
            return KIO::WorkerResult::fail(KIO::ERR_CANNOT_CONNECT, tr("Your phone is not in reach, or has Files and photos switched off."));
        }
        const QString path = clean(url);
        Waiter waiter(QStringLiteral("wildos.files.file"), path);
        if (!send(phone, QStringLiteral("wildos.files.fetch"), path)) {
            return KIO::WorkerResult::fail(KIO::ERR_CANNOT_CONNECT, tr("Your phone is not in reach."));
        }
        if (!waiter.wait()) {
            return KIO::WorkerResult::fail(KIO::ERR_SERVER_TIMEOUT, tr("Your phone did not answer."));
        }
        if (!waiter.hasPayload) {
            return KIO::WorkerResult::fail(KIO::ERR_CANNOT_OPEN_FOR_READING, url.toDisplayString());
        }
        // Fetched whole into a private temporary file, then handed on.
        QTemporaryFile temp(QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation) + QStringLiteral("/phone-XXXXXX"));
        if (!temp.open()) {
            return KIO::WorkerResult::fail(KIO::ERR_CANNOT_WRITE, temp.fileName());
        }
        QDBusMessage fetch = QDBusMessage::createMethodCall(Service, Path, Service, QStringLiteral("FetchPayload"));
        fetch << phone << waiter.packetId << QVariant::fromValue(QDBusUnixFileDescriptor(temp.handle()));
        const QDBusMessage reply = QDBusConnection::sessionBus().call(fetch, QDBus::Block, 10 * 60 * 1000);
        if (reply.type() != QDBusMessage::ReplyMessage) {
            return KIO::WorkerResult::fail(KIO::ERR_CANNOT_READ, reply.errorMessage());
        }
        temp.seek(0);
        mimeType(QMimeDatabase().mimeTypeForFileNameAndData(path, temp.peek(512)).name());
        totalSize(temp.size());
        while (!temp.atEnd()) {
            data(temp.read(256 * 1024));
        }
        data(QByteArray());
        return KIO::WorkerResult::pass();
    }

private:
    static QString clean(const QUrl &url)
    {
        QString path = url.adjusted(QUrl::NormalizePathSegments | QUrl::StripTrailingSlash).path();
        return path.isEmpty() ? QStringLiteral("/") : path;
    }

    static QString tr(const char *text)
    {
        return QCoreApplication::translate("PhoneWorker", text);
    }

    QString phoneId()
    {
        const QDBusMessage reply = QDBusConnection::sessionBus().call(QDBusMessage::createMethodCall(Service, Path, Service, QStringLiteral("Devices")));
        if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty()) {
            return {};
        }
        const QDBusArgument arg = reply.arguments().first().value<QDBusArgument>();
        QString found;
        arg.beginArray();
        while (!arg.atEnd()) {
            QVariantMap device;
            arg >> device;
            if (found.isEmpty() && device.value(QStringLiteral("type")).toString() == QLatin1String("phone")
                && device.value(QStringLiteral("features")).toStringList().contains(QStringLiteral("share"))) {
                found = device.value(QStringLiteral("id")).toString();
                m_phoneName = device.value(QStringLiteral("name")).toString();
            }
        }
        arg.endArray();
        return found;
    }

    static bool send(const QString &phone, const QString &type, const QString &path)
    {
        QDBusMessage call = QDBusMessage::createMethodCall(Service, Path, Service, QStringLiteral("Send"));
        call << phone << type << QString::fromUtf8(QJsonDocument(QJsonObject{{QStringLiteral("path"), path}}).toJson(QJsonDocument::Compact));
        return QDBusConnection::sessionBus().call(call).type() == QDBusMessage::ReplyMessage;
    }

    KIO::WorkerResult ask(const QUrl &url, const QString &type, const QString &answer, QJsonObject &out)
    {
        const QString phone = phoneId();
        if (phone.isEmpty()) {
            return KIO::WorkerResult::fail(KIO::ERR_CANNOT_CONNECT, tr("Your phone is not in reach, or has Files and photos switched off."));
        }
        const QString path = clean(url);
        Waiter waiter(answer, path);
        if (!send(phone, type, path)) {
            return KIO::WorkerResult::fail(KIO::ERR_CANNOT_CONNECT, tr("Your phone is not in reach."));
        }
        if (!waiter.wait()) {
            return KIO::WorkerResult::fail(KIO::ERR_SERVER_TIMEOUT, tr("Your phone did not answer."));
        }
        const QString error = waiter.body.value(QStringLiteral("error")).toString();
        if (error == QLatin1String("missing")) {
            return KIO::WorkerResult::fail(KIO::ERR_DOES_NOT_EXIST, url.toDisplayString());
        }
        if (!error.isEmpty()) {
            return KIO::WorkerResult::fail(KIO::ERR_ACCESS_DENIED, url.toDisplayString());
        }
        out = waiter.body;
        return KIO::WorkerResult::pass();
    }

    static KIO::UDSEntry entryFor(const QJsonObject &item)
    {
        KIO::UDSEntry entry;
        const bool dir = item.value(QStringLiteral("dir")).toBool();
        // Names are file names only; anything with a slash is skipped.
        const QString name = item.value(QStringLiteral("name")).toString().section(QLatin1Char('/'), -1);
        entry.fastInsert(KIO::UDSEntry::UDS_NAME, name);
        entry.fastInsert(KIO::UDSEntry::UDS_FILE_TYPE, dir ? S_IFDIR : S_IFREG);
        entry.fastInsert(KIO::UDSEntry::UDS_ACCESS, dir ? 0500 : 0400);
        if (!dir) {
            entry.fastInsert(KIO::UDSEntry::UDS_SIZE, item.value(QStringLiteral("size")).toInteger());
        }
        entry.fastInsert(KIO::UDSEntry::UDS_MODIFICATION_TIME, item.value(QStringLiteral("mtime")).toInteger() / 1000);
        return entry;
    }

    QString m_phoneName;
};

extern "C" Q_DECL_EXPORT int kdemain(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("kio_phone"));
    if (argc != 4) {
        return 1;
    }
    PhoneWorker worker(argv[2], argv[3]);
    worker.dispatchLoop();
    return 0;
}

#include "phoneworker.moc"
