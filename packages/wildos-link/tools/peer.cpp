// wildos-link-peer: a command-line fake phone that speaks Protocol v1, so
// every desktop feature can be tested without the real phone (and the
// phone side can use it in reverse with --type desktop). It runs the same
// service code as the daemon, without D-Bus.
//
//   wildos-link-peer pair <host>        pair with a device in pairing mode
//                                       (USB pairing, port 1717), accepting
//                                       the code once both screens show it
//   wildos-link-peer link <other dir>   make this folder's device and that
//                                       one's a linked pair, with no code to
//                                       compare, for tests of two PCs
//   wildos-link-peer run [script]       connect to the paired device and
//                                       run a script, from a file or stdin
//
// Script lines (# starts a comment):
//   send <type> <json body>    send one packet
//   sendfile <type> <path> <json body>
//                              send one packet with the file as payload
//   wait <seconds>             wait, printing what arrives
//   approve yes|no             answer approval requests from now on
//   feature <name> on|off      this side's switch for the paired device; a
//                              phone's for ganger starts off
//   open <json>                open a stream to the PC's Ganger, as the phone
//                              app does: open {"kind":"phone"}
//   say <text>                 send that stream a line
//   shut                       end it, once the PC has too
// Call audio the other side opens is echoed straight back. With --files DIR
// it shares that folder read-only, as Wild OS Mobile does for phone:/.
// With --discovery-port 1718 it finds and is found by lost paired devices
// on the network as the daemon does.
// With --screen FILE it answers wildos.screen.request with that JPEG as the
// phone's screen (--screen-size WxH, default 160x346), and with
// --screen unavailable it answers as a locked phone does.
//   quit
// With --texts FILE it has conversations, as the Android app does: FILE is
// JSON with "contacts" ({name, numbers}) and "conversations" ({thread,
// people: [{address, name}], messages: [{id, body, ago (seconds), type, read,
// attachments}]}). A text sent to a number ending in 13 fails. --old-texts
// leaves out what only newer apps say (wildos.sms.*).
// With --ganger DIR it carries the Ganger in that folder, as the daemon does.
// Without, a stream opened here is sent straight back.
// Everything received is printed as "<- type body"; a payload that comes
// with a packet is fetched into the peer's directory and its size printed.

#include "../src/callaudio.h"
#include "../src/crypto.h"
#include "../src/ganger.h"
#include "../src/pairing.h"
#include "../src/service.h"
#include "../src/store.h"
#include "../src/tlssocket.h"

#include <QCommandLineParser>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSocketNotifier>
#include <QStandardPaths>
#include <QTcpSocket>
#include <QTextStream>
#include <QTimer>

#include <cstdio>

namespace
{
QTextStream out(stdout);

void say(const QString &text)
{
    out << text << Qt::endl;
}
}

