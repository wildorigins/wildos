#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QVariantList>
#include <QVariantMap>
#include <QUrl>

class QDBusInterface;

// Settings > Phone: the paired phone, its switches and pairing, all through
// wildos-link's org.wildos.Link on the session bus. The service starts on
// the first call, so it runs only once someone opens this page or pairs.
class PhoneLink : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // wildos-link is on this PC. Without it the page does not exist.
    Q_PROPERTY(bool installed READ installed CONSTANT)
    Q_PROPERTY(bool loaded READ loaded NOTIFY changed)
    // Paired phones, as Devices() gives them, newest first.
    Q_PROPERTY(QVariantList phones READ phones NOTIFY changed)
    // The first of them, or empty.
    Q_PROPERTY(QVariantMap phone READ phone NOTIFY changed)
    // "" (not pairing), "waiting" (open, no phone yet), "code" (a code to
    // compare), "confirming" (accepted here, waiting on the phone), "done"
    // or "failed".
    Q_PROPERTY(QString pairingState READ pairingState NOTIFY pairingChanged)
    Q_PROPERTY(QString pairingCode READ pairingCode NOTIFY pairingChanged)
    Q_PROPERTY(QString pairingPeer READ pairingPeer NOTIFY pairingChanged)
    // Why the last pairing ended, in words, when it did not pair.
    Q_PROPERTY(QString pairingError READ pairingError NOTIFY pairingChanged)

public:
    explicit PhoneLink(QObject *parent = nullptr);

    bool installed() const { return m_installed; }
    bool loaded() const { return m_loaded; }
    QVariantList phones() const { return m_phones; }
    QVariantMap phone() const { return m_phones.isEmpty() ? QVariantMap() : m_phones.first().toMap(); }
    QString pairingState() const { return m_pairingState; }
    QString pairingCode() const { return m_pairingCode; }
    QString pairingPeer() const { return m_pairingPeer; }
    QString pairingError() const { return m_pairingError; }

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void startPairing();
    Q_INVOKABLE void confirmPairing(bool accept);
    Q_INVOKABLE void cancelPairing();
    Q_INVOKABLE void unpair(const QString &id);
    Q_INVOKABLE void setFeature(const QString &id, const QString &feature, bool on);
    Q_INVOKABLE void ring(const QString &id);
    // Sends each local file to the phone; failed() says if any did not go.
    Q_INVOKABLE void sendFiles(const QString &id, const QList<QUrl> &urls);
    // Whether a switch is on for that phone (it may still wait on the phone).
    Q_INVOKABLE bool enabled(const QString &id, const QString &feature) const;
    // The phone may approve admin prompts and sudo: its key is in the
    // system's approvers list (wildos-link-approve reads it).
    Q_INVOKABLE bool approver(const QString &id) const;
    // On asks for the admin password (pkexec); off never does.
    Q_INVOKABLE void setApprover(const QString &id, bool on);

Q_SIGNALS:
    void changed();
    void pairingChanged();
    // A call failed; the words say what to do.
    void failed(const QString &message);
    void approverChanged();

private Q_SLOTS:
    void onDeviceChanged(const QString &id, const QVariantMap &device);
    void onDeviceRemoved(const QString &id);
    void onPairingCode(const QString &pairingId, const QString &code, const QString &peerName, const QString &peerType);
    void onPairingFinished(const QString &pairingId, const QString &id, const QString &reason);
    void onPairingChanged(bool open);

private:
    QDBusInterface *link();
    void connectSignals();
    void setPairing(const QString &state);
    void call(const QString &method, const QVariantList &args, const QString &failure);

    bool m_installed = false;
    bool m_loaded = false;
    bool m_signalsConnected = false;
    QDBusInterface *m_link = nullptr;
    QVariantList m_phones;
    QString m_pairingId;
    QString m_pairingState;
    QString m_pairingCode;
    QString m_pairingPeer;
    QString m_pairingError;
};
