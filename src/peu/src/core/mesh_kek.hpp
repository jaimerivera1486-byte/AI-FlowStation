#pragma once
#include <cstring>

#include <vector>
#include <string>
#include <cstdint>
#include <openssl/hmac.h>

// Portable byte-swap (Termux/Android compatible)
#ifndef HTONLL_AVAILABLE
static inline uint64_t htobe64_portable(uint64_t host){
    return (((host & 0xFFULL) << 56) |
            ((host & 0xFF00ULL) << 40) |
            ((host & 0xFF0000ULL) << 24) |
            ((host & 0xFF000000ULL) << 8) |
            ((host & 0xFF00000000ULL) >> 8) |
            ((host & 0xFF0000000000ULL) >> 24) |
            ((host & 0xFF000000000000ULL) >> 40) |
            ((host & 0xFF00000000000000ULL) >> 56));
}
#endif

namespace mesh {

// Simple HKDF-SHA256 (Extract + Expand) implementation using OpenSSL HMAC
// derive_kek(master, master_len, info, info_len, out, out_len)
// out_len up to 32 bytes (SHA256)

inline bool hkdf_extract(const uint8_t* salt, size_t salt_len,
                         const uint8_t* ikm, size_t ikm_len,
                         uint8_t* prk, unsigned int& prk_len) {
    // PRK = HMAC-Hash(salt, IKM)
    // If salt is null, use zeros of HashLen
    const EVP_MD* md = EVP_sha256();
    uint8_t zero_salt[EVP_MAX_MD_SIZE] = {0};
    const uint8_t* s = salt ? salt : zero_salt;
    size_t s_len = salt ? salt_len : EVP_MD_size(md);
    unsigned int len = 0;
    unsigned char* res = HMAC(md, s, static_cast<int>(s_len), ikm, ikm_len, prk, &len);
    if (!res) return false;
    prk_len = len;
    return true;
}

inline bool hkdf_expand(const uint8_t* prk, unsigned int prk_len,
                        const uint8_t* info, size_t info_len,
                        uint8_t* okm, size_t okm_len) {
    // N = ceil(okm_len/HashLen)
    const EVP_MD* md = EVP_sha256();
    size_t hash_len = EVP_MD_size(md);
    if (okm_len > 255 * hash_len) return false;

    uint8_t t[EVP_MAX_MD_SIZE];
    size_t t_len = 0;
    unsigned int len = 0;
    size_t generated = 0;
    uint8_t counter = 1;

    while (generated < okm_len) {
        // data = T(prev) | info | counter
        // compute HMAC(prk, data)
        HMAC_CTX* ctx = HMAC_CTX_new();
        if (!ctx) return false;
        if (HMAC_Init_ex(ctx, prk, static_cast<int>(prk_len), md, nullptr) != 1) { HMAC_CTX_free(ctx); return false; }
        if (t_len > 0) { if (HMAC_Update(ctx, t, t_len) != 1) { HMAC_CTX_free(ctx); return false; } }
        if (info && info_len > 0) { if (HMAC_Update(ctx, info, info_len) != 1) { HMAC_CTX_free(ctx); return false; } }
        if (HMAC_Update(ctx, &counter, 1) != 1) { HMAC_CTX_free(ctx); return false; }
        if (HMAC_Final(ctx, t, &len) != 1) { HMAC_CTX_free(ctx); return false; }
        HMAC_CTX_free(ctx);

        size_t copy = std::min<size_t>(len, okm_len - generated);
        memcpy(okm + generated, t, copy);
        generated += copy;
        t_len = len;
        counter++;
    }
    // zero t
    OPENSSL_cleanse(t, sizeof(t));
    return true;
}

inline bool derive_kek(const uint8_t* master, size_t master_len,
                       const std::string& context, uint64_t epoch,
                       uint8_t* out, size_t out_len) {
    if (!master || master_len == 0 || !out || out_len == 0) return false;
    // info = context || '|' || epoch (big-endian)
    std::string info = context + "|";
    uint64_t be_epoch = htobe64_portable(epoch);
    info.append(reinterpret_cast<const char*>(&be_epoch), sizeof(be_epoch));

    uint8_t prk[EVP_MAX_MD_SIZE]; unsigned int prk_len = 0;
    if (!hkdf_extract(nullptr, 0, master, master_len, prk, prk_len)) return false;
    bool ok = hkdf_expand(prk, prk_len, reinterpret_cast<const uint8_t*>(info.data()), info.size(), out, out_len);
    OPENSSL_cleanse(prk, sizeof(prk));
    return ok;
}

inline void secure_zero(uint8_t* p, size_t n) {
    if (p && n) OPENSSL_cleanse(p, n);
}

} // namespace mesh
