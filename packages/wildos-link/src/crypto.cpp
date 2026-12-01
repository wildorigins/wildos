#include "crypto.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>

#include <openssl/bio.h>
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/kdf.h>
#include <openssl/pem.h>
#include <openssl/rand.h>
#include <openssl/x509.h>

namespace Crypto
{
void KeyDeleter::operator()(EVP_PKEY *key) const
{
    EVP_PKEY_free(key);
}

QByteArray sha256(const QByteArray &data)
{
    QByteArray out(32, '\0');
    unsigned int length = 0;
    EVP_Digest(data.constData(), data.size(), reinterpret_cast<unsigned char *>(out.data()), &length, EVP_sha256(), nullptr);
    return out;
}

QByteArray hmacSha256(const QByteArray &key, const QByteArray &data)
{
    QByteArray out(32, '\0');
    unsigned int length = 0;
    HMAC(EVP_sha256(), key.constData(), key.size(), reinterpret_cast<const unsigned char *>(data.constData()), data.size(),
         reinterpret_cast<unsigned char *>(out.data()), &length);
    return out;
}

QByteArray hkdfSha256(const QByteArray &ikm, const QByteArray &salt, const QByteArray &info, int length)
{
    QByteArray out(length, '\0');
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_HKDF, nullptr);
    size_t size = out.size();
    const bool ok = ctx && EVP_PKEY_derive_init(ctx) > 0 && EVP_PKEY_CTX_set_hkdf_md(ctx, EVP_sha256()) > 0
        && EVP_PKEY_CTX_set1_hkdf_salt(ctx, reinterpret_cast<const unsigned char *>(salt.constData()), salt.size()) > 0
        && EVP_PKEY_CTX_set1_hkdf_key(ctx, reinterpret_cast<const unsigned char *>(ikm.constData()), ikm.size()) > 0
        && EVP_PKEY_CTX_add1_hkdf_info(ctx, reinterpret_cast<const unsigned char *>(info.constData()), info.size()) > 0
        && EVP_PKEY_derive(ctx, reinterpret_cast<unsigned char *>(out.data()), &size) > 0;
    EVP_PKEY_CTX_free(ctx);
    return ok ? out : QByteArray();
}

QByteArray randomBytes(int length)
{
    QByteArray out(length, '\0');
    if (RAND_bytes(reinterpret_cast<unsigned char *>(out.data()), length) != 1) {
        return {};
    }
    return out;
}

static Key generate(int type)
{
    EVP_PKEY *key = nullptr;
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new_id(type, nullptr);
    if (ctx && EVP_PKEY_keygen_init(ctx) > 0) {
        EVP_PKEY_keygen(ctx, &key);
    }
    EVP_PKEY_CTX_free(ctx);
    return Key(key);
}

Key generateEd25519()
{
    return generate(EVP_PKEY_ED25519);
}

Key generateX25519()
{
    return generate(EVP_PKEY_X25519);
}

QByteArray publicRaw(EVP_PKEY *key)
{
    QByteArray out(32, '\0');
    size_t length = out.size();
    if (!key || EVP_PKEY_get_raw_public_key(key, reinterpret_cast<unsigned char *>(out.data()), &length) != 1 || length != 32) {
        return {};
    }
    return out;
}

QByteArray sign(EVP_PKEY *identity, const QByteArray &message)
{
    QByteArray signature(64, '\0');
    size_t length = signature.size();
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    const bool ok = ctx && EVP_DigestSignInit(ctx, nullptr, nullptr, nullptr, identity) == 1
        && EVP_DigestSign(ctx, reinterpret_cast<unsigned char *>(signature.data()), &length,
                          reinterpret_cast<const unsigned char *>(message.constData()), message.size())
            == 1;
    EVP_MD_CTX_free(ctx);
    return ok ? signature.left(length) : QByteArray();
}

bool verify(const QByteArray &identityPublic, const QByteArray &message, const QByteArray &signature)
{
    if (identityPublic.size() != 32 || signature.size() != 64) {
        return false;
    }
    Key key(EVP_PKEY_new_raw_public_key(EVP_PKEY_ED25519, nullptr,
                                        reinterpret_cast<const unsigned char *>(identityPublic.constData()), identityPublic.size()));
    if (!key) {
        return false;
    }
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    const bool ok = ctx && EVP_DigestVerifyInit(ctx, nullptr, nullptr, nullptr, key.get()) == 1
        && EVP_DigestVerify(ctx, reinterpret_cast<const unsigned char *>(signature.constData()), signature.size(),
                            reinterpret_cast<const unsigned char *>(message.constData()), message.size())
            == 1;
    EVP_MD_CTX_free(ctx);
    return ok;
}

QByteArray agree(EVP_PKEY *ephemeral, const QByteArray &peerPublic)
{
    if (peerPublic.size() != 32) {
        return {};
    }
    Key peer(EVP_PKEY_new_raw_public_key(EVP_PKEY_X25519, nullptr,
                                         reinterpret_cast<const unsigned char *>(peerPublic.constData()), peerPublic.size()));
    if (!peer) {
        return {};
    }
    QByteArray secret(32, '\0');
    size_t length = secret.size();
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new(ephemeral, nullptr);
    const bool ok = ctx && EVP_PKEY_derive_init(ctx) > 0 && EVP_PKEY_derive_set_peer(ctx, peer.get()) > 0
        && EVP_PKEY_derive(ctx, reinterpret_cast<unsigned char *>(secret.data()), &length) > 0;
    EVP_PKEY_CTX_free(ctx);
    // An all-zero result means the peer sent a low-order point.
    if (!ok || secret == QByteArray(32, '\0')) {
        return {};
    }
    return secret;
}

