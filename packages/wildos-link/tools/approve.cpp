// wildos-link-approve: asks the user's linked phone to approve something
// done as root (sudo, an admin prompt, signing in), and checks the answer
// itself. Run as root by the PAM side:
//
//   wildos-link-approve USER KIND TITLE [CHANGES [SOURCE]]
//
// KIND is admin, signin, unlock or ssh. Exit 0: the phone approved and its
// signature checks out. 1: denied, or an answer that does not check out.
// 2: not available (no phone set up to approve for USER, or not in reach),
// so the caller asks for the password without a word.
//
// The phone keys that may approve for an account are the files in
// /etc/wildos/link-approvers/<uid>/, written by wildos-link-approvers
// behind the admin password. The request (its id, a random nonce and a
// 60 second expiry) is made here; the user's phone link only carries it,
// through a child that has dropped to the user to reach their session
// bus. So nothing running as the user can approve on the phone's behalf:
// it cannot sign with the phone's key.

#include "../src/crypto.h"

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QTextStream>
#include <QUuid>

#include <grp.h>
#include <pwd.h>
#include <signal.h>
#include <sys/prctl.h>
#include <sys/stat.h>
#include <unistd.h>

namespace
{
constexpr int Approved = 0;
constexpr int Refused = 1;
constexpr int Unavailable = 2;
constexpr int Seconds = 60;
const QString Registry = QStringLiteral("/etc/wildos/link-approvers");

// A file or folder only root can change.
bool rootOnly(const QString &path)
{
    struct stat st;
    return ::lstat(path.toLocal8Bit().constData(), &st) == 0 && st.st_uid == 0 && !(st.st_mode & (S_IWGRP | S_IWOTH));
}

// Relay mode, already running as the user: one request in on stdin, the
// phone's answer out on stdout.
int relay(const QString &deviceId)
{
    QTextStream in(stdin);
    const QString request = in.readAll();
    QDBusMessage call = QDBusMessage::createMethodCall(QStringLiteral("org.wildos.Link"), QStringLiteral("/org/wildos/Link"),
                                                       QStringLiteral("org.wildos.Link"), QStringLiteral("RelayApproval"));
    call << deviceId << request;
    const QDBusMessage reply = QDBusConnection::sessionBus().call(call, QDBus::Block, (Seconds + 10) * 1000);
    if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty()) {
        return reply.errorName().endsWith(QLatin1String(".Denied")) ? Refused : Unavailable;
    }
    QTextStream(stdout) << reply.arguments().first().toString();
    return Approved;
}
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    const QStringList args = app.arguments();
    if (args.size() == 3 && args.at(1) == QLatin1String("--relay")) {
        return relay(args.at(2));
    }
    if (args.size() < 4 || ::geteuid() != 0) {
        QTextStream(stderr) << "usage, as root: wildos-link-approve USER KIND TITLE [CHANGES [SOURCE]]\n";
        return Unavailable;
    }
    const QString kind = args.at(2);
    static const QStringList kinds = {QStringLiteral("admin"), QStringLiteral("signin"), QStringLiteral("unlock"), QStringLiteral("ssh")};
    const struct passwd *pw = ::getpwnam(args.at(1).toLocal8Bit().constData());
    if (!pw || pw->pw_uid == 0 || !kinds.contains(kind)) {
        return Unavailable;
    }
    const uid_t uid = pw->pw_uid;
    const gid_t gid = pw->pw_gid;
    const QByteArray userName = pw->pw_name;

    const QString folder = Registry + QLatin1Char('/') + QString::number(uid);
    if (!rootOnly(Registry) || !rootOnly(folder)) {
        return Unavailable;
    }
    const QStringList keys = QDir(folder).entryList({QStringLiteral("*.pub")}, QDir::Files);
    if (keys.isEmpty()) {
        return Unavailable;
    }

    const qint64 expiresAt = QDateTime::currentMSecsSinceEpoch() + Seconds * 1000;
    const QJsonObject request{
        {QStringLiteral("reqId"), QUuid::createUuid().toString(QUuid::WithoutBraces)},
        {QStringLiteral("nonce"), QString::fromLatin1(Crypto::randomBytes(32).toBase64())},
        {QStringLiteral("kind"), kind},
        {QStringLiteral("title"), args.at(3).left(200)},
        {QStringLiteral("changes"), args.value(4).left(500)},
        {QStringLiteral("source"), args.value(5).left(200)},
        {QStringLiteral("expiresAt"), expiresAt},
    };
    const QByteArray requestJson = QJsonDocument(request).toJson(QJsonDocument::Compact);

    bool anyReached = false;
    for (const QString &name : keys) {
        const QString path = folder + QLatin1Char('/') + name;
        QFile file(path);
        if (!rootOnly(path) || !file.open(QIODevice::ReadOnly)) {
            continue;
        }
        const QByteArray key = QByteArray::fromBase64(file.readAll().trimmed());
        const QString deviceId = name.chopped(4);
        if (key.size() != 32 || Crypto::deviceId(key) != deviceId) {
            continue;
        }

        QProcess child;
        child.setProgram(QCoreApplication::applicationFilePath());
        child.setArguments({QStringLiteral("--relay"), deviceId});
        QProcessEnvironment env;
        env.insert(QStringLiteral("DBUS_SESSION_BUS_ADDRESS"), QStringLiteral("unix:path=/run/user/%1/bus").arg(uid));
        env.insert(QStringLiteral("HOME"), QString::fromLocal8Bit(pw->pw_dir));
        env.insert(QStringLiteral("LANG"), QStringLiteral("C.UTF-8"));
        child.setProcessEnvironment(env);
        // The child becomes the user for good before it runs, and goes if
        // this process goes (the password was typed instead).
        child.setChildProcessModifier([uid, gid, userName] {
            ::prctl(PR_SET_PDEATHSIG, SIGTERM);
            if (::initgroups(userName.constData(), gid) != 0 || ::setgid(gid) != 0 || ::setuid(uid) != 0 || ::setuid(0) == 0) {
                ::_exit(Unavailable);
            }
        });
        child.start();
        child.write(requestJson);
        child.closeWriteChannel();
        if (!child.waitForFinished((Seconds + 15) * 1000)) {
            child.kill();
            return Refused;
        }
        if (child.exitCode() == Unavailable) {
            continue;
        }
        anyReached = true;
        if (child.exitCode() != Approved) {
            return Refused;
        }

        const QJsonObject response = QJsonDocument::fromJson(child.readAllStandardOutput()).object();
        const QString decision = response.value(QStringLiteral("decision")).toString();
        const QByteArray signature = QByteArray::fromBase64(response.value(QStringLiteral("sig")).toString().toLatin1());
        const bool valid = response.value(QStringLiteral("reqId")) == request.value(QStringLiteral("reqId"))
            && response.value(QStringLiteral("nonce")) == request.value(QStringLiteral("nonce"))
            && QDateTime::currentMSecsSinceEpoch() <= expiresAt && decision == QLatin1String("approve")
            && Crypto::verify(key, Crypto::canonicalJson(request) + decision.toUtf8(), signature);
        return valid ? Approved : Refused;
    }
    return anyReached ? Refused : Unavailable;
}