class Runner : public QObject
{
public:
    Runner(Service *service, QIODevice *input, const QString &dir, const QString &files, const QString &screen, const QString &screenSize,
           const QString &texts, bool oldTexts, const QString &ganger)
        : m_service(service)
        , m_input(input)
        , m_dir(dir)
        , m_files(files)
        , m_screen(screen)
        , m_screenSize(screenSize)
        , m_oldTexts(oldTexts)
    {
        if (QFile file(texts); !texts.isEmpty() && file.open(QIODevice::ReadOnly)) {
            m_texts = QJsonDocument::fromJson(file.readAll()).object();
        }
        connect(service, &Service::PacketReceived, this,
                [this](const QString &type, const QString &id, const QString &body, qint64 packetId, bool hasPayload) {
                    say(QStringLiteral("<- %1 %2").arg(type, body));
                    if (type == QLatin1String("wildos.screen.request") && !m_screen.isEmpty()) {
                        answerScreen(id);
                        return;
                    }
                    if (!m_texts.isEmpty() && (type.startsWith(QLatin1String("kdeconnect.sms.")) || type.startsWith(QLatin1String("wildos.sms.")))
                        && !hasPayload) {
                        serveTexts(id, type, QJsonDocument::fromJson(body.toUtf8()).object());
                        return;
                    }
                    if (type.startsWith(QLatin1String("wildos.files.")) && !m_files.isEmpty()) {
                        serveFiles(id, type, QJsonDocument::fromJson(body.toUtf8()).object().value(QStringLiteral("path")).toString());
                        return;
                    }
                    if (hasPayload) {
                        auto *file = new QFile(m_dir + QStringLiteral("/received-") + QString::number(packetId), this);
                        file->open(QIODevice::WriteOnly);
                        m_service->fetchPayload(id, packetId, file, [file](bool ok, const QString &error) {
                            file->close();
                            say(ok ? QStringLiteral("<- payload %1 bytes").arg(file->size()) : QStringLiteral("!! payload failed: %1").arg(error));
                            file->deleteLater();
                        });
                    }
                });
        connect(service, &Service::ApprovalRequested, this, [this](const QString &reqId, const QVariantMap &request) {
            say(QStringLiteral("<- approval %1: %2").arg(request.value(QStringLiteral("kind")).toString(),
                                                          request.value(QStringLiteral("title")).toString()));
            if (!m_answer.isEmpty()) {
                m_service->RespondApproval(reqId, m_answer);
                say(QStringLiteral("-> %1").arg(m_answer));
            }
        });
        connect(service, &Service::DeviceChanged, this, [this](const QString &id, const QVariantMap &device) {
            if (device.value(QStringLiteral("reachable")).toBool() && m_target.isEmpty()) {
                m_target = id;
                say(QStringLiteral("connected to %1").arg(device.value(QStringLiteral("name")).toString()));
                if (!m_texts.isEmpty() && !m_oldTexts) {
                    m_service->sendPacket(id, Packet::make(QStringLiteral("wildos.sms.status"),
                                                           {{QStringLiteral("results"), true}, {QStringLiteral("pictures"), true}, {QStringLiteral("history"), true}}));
                }
                next();
            }
        });
        if (ganger.isEmpty()) {
            service->setGangerHandler([](const QString &, const Packet &packet) {
                say(QStringLiteral("<- %1 %2").arg(packet.type, QString::fromUtf8(QJsonDocument(packet.body).toJson(QJsonDocument::Compact))));
            });
            service->setStreamHandler(PacketType::GangerStream, [this](const QString &, const Packet &first, TlsSocket *socket) {
                say(QStringLiteral("<- stream %1").arg(first.type));
                echo(socket);
            });
        } else {
            new Ganger(service, ganger, this);
        }
        service->setStreamHandler(PacketType::CallAudio, [this](const QString &, const Packet &first, TlsSocket *socket) {
            say(QStringLiteral("<- stream %1").arg(first.type));
            auto *audio = new CallAudio(socket, false, this);
            audio->setEcho(true);
            connect(audio, &CallAudio::finished, this, [audio] {
                say(QStringLiteral("<- call audio ended after %1 frames").arg(audio->framesReceived()));
                audio->deleteLater();
            });
            audio->start();
        });
        connect(service, &Service::DeviceRemoved, this, [](const QString &id) {
            say(QStringLiteral("unpaired by %1").arg(id));
            QCoreApplication::exit(0);
        });
    }

private:
    void echo(TlsSocket *socket)
    {
        socket->setParent(this);
        const auto pass = [socket] {
            while (socket->bytesAvailable() > 0 && socket->bytesToWrite() < 256 * 1024) {
                socket->write(socket->read(64 * 1024));
            }
            if (socket->peerFinished() && socket->bytesAvailable() == 0) {
                socket->disconnectFromHost();
            }
        };
        connect(socket, &TlsSocket::readyRead, this, pass);
        connect(socket, &TlsSocket::bytesWritten, this, pass);
        connect(socket, &TlsSocket::readChannelFinished, this, pass);
        connect(socket, &TlsSocket::disconnected, socket, &QObject::deleteLater);
        pass();
    }

    void openGanger(const QByteArray &first)
    {
        m_service->openStream(m_target, Packet::make(PacketType::GangerStream, QJsonDocument::fromJson(first).object()), [this](TlsSocket *socket) {
            if (!socket) {
                say(QStringLiteral("!! the stream did not open (feature off or not reachable)"));
                next();
                return;
            }
            say(QStringLiteral("-> stream open"));
            m_stream = socket;
            socket->setParent(this);
            const auto print = [socket] {
                while (socket->canReadLine()) {
                    say(QStringLiteral("<- stream: %1").arg(QString::fromUtf8(socket->readLine()).trimmed()));
                }
            };
            connect(socket, &TlsSocket::readyRead, this, print);
            connect(socket, &TlsSocket::disconnected, this, [print, socket] {
                print();
                say(QStringLiteral("<- stream closed"));
                socket->deleteLater();
            });
            next();
        });
    }

