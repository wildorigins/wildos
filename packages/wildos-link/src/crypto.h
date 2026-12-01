#pragma once

#include <QByteArray>
#include <QSslCertificate>
#include <QSslKey>
#include <QString>

#include <memory>

typedef struct evp_pkey_st EVP_PKEY;

// The cryptography Protocol v1 uses, on OpenSSL 3: Ed25519 identity keys,
// X25519 for pairing, HKDF-SHA256 for the pair secret, and a self-signed
// certificate per identity key for the TLS 1.3 sessions.
namespace Crypto
{
struct KeyDeleter {
    void operator()(EVP_PKEY *key) const;
};
using Key = std::unique_ptr<EVP_PKEY, KeyDeleter>;

QByteArray sha256(const QByteArray &data);
QByteArray hmacSha256(const QByteArray &key, const QByteArray &data);
QByteArray hkdfSha256(const QByteArray &ikm, const QByteArray &salt, const QByteArray &info, int length);
QByteArray randomBytes(int length);

Key generateEd25519();
Key generateX25519();
// The raw 32-byte public key of an Ed25519 or X25519 key.
QByteArray publicRaw(EVP_PKEY *key);
QByteArray sign(EVP_PKEY *identity, const QByteArray &message);
bool verify(const QByteArray &identityPublic, const QByteArray &message, const QByteArray &signature);
// The X25519 shared secret with a peer's raw public key, empty on failure.
QByteArray agree(EVP_PKEY *ephemeral, const QByteArray &peerPublic);

QByteArray privatePem(EVP_PKEY *key);
Key fromPrivatePem(const QByteArray &pem);

// A device id: the first 16 bytes of SHA-256 over the Ed25519 public key,
// as 32 lowercase hex characters.
QString deviceId(const QByteArray &identityPublic);

// A self-signed certificate for the identity key, valid for ten years, for
// the TLS session; the peer pins the key inside, not the certificate.
QSslCertificate certificate(EVP_PKEY *identity, const QString &deviceName);
// The identity key as Qt's TLS layer takes it (shares the EVP_PKEY).
QSslKey sslKey(EVP_PKEY *identity);
// The raw Ed25519 public key inside a peer's certificate, empty if it is
// not an Ed25519 key.
QByteArray certificatePublicRaw(const QSslCertificate &certificate);

// JSON with sorted keys and no spaces, as the approve signature covers.
QByteArray canonicalJson(const class QJsonValue &value);
}