QByteArray privatePem(EVP_PKEY *key)
{
    BIO *bio = BIO_new(BIO_s_mem());
    QByteArray out;
    if (bio && PEM_write_bio_PrivateKey(bio, key, nullptr, nullptr, 0, nullptr, nullptr) == 1) {
        char *data = nullptr;
        const long length = BIO_get_mem_data(bio, &data);
        out = QByteArray(data, int(length));
    }
    BIO_free(bio);
    return out;
}

Key fromPrivatePem(const QByteArray &pem)
{
    BIO *bio = BIO_new_mem_buf(pem.constData(), pem.size());
    EVP_PKEY *key = bio ? PEM_read_bio_PrivateKey(bio, nullptr, nullptr, nullptr) : nullptr;
    BIO_free(bio);
    if (key && EVP_PKEY_get_id(key) != EVP_PKEY_ED25519) {
        EVP_PKEY_free(key);
        key = nullptr;
    }
    return Key(key);
}

QString deviceId(const QByteArray &identityPublic)
{
    return QString::fromLatin1(sha256(identityPublic).left(16).toHex());
}

QSslCertificate certificate(EVP_PKEY *identity, const QString &deviceName)
{
    X509 *cert = X509_new();
    QSslCertificate result;
    if (!cert) {
        return result;
    }
    X509_set_version(cert, 2);
    const QByteArray serial = randomBytes(8);
    ASN1_INTEGER *number = ASN1_INTEGER_new();
    BIGNUM *bn = BN_bin2bn(reinterpret_cast<const unsigned char *>(serial.constData()), serial.size(), nullptr);
    BN_to_ASN1_INTEGER(bn, number);
    X509_set_serialNumber(cert, number);
    ASN1_INTEGER_free(number);
    BN_free(bn);
    X509_gmtime_adj(X509_getm_notBefore(cert), -24 * 3600);
    X509_gmtime_adj(X509_getm_notAfter(cert), 10L * 365 * 24 * 3600);
    X509_set_pubkey(cert, identity);
    X509_NAME *name = X509_get_subject_name(cert);
    const QByteArray common = deviceId(publicRaw(identity)).toLatin1();
    X509_NAME_add_entry_by_txt(name, "CN", MBSTRING_ASC, reinterpret_cast<const unsigned char *>(common.constData()), -1, -1, 0);
    const QByteArray organisation = deviceName.left(60).toUtf8();
    X509_NAME_add_entry_by_txt(name, "O", MBSTRING_UTF8, reinterpret_cast<const unsigned char *>(organisation.constData()), -1, -1, 0);
    X509_set_issuer_name(cert, name);
    // Ed25519 signs without a separate digest.
    if (X509_sign(cert, identity, nullptr) > 0) {
        BIO *bio = BIO_new(BIO_s_mem());
        if (bio && PEM_write_bio_X509(bio, cert) == 1) {
            char *data = nullptr;
            const long length = BIO_get_mem_data(bio, &data);
            result = QSslCertificate(QByteArray(data, int(length)), QSsl::Pem);
        }
        BIO_free(bio);
    }
    X509_free(cert);
    return result;
}

QSslKey sslKey(EVP_PKEY *identity)
{
    // QSslKey takes ownership of the handle it is given, so it gets its own reference.
    EVP_PKEY_up_ref(identity);
    return QSslKey(reinterpret_cast<Qt::HANDLE>(identity), QSsl::PrivateKey);
}

QByteArray certificatePublicRaw(const QSslCertificate &certificate)
{
    const QByteArray der = certificate.toDer();
    const unsigned char *data = reinterpret_cast<const unsigned char *>(der.constData());
    X509 *cert = d2i_X509(nullptr, &data, der.size());
    if (!cert) {
        return {};
    }
    EVP_PKEY *key = X509_get0_pubkey(cert);
    QByteArray raw = key && EVP_PKEY_get_id(key) == EVP_PKEY_ED25519 ? publicRaw(key) : QByteArray();
    X509_free(cert);
    return raw;
}

static QJsonValue sorted(const QJsonValue &value)
{
    // QJsonObject keeps its keys sorted already; arrays keep their order.
    if (value.isArray()) {
        QJsonArray out;
        for (const QJsonValue &item : value.toArray()) {
            out.append(sorted(item));
        }
        return out;
    }
    if (value.isObject()) {
        QJsonObject out;
        const QJsonObject object = value.toObject();
        for (auto it = object.begin(); it != object.end(); ++it) {
            out.insert(it.key(), sorted(it.value()));
        }
        return out;
    }
    return value;
}

QByteArray canonicalJson(const QJsonValue &value)
{
    const QJsonValue tidy = sorted(value);
    if (tidy.isObject()) {
        return QJsonDocument(tidy.toObject()).toJson(QJsonDocument::Compact);
    }
    if (tidy.isArray()) {
        return QJsonDocument(tidy.toArray()).toJson(QJsonDocument::Compact);
    }
    return QJsonDocument(QJsonArray{tidy}).toJson(QJsonDocument::Compact).mid(1).chopped(1);
}
}