    // The shared folder's file for a phone:/ path, or empty if it would
    // leave the folder.
    QString local(const QString &path) const
    {
        const QString root = QDir(m_files).canonicalPath();
        const QString full = QFileInfo(root + QLatin1Char('/') + path).canonicalFilePath();
        return full == root || full.startsWith(root + QLatin1Char('/')) ? full : QString();
    }

    void answerScreen(const QString &id)
    {
        if (m_screen == QLatin1String("unavailable")) {
            m_service->sendPacket(id, Packet::make(QStringLiteral("wildos.screen"), {{QStringLiteral("unavailable"), true}}));
            say(QStringLiteral("-> wildos.screen unavailable"));
            return;
        }
        auto *file = new QFile(m_screen);
        if (!file->open(QIODevice::ReadOnly)) {
            delete file;
            say(QStringLiteral("!! cannot read %1").arg(m_screen));
            return;
        }
        const qint64 size = file->size();
        const QJsonObject body{{QStringLiteral("width"), m_screenSize.section(QLatin1Char('x'), 0, 0).toInt()},
                               {QStringLiteral("height"), m_screenSize.section(QLatin1Char('x'), 1, 1).toInt()}};
        const qint64 sent = m_service->sendWithPayload(id, Packet::make(QStringLiteral("wildos.screen"), body), file, size);
        say(sent ? QStringLiteral("-> wildos.screen with %1 bytes").arg(size) : QStringLiteral("!! wildos.screen not sent"));
    }

