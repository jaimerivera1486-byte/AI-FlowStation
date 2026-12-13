#pragma once
#include <cstring>
#include <arpa/inet.h>
#include <cstring>
#include <arpa/inet.h>
#include <cstring>
#include <arpa/inet.h>

#include <cstdint>
#include <string>
#include <vector>
#include <ctime>
#include <openssl/hmac.h>
#include "mesh_kek.hpp"

namespace mesh {

struct TransferToken {
    uint32_t from_room;
    uint32_t to_room;
    int64_t  amount_micro; // fixed-point micro-units
    uint64_t expiry_ts;    // epoch seconds
    uint64_t nonce;
};

// Serialize token fields into a binary vector (network byte order)
inline std::vector<uint8_t> serialize_token(const TransferToken& t) {
    std::vector<uint8_t> out;
    out.resize(4 + 4 + 8 + 8 + 8);
    uint32_t f = htonl(t.from_room);
    uint32_t to = htonl(t.to_room);
    uint64_t amt = htobe64(static_cast<uint64_t>(t.amount_micro));
    uint64_t exp = htobe64(t.expiry_ts);
    uint64_t nn  = htobe64(t.nonce);
    size_t off = 0;
    memcpy(out.data() + off, &f, 4); off += 4;
    memcpy(out.data() + off, &to, 4); off += 4;
    memcpy(out.data() + off, &amt, 8); off += 8;
    memcpy(out.data() + off, &exp, 8); off += 8;
    memcpy(out.data() + off, &nn, 8);
    return out;
}

inline bool sign_token_hex(const TransferToken& t, const uint8_t* kek, size_t kek_len, std::string& out_hex) {
    auto bin = serialize_token(t);
    unsigned int len = EVP_MAX_MD_SIZE;
    uint8_t mac[EVP_MAX_MD_SIZE];
    if (!HMAC(EVP_sha256(), kek, static_cast<int>(kek_len), bin.data(), bin.size(), mac, &len)) return false;
    // append mac to bin
    bin.insert(bin.end(), mac, mac + len);
    // hex encode
    static const char hex[] = "0123456789abcdef";
    out_hex.reserve(bin.size() * 2);
    for (uint8_t b : bin) { out_hex.push_back(hex[b >> 4]); out_hex.push_back(hex[b & 0xF]); }
    OPENSSL_cleanse(mac, sizeof(mac));
    return true;
}

inline bool verify_token_hex(const std::string& hex, const uint8_t* kek, size_t kek_len, TransferToken& out) {
    if (hex.size() < 2) return false;
    // decode hex
    if (hex.size() % 2 != 0) return false;
    std::vector<uint8_t> bin; bin.reserve(hex.size() / 2);
    for (size_t i = 0; i < hex.size(); i += 2) {
        auto hi = hex[i]; auto lo = hex[i+1];
        auto val = (uint8_t)((std::isdigit(hi) ? hi-'0' : hi-'a'+10) << 4) | (uint8_t)(std::isdigit(lo) ? lo-'0' : lo-'a'+10);
        bin.push_back(val);
    }
    if (bin.size() < 32) return false; // must include mac
    size_t mac_len = 32; // SHA256
    size_t payload_len = bin.size() - mac_len;
    // compute HMAC
    unsigned int out_len = EVP_MAX_MD_SIZE; uint8_t mac[EVP_MAX_MD_SIZE];
    if (!HMAC(EVP_sha256(), kek, static_cast<int>(kek_len), bin.data(), payload_len, mac, &out_len)) return false;
    // compare
    if (CRYPTO_memcmp(mac, bin.data() + payload_len, mac_len) != 0) return false;
    // parse fields
    if (payload_len != (4+4+8+8+8)) return false;
    size_t off = 0;
    uint32_t f; memcpy(&f, bin.data() + off, 4); off += 4; out.from_room = ntohl(f);
    uint32_t to; memcpy(&to, bin.data() + off, 4); off += 4; out.to_room = ntohl(to);
    uint64_t amt; memcpy(&amt, bin.data() + off, 8); off += 8; out.amount_micro = static_cast<int64_t>(be64toh(amt));
    uint64_t exp; memcpy(&exp, bin.data() + off, 8); off += 8; out.expiry_ts = be64toh(exp);
    uint64_t nn; memcpy(&nn, bin.data() + off, 8); out.nonce = be64toh(nn);
    OPENSSL_cleanse(mac, sizeof(mac));
    return true;
}

} // namespace mesh
