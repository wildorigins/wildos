// "Send to your phone" in every Share menu (Files and other KDE apps, via
// Purpose): each chosen file goes to the linked phone that is in reach,
// through org.wildos.Link's SendPayload. Listed only while the phone link
// is running, which it is from sign-in once a phone is paired.

#include <KPluginFactory>
#include <Purpose/PluginBase>

#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusUnixFileDescriptor>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrl>

namespace
{
const QString Service = QStringLiteral("org.wildos.Link");
const QString Path = QStringLiteral("/org/wildos/Link");

QString reachablePhone()
{
    const QDBusMessage reply =
        QDBusConnection::sessionBus().call(QDBusMessage::createMethodCall(Service, Path, Service, QStringLiteral("Devices")));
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
        }
    }
    arg.endArray();
    return found;
}
}

class SendToPhoneJob : public Purpose::Job
{
    Q_OBJECT

public:
    using Purpose::Job::Job;

    void start() override
    {
        const QString phone = reachablePhone();
        if (phone.isEmpty()) {
            setError(1);
            setErrorText(tr("Your phone is not in reach, or has Files and photos switched off."));
            emitResult();
            return;
        }
        int sent = 0;
        for (const QJsonValue &value : data().value(QStringLiteral("urls")).toArray()) {
            const QUrl url(value.toString());
            QFile file(url.toLocalFile());
            if (!url.isLocalFile() || !QFileInfo(file).isFile() || !file.open(QIODevice::ReadOnly)) {
                continue;
            }
            QDBusMessage call = QDBusMessage::createMethodCall(Service, Path, Service, QStringLiteral("SendPayload"));
            const QString body = QString::fromUtf8(QJsonDocument(QJsonObject{{QStringLiteral("filename"), QFileInfo(file).fileName()}})
                                                       .toJson(QJsonDocument::Compact));
            call << phone << QStringLiteral("kdeconnect.share.request") << body << QVariant::fromValue(QDBusUnixFileDescriptor(file.handle()))
                 << qint64(file.size());
            if (QDBusConnection::sessionBus().call(call).type() == QDBusMessage::ReplyMessage) {
                ++sent;
            }
        }
        if (sent == 0) {
            setError(1);
            setErrorText(tr("Nothing could be sent. Only files on this computer can go to your phone."));
        }
        emitResult();
    }
};

class SendToPhonePlugin : public Purpose::PluginBase
{
    Q_OBJECT

public:
    using Purpose::PluginBase::PluginBase;

    Purpose::Job *createJob() const override
    {
        return new SendToPhoneJob(nullptr);
    }
};

K_PLUGIN_CLASS_WITH_JSON(SendToPhonePlugin, "wildoslinkplugin.json")

#include "wildoslinkplugin.moc"