    void serveFiles(const QString &id, const QString &type, const QString &path)
    {
        const QString full = local(path);
        if (type == QLatin1String("wildos.files.browse")) {
            QJsonObject reply{{QStringLiteral("path"), path}};
            if (full.isEmpty() || !QFileInfo(full).isDir()) {
                reply.insert(QStringLiteral("error"), QStringLiteral("missing"));
            } else {
                QJsonArray entries;
                for (const QFileInfo &info : QDir(full).entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot, QDir::Name)) {
                    entries.append(QJsonObject{{QStringLiteral("name"), info.fileName()},
                                               {QStringLiteral("dir"), info.isDir()},
                                               {QStringLiteral("size"), info.size()},
                                               {QStringLiteral("mtime"), info.lastModified().toMSecsSinceEpoch()}});
                }
                reply.insert(QStringLiteral("entries"), entries);
            }
            m_service->sendPacket(id, Packet::make(QStringLiteral("wildos.files.listing"), reply));
        } else if (type == QLatin1String("wildos.files.fetch")) {
            auto *file = new QFile(full);
            if (full.isEmpty() || !QFileInfo(full).isFile() || !file->open(QIODevice::ReadOnly)) {
                delete file;
                m_service->sendPacket(id, Packet::make(QStringLiteral("wildos.files.file"), {{QStringLiteral("path"), path}, {QStringLiteral("error"), QStringLiteral("missing")}}));
                return;
            }
            const qint64 size = file->size();
            m_service->sendWithPayload(id, Packet::make(QStringLiteral("wildos.files.file"), {{QStringLiteral("path"), path}, {QStringLiteral("size"), size}}), file, size);
        }
    }

    QJsonObject textOf(const QJsonObject &conversation, const QJsonObject &message) const
    {
        QJsonArray people;
        for (const QJsonValue &person : conversation.value(QStringLiteral("people")).toArray()) {
            // The one who wrote it comes first.
            const bool first = person.toObject().value(QStringLiteral("address")) == message.value(QStringLiteral("from"));
            people.insert(first ? 0 : people.size(), person);
        }
        QJsonObject out{{QStringLiteral("_id"), message.value(QStringLiteral("id"))},
                        {QStringLiteral("thread_id"), conversation.value(QStringLiteral("thread"))},
                        {QStringLiteral("body"), message.value(QStringLiteral("body"))},
                        {QStringLiteral("date"), double(m_started - qint64(message.value(QStringLiteral("ago")).toDouble() * 1000))},
                        {QStringLiteral("type"), message.value(QStringLiteral("type")).toInt(1)},
                        {QStringLiteral("read"), message.value(QStringLiteral("read")).toInt(1)},
                        {QStringLiteral("addresses"), people}};
        if (message.contains(QStringLiteral("attachments"))) {
            out.insert(QStringLiteral("attachments"), message.value(QStringLiteral("attachments")));
        }
        return out;
    }

    void serveTexts(const QString &id, const QString &type, const QJsonObject &body)
    {
        const QJsonArray conversations = m_texts.value(QStringLiteral("conversations")).toArray();
        QJsonArray messages;
        if (type == QLatin1String("kdeconnect.sms.request_conversations")) {
            for (const QJsonValue &c : conversations) {
                messages.append(textOf(c.toObject(), c.toObject().value(QStringLiteral("messages")).toArray().last().toObject()));
            }
            m_service->sendPacket(id, Packet::make(QStringLiteral("kdeconnect.sms.messages"), {{QStringLiteral("version"), 2}, {QStringLiteral("messages"), messages}}));
        } else if (type == QLatin1String("kdeconnect.sms.request_conversation")) {
            const double before = body.value(QStringLiteral("rangeStartTimestamp")).toDouble();
            const int most = body.value(QStringLiteral("numberToRequest")).toInt(50);
            bool end = true;
            for (const QJsonValue &c : conversations) {
                if (c.toObject().value(QStringLiteral("thread")) != body.value(QStringLiteral("threadID"))) {
                    continue;
                }
                const QJsonArray all = c.toObject().value(QStringLiteral("messages")).toArray();
                for (qsizetype i = all.size() - 1; i >= 0; --i) {
                    const QJsonObject message = textOf(c.toObject(), all.at(i).toObject());
                    if (before > 0 && message.value(QStringLiteral("date")).toDouble() >= before) {
                        continue;
                    }
                    if (messages.size() == most) {
                        end = false;
                        break;
                    }
                    messages.append(message);
                }
            }
            QJsonObject reply{{QStringLiteral("version"), 2}, {QStringLiteral("messages"), messages}};
            if (!m_oldTexts) {
                reply.insert(QStringLiteral("range"), QJsonObject{{QStringLiteral("threadID"), body.value(QStringLiteral("threadID"))}, {QStringLiteral("end"), end}});
            }
            m_service->sendPacket(id, Packet::make(QStringLiteral("kdeconnect.sms.messages"), reply));
        } else if (type == QLatin1String("wildos.sms.contacts.request") && !m_oldTexts) {
            m_service->sendPacket(id, Packet::make(QStringLiteral("wildos.sms.contacts"), {{QStringLiteral("contacts"), m_texts.value(QStringLiteral("contacts"))}}));
        } else if (type == QLatin1String("kdeconnect.sms.request_attachment")) {
            const QString name = body.value(QStringLiteral("unique_identifier")).toString();
            auto *file = new QFile(QFileInfo(m_texts.value(QStringLiteral("folder")).toString() + QLatin1Char('/') + name).filePath());
            if (!file->open(QIODevice::ReadOnly)) {
                delete file;
                return;
            }
            const qint64 size = file->size();
            m_service->sendWithPayload(id, Packet::make(QStringLiteral("kdeconnect.sms.attachment_file"), {{QStringLiteral("filename"), name}}), file, size);
        } else if (type == QLatin1String("kdeconnect.sms.request") && !m_oldTexts) {
            const QString to = body.value(QStringLiteral("addresses")).toArray().first().toObject().value(QStringLiteral("address")).toString();
            const bool fails = to.endsWith(QLatin1String("13"));
            const QString messageId = body.value(QStringLiteral("id")).toString();
            QTimer::singleShot(600, this, [this, id, fails, messageId] {
                QJsonObject result{{QStringLiteral("id"), messageId}, {QStringLiteral("state"), fails ? QStringLiteral("failed") : QStringLiteral("sent")}};
                if (fails) {
                    result.insert(QStringLiteral("reason"), QStringLiteral("no-signal"));
                }
                m_service->sendPacket(id, Packet::make(QStringLiteral("wildos.sms.result"), result));
            });
        }
    }

    void next()
    {
        while (!m_input->atEnd()) {
            const QString line = QString::fromUtf8(m_input->readLine()).trimmed();
            if (line.isEmpty() || line.startsWith(QLatin1Char('#'))) {
                continue;
            }
            const QString verb = line.section(QLatin1Char(' '), 0, 0);
            const QString rest = line.section(QLatin1Char(' '), 1);
            if (verb == QLatin1String("send")) {
                const QString type = rest.section(QLatin1Char(' '), 0, 0);
                const QString body = rest.section(QLatin1Char(' '), 1);
                // The daemon keeps Ganger's from programs that use Send.
                const bool ganger = type.startsWith(QLatin1String("wildos.ganger."));
                const qint64 id = ganger ? m_service->sendPacket(m_target, Packet::make(type, QJsonDocument::fromJson(body.toUtf8()).object()))
                                         : m_service->Send(m_target, type, body.isEmpty() ? QStringLiteral("{}") : body);
                say(id ? QStringLiteral("-> %1").arg(type) : QStringLiteral("!! %1 not sent (feature off or not reachable)").arg(type));
            } else if (verb == QLatin1String("sendfile")) {
                const QString type = rest.section(QLatin1Char(' '), 0, 0);
                const QString path = rest.section(QLatin1Char(' '), 1, 1);
                const QString body = rest.section(QLatin1Char(' '), 2);
                auto *file = new QFile(path);
                const qint64 size = file->size();
                file->open(QIODevice::ReadOnly);
                const qint64 id = m_service->sendWithPayload(m_target, Packet::make(type, QJsonDocument::fromJson(body.toUtf8()).object()), file, size);
                say(id ? QStringLiteral("-> %1 with %2 bytes").arg(type).arg(size) : QStringLiteral("!! %1 not sent").arg(type));
            } else if (verb == QLatin1String("wait")) {
                QTimer::singleShot(int(rest.toDouble() * 1000), this, [this] {
                    next();
                });
                return;
            } else if (verb == QLatin1String("approve")) {
                m_answer = rest == QLatin1String("yes") ? QStringLiteral("approve") : QStringLiteral("deny");
            } else if (verb == QLatin1String("feature")) {
                m_service->SetFeature(m_target, rest.section(QLatin1Char(' '), 0, 0), rest.endsWith(QLatin1String(" on")));
            } else if (verb == QLatin1String("open")) {
                openGanger(rest.toUtf8());
                return;
            } else if (verb == QLatin1String("say") && m_stream) {
                m_stream->write(rest.toUtf8() + '\n');
            } else if (verb == QLatin1String("shut") && m_stream) {
                m_stream->finishWriting();
            } else if (verb == QLatin1String("quit")) {
                QCoreApplication::exit(0);
                return;
            } else {
                say(QStringLiteral("!! unknown line: %1").arg(line));
            }
        }
    }

    Service *m_service;
    QIODevice *m_input;
    QString m_dir;
    QString m_files;
    QString m_screen;
    QString m_screenSize;
    QJsonObject m_texts;
    bool m_oldTexts = false;
    qint64 m_started = QDateTime::currentMSecsSinceEpoch();
    QString m_target;
    QString m_answer;
    QPointer<TlsSocket> m_stream;
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("A fake phone for testing the Wild OS phone link"));
    parser.addHelpOption();
    const QCommandLineOption dir(QStringLiteral("dir"), QStringLiteral("Where the fake device keeps its keys."), QStringLiteral("dir"),
                                 QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/wildos-link-peer"));
    const QCommandLineOption type(QStringLiteral("type"), QStringLiteral("phone (default) or desktop."), QStringLiteral("type"),
                                  QStringLiteral("phone"));
    const QCommandLineOption port(QStringLiteral("port"), QStringLiteral("Port to listen on (default 1726)."), QStringLiteral("port"),
                                  QStringLiteral("1726"));
    const QCommandLineOption peerPort(QStringLiteral("peer-port"), QStringLiteral("Port the other device listens on (default 1716)."),
                                      QStringLiteral("port"), QStringLiteral("1716"));
    const QCommandLineOption files(QStringLiteral("files"), QStringLiteral("A folder to share read-only, as the phone's files."),
                                   QStringLiteral("dir"));
    const QCommandLineOption screen(QStringLiteral("screen"), QStringLiteral("A JPEG to answer screen requests with, or unavailable."),
                                    QStringLiteral("file"));
    const QCommandLineOption screenSize(QStringLiteral("screen-size"), QStringLiteral("The screen picture's size (default 160x346)."),
                                        QStringLiteral("WxH"), QStringLiteral("160x346"));
    const QCommandLineOption discoveryPort(QStringLiteral("discovery-port"),
                                           QStringLiteral("UDP port to find and be found on (default 0, off; the daemon uses 1718)."),
                                           QStringLiteral("port"), QStringLiteral("0"));
    const QCommandLineOption texts(QStringLiteral("texts"), QStringLiteral("Conversations to have, as JSON."), QStringLiteral("file"));
    const QCommandLineOption oldTexts(QStringLiteral("old-texts"), QStringLiteral("Answer about texts as an older app does."));
    const QCommandLineOption ganger(QStringLiteral("ganger"), QStringLiteral("The folder of a Ganger to carry."), QStringLiteral("dir"));
    parser.addOptions({dir, type, port, peerPort, files, screen, screenSize, discoveryPort, texts, oldTexts, ganger});
    parser.addPositionalArgument(QStringLiteral("command"), QStringLiteral("pair <host>, link <other dir> or run [script]"));
    parser.process(app);
    const QStringList args = parser.positionalArguments();
    if (args.isEmpty()) {
        parser.showHelp(2);
    }

    Store store(parser.value(dir), false);
    store.setPhone(parser.value(type) == QLatin1String("phone"));
    if (!store.load()) {
        return 1;
    }
    Service service(&store, parser.value(type), quint16(parser.value(port).toUInt()));
    service.setPeerPort(quint16(parser.value(peerPort).toUInt()));
    service.setDiscoveryPort(quint16(parser.value(discoveryPort).toUInt()));

    if (args.first() == QLatin1String("pair") && args.size() == 2) {
        auto *socket = new QTcpSocket;
        auto *pairing = new Pairing(socket, true, store.identity(), service.deviceName(), service.deviceType(), &app);
        QObject::connect(pairing, &Pairing::codeReady, &app, [pairing](const QString &code, const QString &name, const QString &peerType) {
            say(QStringLiteral("code %1 with %2 (%3); accepting").arg(code, name, peerType));
            pairing->confirm(true);
        });
        QObject::connect(pairing, &Pairing::succeeded, &app, [&store](const PairedPeer &peer) {
            DeviceRecord record;
            record.id = peer.id;
            record.name = peer.name;
            record.type = peer.type;
            record.identityKey = peer.identityKey;
            record.pairSecret = peer.pairSecret;
            record.address = peer.address;
            store.add(record);
            say(QStringLiteral("paired with %1 (%2)").arg(peer.name, peer.id));
            QCoreApplication::exit(0);
        });
        QObject::connect(pairing, &Pairing::failed, &app, [](const QString &reason) {
            say(QStringLiteral("pairing failed: %1").arg(reason));
            QCoreApplication::exit(1);
        });
        QObject::connect(socket, &QTcpSocket::connected, pairing, &Pairing::start);
        // Only a failure to connect ends it here; once connected, the pairing
        // itself says how it ended (the other side closes when it is done).
        QObject::connect(socket, &QTcpSocket::errorOccurred, &app, [socket](QAbstractSocket::SocketError error) {
            if (error == QAbstractSocket::RemoteHostClosedError) {
                return;
            }
            say(QStringLiteral("could not connect: %1").arg(socket->errorString()));
            QCoreApplication::exit(1);
        });
        socket->connectToHost(args.at(1), 1717);
        return app.exec();
    }

    if (args.first() == QLatin1String("link") && args.size() == 2) {
        Store other(args.at(1), false);
        if (!other.load()) {
            return 1;
        }
        const QByteArray secret = Crypto::randomBytes(32);
        const auto record = [&secret](const Store &whose, const QString &itsType) {
            DeviceRecord out;
            out.id = whose.deviceId();
            out.name = out.id.left(6);
            out.type = itsType;
            out.identityKey = whose.identityPublic();
            out.pairSecret = secret;
            return out;
        };
        other.add(record(store, parser.value(type)));
        store.add(record(other, QStringLiteral("desktop")));
        say(QStringLiteral("linked %1 and %2").arg(store.deviceId(), other.deviceId()));
        return 0;
    }

    if (args.first() == QLatin1String("run")) {
        QFile input;
        if (args.size() > 1) {
            input.setFileName(args.at(1));
            if (!input.open(QIODevice::ReadOnly)) {
                say(QStringLiteral("cannot read %1").arg(args.at(1)));
                return 2;
            }
        } else {
            input.open(stdin, QIODevice::ReadOnly);
        }
        if (parser.isSet(texts)) {
            for (const DeviceRecord &record : store.devices()) {
                store.setEnabled(record.id, QStringLiteral("sms"), true);
            }
        }
        if (!service.start(false)) {
            return 1;
        }
        Runner runner(&service, &input, parser.value(dir), parser.value(files), parser.value(screen), parser.value(screenSize),
                      parser.value(texts), parser.isSet(oldTexts), parser.value(ganger));
        return app.exec();
    }
    parser.showHelp(2);
}
