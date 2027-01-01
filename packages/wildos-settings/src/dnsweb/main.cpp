// wildos-dns: passes lookups from systemd-resolved on to a DNS provider over
// HTTPS (RFC 8484). It listens on this computer only, and wildos-network
// runs it only on a network that blocks encrypted DNS on its own port
// (networkd/dnsroad.h). It keeps and writes down nothing.

#include "netshared.h"

#include <QCoreApplication>
#include <QHash>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTcpServer>
#include <QTcpSocket>
#include <QUdpSocket>

#include <functional>

namespace
{
constexpr int smallestQuestion = 12;
constexpr int answerTimeout = 5000;
const QHostAddress here(QStringLiteral("127.0.0.55"));

// How big an answer the asker takes over UDP: the size in its EDNS record,
// which is the last thing in a question from systemd-resolved, or 512.
int room(const QByteArray &question)
{
    const auto byte = [&](qsizetype i) { return quint8(question.at(i)); };
    if (question.size() < smallestQuestion || (byte(10) == 0 && byte(11) == 0)) {
        return 512;
    }
    qsizetype i = smallestQuestion;
    while (i < question.size() && byte(i) != 0) {
        i += byte(i) + 1;
    }
    i += 5;
    if (i + 5 > question.size() || byte(i) != 0 || byte(i + 1) != 0 || byte(i + 2) != 41) {
        return 512;
    }
    return qMax(512, byte(i + 3) << 8 | byte(i + 4));
}

// Too big for UDP: only the question with "cut short" set, and the asker
// comes back over TCP.
QByteArray cutShort(const QByteArray &question)
{
    qsizetype end = smallestQuestion;
    while (end < question.size() && question.at(end) != 0) {
        end += quint8(question.at(end)) + 1;
    }
    QByteArray answer = question.left(qMin(end + 5, question.size()));
    answer[2] = char(quint8(answer.at(2)) | 0x82);
    answer[3] = char(0x80);
    for (int i = 6; i < smallestQuestion; ++i) {
        answer[i] = 0;
    }
    return answer;
}

class Web : public QObject
{
public:
    explicit Web(const QString &server)
        : m_url(QStringLiteral("https://%1/dns-query").arg(server))
    {
    }

    void ask(QObject *asker, QByteArray question, const std::function<void(const QByteArray &)> &answered)
    {
        const QByteArray id = question.left(2);
        // The same question gives the same request, whoever asks.
        question[0] = 0;
        question[1] = 0;
        QNetworkRequest request(m_url);
        request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/dns-message"));
        request.setRawHeader("Accept", "application/dns-message");
        request.setRawHeader("User-Agent", "");
        request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);
        request.setTransferTimeout(answerTimeout);
        QNetworkReply *reply = m_net.post(request, question);
        connect(reply, &QNetworkReply::finished, reply, &QObject::deleteLater);
        connect(reply, &QNetworkReply::finished, asker, [reply, id, answered] {
            QByteArray answer = reply->readAll();
            // No answer at all: systemd-resolved then asks again.
            if (reply->error() == QNetworkReply::NoError && answer.size() >= smallestQuestion) {
                answer.replace(0, 2, id);
                answered(answer);
            }
        });
    }

private:
    QNetworkAccessManager m_net;
    const QUrl m_url;
};
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    const NetShared::DnsProvider *provider = NetShared::provider(app.arguments().value(1));
    if (!provider) {
        qCritical("usage: wildos-dns quad9|cloudflare|adguard");
        return 2;
    }
    Web web(NetShared::serverAddress(QString::fromLatin1(provider->ipv4).section(QLatin1Char(','), 0, 0)));

    QUdpSocket udp;
    QTcpServer tcp;
    if (!udp.bind(here, 53) || !tcp.listen(here, 53)) {
        qCritical("Could not listen on %s", qPrintable(here.toString()));
        return 1;
    }
    QObject::connect(&udp, &QUdpSocket::readyRead, &udp, [&] {
        while (udp.hasPendingDatagrams()) {
            QByteArray question(udp.pendingDatagramSize(), Qt::Uninitialized);
            QHostAddress from;
            quint16 port = 0;
            udp.readDatagram(question.data(), question.size(), &from, &port);
            if (question.size() < smallestQuestion) {
                continue;
            }
            web.ask(&udp, question, [&udp, question, from, port](const QByteArray &answer) {
                udp.writeDatagram(answer.size() > room(question) ? cutShort(question) : answer, from, port);
            });
        }
    });
    QObject::connect(&tcp, &QTcpServer::newConnection, &tcp, [&] {
        while (QTcpSocket *socket = tcp.nextPendingConnection()) {
            QObject::connect(socket, &QTcpSocket::disconnected, socket, &QObject::deleteLater);
            QObject::connect(socket, &QTcpSocket::readyRead, socket, [&web, socket] {
                while (socket->bytesAvailable() >= 2) {
                    const QByteArray head = socket->peek(2);
                    const int size = quint8(head.at(0)) << 8 | quint8(head.at(1));
                    if (size < smallestQuestion) {
                        socket->abort();
                        return;
                    }
                    if (socket->bytesAvailable() < size + 2) {
                        return;
                    }
                    web.ask(socket, socket->read(size + 2).mid(2), [socket](const QByteArray &answer) {
                        const char length[2]{char(answer.size() >> 8), char(answer.size() & 0xff)};
                        socket->write(length, 2);
                        socket->write(answer);
                    });
                }
            });
        }
    });
    return app.exec();
}
