// wildos-link-approvers: which phones may approve root actions for an
// account, run through pkexec for the person who asked (PKEXEC_UID):
//
//   wildos-link-approvers-add DEVICE_ID KEY    (admin password, every time)
//   wildos-link-approvers-remove DEVICE_ID     (no password: taking a way
//                                               in away is always safe)
// One program under the two names, so polkit can ask differently for each.
//
// KEY is the phone's raw Ed25519 public key, base64; DEVICE_ID must be the
// id that key gives. Each is a root-owned file in
// /etc/wildos/link-approvers/<uid>/, read by wildos-link-approve.

#include "../src/crypto.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QRegularExpression>
#include <QSaveFile>
#include <QTextStream>

#include <sys/stat.h>
#include <unistd.h>

namespace
{
const QString Registry = QStringLiteral("/etc/wildos/link-approvers");

int fail(const QString &message)
{
    QTextStream(stderr) << message << '\n';
    return 1;
}
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    // The name says what to do: ...-add or ...-remove.
    QStringList args = app.arguments().mid(1);
    const QString self = QCoreApplication::applicationFilePath();
    args.prepend(self.endsWith(QLatin1String("-add")) ? QStringLiteral("add") : self.endsWith(QLatin1String("-remove")) ? QStringLiteral("remove") : QString());
    bool ok = false;
    const uint uid = qEnvironmentVariable("PKEXEC_UID").toUInt(&ok);
    if (::geteuid() != 0 || !ok || uid == 0) {
        return fail(QStringLiteral("Run through pkexec, for an account other than root."));
    }
    static const QRegularExpression idPattern(QStringLiteral("^[0-9a-f]{32}$"));
    if (args.size() < 2 || !idPattern.match(args.at(1)).hasMatch()) {
        return fail(QStringLiteral("usage: wildos-link-approvers-add DEVICE_ID KEY | wildos-link-approvers-remove DEVICE_ID"));
    }
    const QString deviceId = args.at(1);
    const QString folder = Registry + QLatin1Char('/') + QString::number(uid);
    const QString path = folder + QLatin1Char('/') + deviceId + QStringLiteral(".pub");

    if (args.at(0) == QLatin1String("remove") && args.size() == 2) {
        QFile::remove(path);
        return 0;
    }
    if (args.at(0) != QLatin1String("add") || args.size() != 3) {
        return fail(QStringLiteral("usage: wildos-link-approvers-add DEVICE_ID KEY | wildos-link-approvers-remove DEVICE_ID"));
    }
    const QByteArray key = QByteArray::fromBase64(args.at(2).toLatin1());
    if (key.size() != 32 || Crypto::deviceId(key) != deviceId) {
        return fail(QStringLiteral("That key is not this device's."));
    }
    ::umask(022);
    if (!QDir().mkpath(folder)) {
        return fail(QStringLiteral("Cannot make %1").arg(folder));
    }
    QFile::setPermissions(Registry, QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner | QFile::ReadGroup | QFile::ExeGroup
                                        | QFile::ReadOther | QFile::ExeOther);
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        return fail(QStringLiteral("Cannot write %1").arg(path));
    }
    file.write(key.toBase64() + '\n');
    return file.commit() ? 0 : fail(QStringLiteral("Cannot write %1").arg(path));
}
