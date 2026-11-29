// AI Memory Bank Implementation — WP2
// SQLite persistence, libsodium encryption, integrity validation
// Trusted (operator-approved) vs Untrusted (AI-generated) separation

#include "memory_bank/memory_bank.hpp"
#include <sqlite3.h>
#include <sodium.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <random>
#include <chrono>
#include <thread>
#include <mutex>
#include <map>
#include <vector>
#include <string>
#include <memory>
#include <optional>

namespace memory_bank {

// ════════════════════════════════════════════════════════════════════════════════════
// Constants & Crypto
// ════════════════════════════════════════════════════════════════════════════════════

static constexpr size_t KEY_SIZE = 32;        // XChaCha20-Poly1305 key
static constexpr size_t NONCE_SIZE = 24;      // XChaCha20-Poly1305 nonce
static constexpr size_t TAG_SIZE = 16;        // Poly1305 tag
static constexpr size_t SALT_SIZE = 32;       // Key derivation salt
static constexpr int KDF_OPS_LIMIT = 100000;  // Argon2id operations limit
static constexpr int KDF_MEM_LIMIT = 65536;   // Argon2id memory limit (KB)

static std::string generate_id() {
    std::vector<unsigned char> bytes(16);
    randombytes_buf(bytes.data(), bytes.size());
    
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (size_t i = 0; i < bytes.size(); ++i) {
        if (i == 4 || i == 6 || i == 8 || i == 10) ss << "-";
        ss << std::setw(2) << static_cast<int>(bytes[i]);
    }
    return ss.str();
}

static std::string hex_encode(const unsigned char* data, size_t len) {
    static const char* hex = "0123456789abcdef";
    std::string result;
    result.reserve(len * 2);
    for (size_t i = 0; i < len; ++i) {
        result.push_back(hex[data[i] >> 4]);
        result.push_back(hex[data[i] & 0x0F]);
    }
    return result;
}

static std::string hex_encode(const std::vector<unsigned char>& data) {
    return hex_encode(data.data(), data.size());
}

static std::vector<unsigned char> hex_decode(const std::string& hex) {
    std::vector<unsigned char> data;
    data.reserve(hex.length() / 2);
    for (size_t i = 0; i < hex.length(); i += 2) {
        std::string byte_str = hex.substr(i, 2);
        data.push_back(static_cast<unsigned char>(std::stoul(byte_str, nullptr, 16)));
    }
    return data;
}

static std::string sha256_hex(const std::string& data) {
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    unsigned char hash[32];
    unsigned int len = 0;
    
    EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr);
    EVP_DigestUpdate(ctx, data.data(), data.size());
    EVP_DigestFinal_ex(ctx, hash, &len);
    EVP_MD_CTX_free(ctx);
    
    return hex_encode(hash, len);
}

// XChaCha20-Poly1305 encryption
static std::expected<std::string, std::string> encrypt(const std::string& plaintext,
                                                        const std::vector<unsigned char>& key) {
    if (key.size() != KEY_SIZE) {
        return std::unexpected("Invalid key size");
    }
    
    std::vector<unsigned char> nonce(NONCE_SIZE);
    randombytes_buf(nonce.data(), nonce.size());
    
    std::vector<unsigned char> ciphertext(plaintext.size() + TAG_SIZE);
    unsigned long long ciphertext_len = 0;
    
    int ret = crypto_aead_xchacha20poly1305_ietf_encrypt(
        ciphertext.data(), &ciphertext_len,
        reinterpret_cast<const unsigned char*>(plaintext.data()), plaintext.size(),
        nullptr, 0,  // No additional data
        nullptr,     // No secret nonce
        nonce.data(),
        key.data()
    );
    
    if (ret != 0) {
        return std::unexpected("Encryption failed");
    }
    
    ciphertext.resize(ciphertext_len);
    
    // Format: nonce || ciphertext
    std::string result;
    result.reserve(NONCE_SIZE * 2 + ciphertext.size() * 2);
    result += hex_encode(nonce);
    result += hex_encode(ciphertext);
    
    return result;
}

static std::expected<std::string, std::string> decrypt(const std::string& encrypted,
                                                        const std::vector<unsigned char>& key) {
    if (key.size() != KEY_SIZE) {
        return std::unexpected("Invalid key size");
    }
    
    if (encrypted.size() < (NONCE_SIZE * 2 + TAG_SIZE * 2)) {
        return std::unexpected("Encrypted data too short");
    }
    
    auto nonce_hex = encrypted.substr(0, NONCE_SIZE * 2);
    auto ciphertext_hex = encrypted.substr(NONCE_SIZE * 2);
    
    auto nonce = hex_decode(nonce_hex);
    auto ciphertext = hex_decode(ciphertext_hex);
    
    if (ciphertext.size() < TAG_SIZE) {
        return std::unexpected("Ciphertext too short");
    }
    
    std::vector<unsigned char> plaintext(ciphertext.size() - TAG_SIZE);
    unsigned long long plaintext_len = 0;
    
    int ret = crypto_aead_xchacha20poly1305_ietf_decrypt(
        plaintext.data(), &plaintext_len,
        nullptr,  // No additional data
        ciphertext.data(), ciphertext.size(),
        nullptr, 0,  // No additional data
        nonce.data(),
        key.data()
    );
    
    if (ret != 0) {
        return std::unexpected("Decryption failed (authentication tag mismatch)");
    }
    
    plaintext.resize(plaintext_len);
    return std::string(reinterpret_cast<char*>(plaintext.data()), plaintext_len);
}

// Key derivation from passphrase using Argon2id
static std::expected<std::vector<unsigned char>, std::string> derive_key(const std::string& passphrase,
                                                                          const std::vector<unsigned char>& salt) {
    std::vector<unsigned char> key(KEY_SIZE);
    
    int ret = crypto_pwhash_argon2id(
        key.data(), key.size(),
        passphrase.c_str(), passphrase.size(),
        salt.data(),
        KDF_OPS_LIMIT, KDF_MEM_LIMIT,
        crypto_pwhash_argon2id_ALG_ARGON2ID13
    );
    
    if (ret != 0) {
        return std::unexpected("Key derivation failed");
    }
    
    return key;
}

// ════════════════════════════════════════════════════════════════════════════════════
// MemoryBank Implementation
// ════════════════════════════════════════════════════════════════════════════════════

class MemoryBankImpl : public MemoryBank {
public:
    MemoryBankImpl() : db_(nullptr), initialized_(false) {
        // Initialize libsodium
        if (sodium_init() < 0) {
            std::fprintf(stderr, "[MEMORY_BANK] Failed to initialize libsodium\n");
        }
    }

    ~MemoryBankImpl() override {
        if (db_) {
            sqlite3_close(db_);
            db_ = nullptr;
        }
    }

    std::expected<void, std::string> initialize(const std::string& db_path,
                                                 const std::string& encryption_key) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        if (initialized_) {
            return std::unexpected("Already initialized");
        }
        
        db_path_ = db_path;
        
        // Open database
        int rc = sqlite3_open_v2(db_path_.c_str(), &db_, 
                                  SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX,
                                  nullptr);
        if (rc != SQLITE_OK) {
            std::string err = sqlite3_errmsg(db_);
            if (db_) { sqlite3_close(db_); db_ = nullptr; }
            return std::unexpected("Failed to open database: " + err);
        }
        
        // Enable WAL mode for better concurrency
        execute_sql("PRAGMA journal_mode=WAL;");
        execute_sql("PRAGMA synchronous=NORMAL;");
        execute_sql("PRAGMA foreign_keys=ON;");
        execute_sql("PRAGMA busy_timeout=5000;");
        
        // Create schema
        if (!create_schema()) {
            return std::unexpected("Failed to create schema");
        }
        
        // Set encryption key if provided
        if (!encryption_key.empty()) {
            auto key_result = set_encryption_key_impl(encryption_key);
            if (!key_result) {
                return std::unexpected(key_result.error());
            }
        }
        
        initialized_ = true;
        return {};
    }

    bool is_initialized() const override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        return initialized_ && db_ != nullptr;
    }

    std::expected<void, std::string> set_encryption_key(const std::string& key) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        return set_encryption_key_impl(key);
    }

    std::expected<void, std::string> rotate_encryption_key(const std::string& new_key) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        if (!initialized_) {
            return std::unexpected("Not initialized");
        }
        if (!has_key_) {
            return std::unexpected("No current encryption key to rotate from");
        }
        
        // Derive new key
        auto new_key_bytes = derive_key(new_key, salt_);
        if (!new_key_bytes) {
            return std::unexpected(new_key_bytes.error());
        }
        
        // Re-encrypt all entries
        std::string sql = "SELECT id, content FROM memories;";
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return std::unexpected("Failed to prepare select: " + std::string(sqlite3_errmsg(db_)));
        }
        
        std::vector<std::pair<std::string, std::string>> entries;
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            std::string id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            std::string encrypted = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            entries.emplace_back(id, encrypted);
        }
        sqlite3_finalize(stmt);
        
        // Decrypt with old key, encrypt with new key
        for (const auto& [id, encrypted] : entries) {
            auto decrypted = decrypt(encrypted, current_key_);
            if (!decrypted) {
                std::fprintf(stderr, "[MEMORY_BANK] Failed to decrypt entry %s during rotation\n", id.c_str());
                continue;
            }
            
            auto re_encrypted = encrypt(*decrypted, *new_key_bytes);
            if (!re_encrypted) {
                std::fprintf(stderr, "[MEMORY_BANK] Failed to re-encrypt entry %s during rotation\n", id.c_str());
                continue;
            }
            
            // Update in database
            std::string update_sql = "UPDATE memories SET content = ?, updated_at = datetime('now') WHERE id = ?;";
            sqlite3_stmt* update_stmt;
            rc = sqlite3_prepare_v2(db_, update_sql.c_str(), -1, &update_stmt, nullptr);
            if (rc != SQLITE_OK) continue;
            
            sqlite3_bind_text(update_stmt, 1, re_encrypted->c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(update_stmt, 2, id.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_step(update_stmt);
            sqlite3_finalize(update_stmt);
        }
        
        current_key_ = *new_key_bytes;
        return {};
    }

    bool has_encryption_key() const override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        return has_key_;
    }

    std::expected<std::string, std::string> store(const MemoryEntry& entry) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        if (!initialized_) {
            return std::unexpected("Not initialized");
        }
        if (!has_key_) {
            return std::unexpected("Encryption key not set");
        }
        
        // Validate entry
        if (entry.namespace_.empty() || entry.key.empty()) {
            return std::unexpected("Namespace and key are required");
        }
        
        // Generate ID if not provided
        MemoryEntry new_entry = entry;
        if (new_entry.id.empty()) {
            new_entry.id = generate_id();
        }
        
        // Set timestamps
        auto now = std::chrono::system_clock::now();
        if (new_entry.created_at == std::chrono::system_clock::time_point{}) {
            new_entry.created_at = now;
        }
        new_entry.updated_at = now;
        new_entry.version = 1;
        
        // Compute content hash
        new_entry.content_hash = sha256_hex(new_entry.content);
        
        // Encrypt content
        auto encrypted = encrypt(new_entry.content, current_key_);
        if (!encrypted) {
            return std::unexpected("Failed to encrypt content: " + encrypted.error());
        }
        
        // Serialize metadata to JSON (simple format)
        std::string metadata_json = serialize_metadata(new_entry.metadata);
        
        // Insert into database
        const char* sql = R"(
            INSERT INTO memories (id, namespace, key, type, content, content_hash, 
                                  created_at, updated_at, expires_at, created_by, 
                                  approved_by, approved_at, version, metadata)
            VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);
        )";
        
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return std::unexpected("Failed to prepare insert: " + std::string(sqlite3_errmsg(db_)));
        }
        
        sqlite3_bind_text(stmt, 1, new_entry.id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, new_entry.namespace_.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, new_entry.key.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 4, static_cast<int>(new_entry.type));
        sqlite3_bind_text(stmt, 5, encrypted->c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 6, new_entry.content_hash.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 7, to_iso8601(new_entry.created_at).c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 8, to_iso8601(new_entry.updated_at).c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 9, new_entry.expires_at != std::chrono::system_clock::time_point{} 
                              ? to_iso8601(new_entry.expires_at).c_str() : nullptr, -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 10, new_entry.created_by.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 11, new_entry.approved_by.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 12, new_entry.approved_at != std::chrono::system_clock::time_point{}
                              ? to_iso8601(new_entry.approved_at).c_str() : nullptr, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int64(stmt, 13, new_entry.version);
        sqlite3_bind_text(stmt, 14, metadata_json.c_str(), -1, SQLITE_TRANSIENT);
        
        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        
        if (rc != SQLITE_DONE) {
            return std::unexpected("Failed to insert: " + std::string(sqlite3_errmsg(db_)));
        }
        
        return new_entry.id;
    }

    std::expected<MemoryEntry, std::string> retrieve(const std::string& id) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        if (!initialized_) {
            return std::unexpected("Not initialized");
        }
        if (!has_key_) {
            return std::unexpected("Encryption key not set");
        }
        
        const char* sql = R"(
            SELECT id, namespace, key, type, content, content_hash,
                   created_at, updated_at, expires_at, created_by,
                   approved_by, approved_at, version, metadata
            FROM memories WHERE id = ?;
        )";
        
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return std::unexpected("Failed to prepare select: " + std::string(sqlite3_errmsg(db_)));
        }
        
        sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
        
        if (sqlite3_step(stmt) != SQLITE_ROW) {
            sqlite3_finalize(stmt);
            return std::unexpected("Entry not found: " + id);
        }
        
        MemoryEntry entry = row_to_entry(stmt);
        sqlite3_finalize(stmt);
        
        // Decrypt content
        auto decrypted = decrypt(entry.content, current_key_);
        if (!decrypted) {
            return std::unexpected("Failed to decrypt content: " + decrypted.error());
        }
        
        // Verify integrity
        std::string computed_hash = sha256_hex(*decrypted);
        if (computed_hash != entry.content_hash) {
            return std::unexpected("Integrity check failed for entry: " + id);
        }
        
        entry.content = *decrypted;
        return entry;
    }

    std::expected<void, std::string> update(const MemoryEntry& entry) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        if (!initialized_) {
            return std::unexpected("Not initialized");
        }
        if (!has_key_) {
            return std::unexpected("Encryption key not set");
        }
        if (entry.id.empty()) {
            return std::unexpected("Entry ID required for update");
        }
        
        // Check current version for optimistic locking
        auto current = retrieve(entry.id);
        if (!current) {
            return std::unexpected(current.error());
        }
        
        if (current->version != entry.version) {
            return std::unexpected("Version conflict: entry was modified by another process");
        }
        
        MemoryEntry updated = entry;
        updated.version++;
        updated.updated_at = std::chrono::system_clock::now();
        updated.content_hash = sha256_hex(updated.content);
        
        auto encrypted = encrypt(updated.content, current_key_);
        if (!encrypted) {
            return std::unexpected("Failed to encrypt content: " + encrypted.error());
        }
        
        std::string metadata_json = serialize_metadata(updated.metadata);
        
        const char* sql = R"(
            UPDATE memories 
            SET namespace = ?, key = ?, type = ?, content = ?, content_hash = ?,
                updated_at = ?, expires_at = ?, created_by = ?, approved_by = ?,
                approved_at = ?, version = ?, metadata = ?
            WHERE id = ? AND version = ?;
        )";
        
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return std::unexpected("Failed to prepare update: " + std::string(sqlite3_errmsg(db_)));
        }
        
        sqlite3_bind_text(stmt, 1, updated.namespace_.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, updated.key.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 3, static_cast<int>(updated.type));
        sqlite3_bind_text(stmt, 4, encrypted->c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 5, updated.content_hash.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 6, to_iso8601(updated.updated_at).c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 7, updated.expires_at != std::chrono::system_clock::time_point{} 
                              ? to_iso8601(updated.expires_at).c_str() : nullptr, -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 8, updated.created_by.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 9, updated.approved_by.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 10, updated.approved_at != std::chrono::system_clock::time_point{}
                              ? to_iso8601(updated.approved_at).c_str() : nullptr, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int64(stmt, 11, updated.version);
        sqlite3_bind_text(stmt, 12, metadata_json.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 13, updated.id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int64(stmt, 14, entry.version);
        
        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        
        if (rc != SQLITE_DONE) {
            return std::unexpected("Failed to update: " + std::string(sqlite3_errmsg(db_)));
        }
        
        int changes = sqlite3_changes(db_);
        if (changes == 0) {
            return std::unexpected("Update failed: entry not found or version mismatch");
        }
        
        return {};
    }

    std::expected<void, std::string> remove(const std::string& id) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        if (!initialized_) {
            return std::unexpected("Not initialized");
        }
        
        const char* sql = "DELETE FROM memories WHERE id = ?;";
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return std::unexpected("Failed to prepare delete: " + std::string(sqlite3_errmsg(db_)));
        }
        
        sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        
        if (rc != SQLITE_DONE) {
            return std::unexpected("Failed to delete: " + std::string(sqlite3_errmsg(db_)));
        }
        
        return {};
    }

    std::expected<void, std::string> remove_namespace(const std::string& namespace_) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        if (!initialized_) {
            return std::unexpected("Not initialized");
        }
        
        const char* sql = "DELETE FROM memories WHERE namespace = ?;";
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return std::unexpected("Failed to prepare delete namespace: " + std::string(sqlite3_errmsg(db_)));
        }
        
        sqlite3_bind_text(stmt, 1, namespace_.c_str(), -1, SQLITE_TRANSIENT);
        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        
        if (rc != SQLITE_DONE) {
            return std::unexpected("Failed to delete namespace: " + std::string(sqlite3_errmsg(db_)));
        }
        
        return {};
    }

    std::vector<MemoryEntry> query(const MemoryQuery& query) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        std::vector<MemoryEntry> results;
        if (!initialized_ || !has_key_) {
            return results;
        }
        
        std::string sql = R"(
            SELECT id, namespace, key, type, content, content_hash,
                   created_at, updated_at, expires_at, created_by,
                   approved_by, approved_at, version, metadata
            FROM memories WHERE 1=1
        )";
        
        std::vector<std::string> bindings;
        
        if (query.namespace_) {
            sql += " AND namespace = ?";
            bindings.push_back(*query.namespace_);
        }
        if (query.key_pattern) {
            sql += " AND key GLOB ?";
            bindings.push_back(*query.key_pattern);
        }
        if (query.type) {
            sql += " AND type = ?";
            bindings.push_back(std::to_string(static_cast<int>(*query.type)));
        }
        if (query.created_by) {
            sql += " AND created_by = ?";
            bindings.push_back(*query.created_by);
        }
        if (query.after) {
            sql += " AND created_at > ?";
            bindings.push_back(to_iso8601(*query.after));
        }
        if (query.before) {
            sql += " AND created_at < ?";
            bindings.push_back(to_iso8601(*query.before));
        }
        
        sql += " ORDER BY created_at DESC LIMIT ? OFFSET ?";
        
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return results;
        }
        
        for (size_t i = 0; i < bindings.size(); ++i) {
            sqlite3_bind_text(stmt, static_cast<int>(i + 1), bindings[i].c_str(), -1, SQLITE_TRANSIENT);
        }
        sqlite3_bind_int64(stmt, static_cast<int>(bindings.size()) + 1, static_cast<int64_t>(query.limit));
        sqlite3_bind_int64(stmt, static_cast<int>(bindings.size()) + 2, static_cast<int64_t>(query.offset));
        
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            MemoryEntry entry = row_to_entry(stmt);
            
            // Decrypt content if requested
            if (query.include_content) {
                auto decrypted = decrypt(entry.content, current_key_);
                if (decrypted) {
                    // Verify integrity
                    std::string computed_hash = sha256_hex(*decrypted);
                    if (computed_hash == entry.content_hash) {
                        entry.content = *decrypted;
                    } else {
                        entry.content = "[CORRUPTED]";
                    }
                } else {
                    entry.content = "[DECRYPTION_FAILED]";
                }
            } else {
                entry.content = "[ENCRYPTED]";
            }
            
            results.push_back(std::move(entry));
        }
        
        sqlite3_finalize(stmt);
        return results;
    }

    std::vector<std::string> list_namespaces() override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        std::vector<std::string> namespaces;
        
        if (!initialized_) return namespaces;
        
        const char* sql = "SELECT DISTINCT namespace FROM memories ORDER BY namespace;";
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) return namespaces;
        
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            namespaces.push_back(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)));
        }
        sqlite3_finalize(stmt);
        return namespaces;
    }

    std::vector<std::string> list_keys(const std::string& namespace_) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        std::vector<std::string> keys;
        
        if (!initialized_) return keys;
        
        const char* sql = "SELECT key FROM memories WHERE namespace = ? ORDER BY key;";
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) return keys;
        
        sqlite3_bind_text(stmt, 1, namespace_.c_str(), -1, SQLITE_TRANSIENT);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            keys.push_back(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)));
        }
        sqlite3_finalize(stmt);
        return keys;
    }

    std::expected<void, std::string> approve_entry(const std::string& id,
                                                    const std::string& operator_id) override {
        auto entry_result = retrieve(id);
        if (!entry_result) {
            return std::unexpected(entry_result.error());
        }
        
        MemoryEntry entry = *entry_result;
        if (entry.type == MemoryType::TRUSTED) {
            return {}; // Already trusted
        }
        
        entry.type = MemoryType::TRUSTED;
        entry.approved_by = operator_id;
        entry.approved_at = std::chrono::system_clock::now();
        
        return update(entry);
    }

    std::expected<void, std::string> revoke_approval(const std::string& id) override {
        auto entry_result = retrieve(id);
        if (!entry_result) {
            return std::unexpected(entry_result.error());
        }
        
        MemoryEntry entry = *entry_result;
        entry.type = MemoryType::UNTRUSTED;
        entry.approved_by.clear();
        entry.approved_at = std::chrono::system_clock::time_point{};
        
        return update(entry);
    }

    std::expected<void, std::string> mark_trusted(const std::string& id,
                                                   const std::string& operator_id) override {
        return approve_entry(id, operator_id);
    }

    std::expected<void, std::string> mark_untrusted(const std::string& id) override {
        auto entry_result = retrieve(id);
        if (!entry_result) {
            return std::unexpected(entry_result.error());
        }
        
        MemoryEntry entry = *entry_result;
        entry.type = MemoryType::UNTRUSTED;
        entry.approved_by.clear();
        entry.approved_at = std::chrono::system_clock::time_point{};
        
        return update(entry);
    }

    std::expected<void, std::string> batch_store(const std::vector<MemoryEntry>& entries) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        if (!initialized_) {
            return std::unexpected("Not initialized");
        }
        if (!has_key_) {
            return std::unexpected("Encryption key not set");
        }
        
        // Begin transaction
        execute_sql("BEGIN TRANSACTION;");
        
        try {
            for (const auto& entry : entries) {
                auto result = store(entry);
                if (!result) {
                    execute_sql("ROLLBACK;");
                    return std::unexpected("Batch store failed: " + result.error());
                }
            }
            execute_sql("COMMIT;");
            return {};
        } catch (...) {
            execute_sql("ROLLBACK;");
            return std::unexpected("Batch store failed with exception");
        }
    }

    std::vector<MemoryEntry> batch_retrieve(const std::vector<std::string>& ids) override {
        std::vector<MemoryEntry> results;
        results.reserve(ids.size());
        
        for (const auto& id : ids) {
            auto result = retrieve(id);
            if (result) {
                results.push_back(*result);
            }
        }
        return results;
    }

    IntegrityResult verify_integrity() override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        IntegrityResult result;
        
        if (!initialized_ || !has_key_) {
            result.valid = false;
            return result;
        }
        
        const char* sql = "SELECT id, content, content_hash FROM memories;";
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            result.valid = false;
            return result;
        }
        
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            result.checked++;
            std::string id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            std::string encrypted = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            std::string expected_hash = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            
            auto decrypted = decrypt(encrypted, current_key_);
            if (!decrypted) {
                result.corrupted++;
                result.corrupted_ids.push_back(id);
                result.valid = false;
                continue;
            }
            
            std::string computed_hash = sha256_hex(*decrypted);
            if (computed_hash != expected_hash) {
                result.corrupted++;
                result.corrupted_ids.push_back(id);
                result.valid = false;
            }
        }
        
        sqlite3_finalize(stmt);
        return result;
    }

    std::expected<void, std::string> vacuum() override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        if (!initialized_) {
            return std::unexpected("Not initialized");
        }
        
        execute_sql("VACUUM;");
        return {};
    }

    std::expected<void, std::string> cleanup_expired() override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        if (!initialized_) {
            return std::unexpected("Not initialized");
        }
        
        std::string sql = "DELETE FROM memories WHERE expires_at IS NOT NULL AND expires_at < datetime('now');";
        execute_sql(sql);
        return {};
    }

    MemoryStats get_stats() override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        MemoryStats stats;
        
        if (!initialized_) return stats;
        
        // Total entries
        stats.total_entries = query_scalar<uint64_t>("SELECT COUNT(*) FROM memories;");
        
        // By type
        stats.trusted_entries = query_scalar<uint64_t>("SELECT COUNT(*) FROM memories WHERE type = 0;");
        stats.untrusted_entries = query_scalar<uint64_t>("SELECT COUNT(*) FROM memories WHERE type = 1;");
        stats.system_entries = query_scalar<uint64_t>("SELECT COUNT(*) FROM memories WHERE type = 2;");
        
        // Expired
        stats.expired_entries = query_scalar<uint64_t>(
            "SELECT COUNT(*) FROM memories WHERE expires_at IS NOT NULL AND expires_at < datetime('now');");
        
        // Content bytes (approximate from encrypted size)
        stats.total_content_bytes = query_scalar<uint64_t>(
            "SELECT COALESCE(SUM(LENGTH(content)), 0) FROM memories;");
        
        // Namespaces
        stats.namespaces = query_scalar<uint64_t>("SELECT COUNT(DISTINCT namespace) FROM memories;");
        
        // Oldest/newest
        std::string oldest = query_scalar_str("SELECT MIN(created_at) FROM memories;");
        std::string newest = query_scalar_str("SELECT MAX(created_at) FROM memories;");
        
        if (!oldest.empty()) {
            stats.oldest_entry = from_iso8601(oldest);
        }
        if (!newest.empty()) {
            stats.newest_entry = from_iso8601(newest);
        }
        
        return stats;
    }

    std::expected<void, std::string> export_encrypted(const std::string& output_path) override {
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        
        if (!initialized_ || !has_key_) {
            return std::unexpected("Not initialized or no encryption key");
        }
        
        // For now, just copy the database file (it's already encrypted at field level)
        // In production, you might want to encrypt the entire file
        std::string sql = "SELECT sql FROM sqlite_master WHERE type='table';";
        // This is a placeholder - full implementation would export all data
        return std::unexpected("Export not fully implemented");
    }

    std::expected<void, std::string> import_encrypted(const std::string& input_path) override {
        return std::unexpected("Import not fully implemented");
    }

private:
    // SQLite helpers
    bool execute_sql(const std::string& sql) {
        char* errmsg = nullptr;
        int rc = sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errmsg);
        if (rc != SQLITE_OK) {
            std::string err = errmsg ? errmsg : "Unknown error";
            sqlite3_free(errmsg);
            std::fprintf(stderr, "[MEMORY_BANK] SQL error: %s\n", err.c_str());
            return false;
        }
        return true;
    }

    template<typename T>
    T query_scalar(const std::string& sql, T default_value = T{}) {
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr);
        if (rc != SQLITE_OK) return default_value;
        
        T result = default_value;
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            if constexpr (std::is_same_v<T, uint64_t>) {
                result = static_cast<uint64_t>(sqlite3_column_int64(stmt, 0));
            } else if constexpr (std::is_same_v<T, int>) {
                result = sqlite3_column_int(stmt, 0);
            }
        }
        sqlite3_finalize(stmt);
        return result;
    }

    std::string query_scalar_str(const std::string& sql) {
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr);
        if (rc != SQLITE_OK) return "";
        
        std::string result;
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* text = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            if (text) result = text;
        }
        sqlite3_finalize(stmt);
        return result;
    }

    bool create_schema() {
        const char* schema = R"(
            CREATE TABLE IF NOT EXISTS memories (
                id TEXT PRIMARY KEY,
                namespace TEXT NOT NULL,
                key TEXT NOT NULL,
                type INTEGER NOT NULL DEFAULT 1,  -- 0=TRUSTED, 1=UNTRUSTED, 2=SYSTEM
                content TEXT NOT NULL,             -- Encrypted content
                content_hash TEXT NOT NULL,        -- SHA-256 of plaintext
                created_at TEXT NOT NULL,          -- ISO8601
                updated_at TEXT NOT NULL,          -- ISO8601
                expires_at TEXT,                   -- ISO8601, optional TTL
                created_by TEXT NOT NULL,          -- Operator ID or AI desk
                approved_by TEXT,                  -- Operator ID who approved
                approved_at TEXT,                  -- ISO8601
                version INTEGER NOT NULL DEFAULT 1,
                metadata TEXT                      -- JSON metadata
            );
            
            CREATE INDEX IF NOT EXISTS idx_memories_namespace ON memories(namespace);
            CREATE INDEX IF NOT EXISTS idx_memories_key ON memories(key);
            CREATE INDEX IF NOT EXISTS idx_memories_type ON memories(type);
            CREATE INDEX IF NOT EXISTS idx_memories_created_by ON memories(created_by);
            CREATE INDEX IF NOT EXISTS idx_memories_created_at ON memories(created_at);
            CREATE INDEX IF NOT EXISTS idx_memories_expires_at ON memories(expires_at);
            
            CREATE TABLE IF NOT EXISTS memory_bank_meta (
                key TEXT PRIMARY KEY,
                value TEXT NOT NULL
            );
        )";
        
        return execute_sql(schema);
    }

    std::expected<void, std::string> set_encryption_key_impl(const std::string& passphrase) {
        // Generate or retrieve salt
        std::string salt_hex = query_scalar_str("SELECT value FROM memory_bank_meta WHERE key = 'salt';");
        
        if (salt_hex.empty()) {
            // Generate new salt
            std::vector<unsigned char> salt(SALT_SIZE);
            randombytes_buf(salt.data(), salt.size());
            salt_hex = hex_encode(salt);
            
            execute_sql("INSERT INTO memory_bank_meta (key, value) VALUES ('salt', '" + salt_hex + "');");
        }
        
        salt_ = hex_decode(salt_hex);
        
        // Derive key
        auto key_result = derive_key(passphrase, salt_);
        if (!key_result) {
            return std::unexpected(key_result.error());
        }
        
        current_key_ = *key_result;
        has_key_ = true;
        return {};
    }

    MemoryEntry row_to_entry(sqlite3_stmt* stmt) {
        MemoryEntry entry;
        entry.id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        entry.namespace_ = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        entry.key = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        entry.type = static_cast<MemoryType>(sqlite3_column_int(stmt, 3));
        entry.content = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        entry.content_hash = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
        entry.created_at = from_iso8601(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6)));
        entry.updated_at = from_iso8601(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7)));
        
        const char* expires = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 8));
        if (expires) entry.expires_at = from_iso8601(expires);
        
        entry.created_by = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 9));
        
        const char* approved_by = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 10));
        if (approved_by) entry.approved_by = approved_by;
        
        const char* approved_at = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 11));
        if (approved_at) entry.approved_at = from_iso8601(approved_at);
        
        entry.version = sqlite3_column_int64(stmt, 12);
        
        const char* metadata = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 13));
        if (metadata) {
            entry.metadata = deserialize_metadata(metadata);
        }
        
        return entry;
    }

    std::string to_iso8601(std::chrono::system_clock::time_point tp) {
        if (tp == std::chrono::system_clock::time_point{}) return "";
        auto time_t = std::chrono::system_clock::to_time_t(tp);
        std::stringstream ss;
        ss << std::put_time(std::gmtime(&time_t), "%Y-%m-%dT%H:%M:%SZ");
        return ss.str();
    }

    std::chrono::system_clock::time_point from_iso8601(const std::string& str) {
        std::tm tm = {};
        std::stringstream ss(str);
        ss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
        if (ss.fail()) return std::chrono::system_clock::time_point{};
        return std::chrono::system_clock::from_time_t(std::mktime(&tm));
    }

    std::string serialize_metadata(const std::map<std::string, std::string>& metadata) {
        if (metadata.empty()) return "{}";
        
        std::string json = "{";
        bool first = true;
        for (const auto& [k, v] : metadata) {
            if (!first) json += ",";
            json += "\"" + k + "\":\"" + v + "\"";
            first = false;
        }
        json += "}";
        return json;
    }

    std::map<std::string, std::string> deserialize_metadata(const std::string& json) {
        std::map<std::string, std::string> metadata;
        // Simple JSON parser for flat key-value objects
        // This is a minimal implementation - use a proper JSON library in production
        size_t pos = 1; // Skip {
        while (pos < json.size() && json[pos] != '}') {
            // Find key
            while (pos < json.size() && json[pos] != '"') pos++;
            if (pos >= json.size()) break;
            pos++; // Skip "
            size_t key_start = pos;
            while (pos < json.size() && json[pos] != '"') pos++;
            std::string key = json.substr(key_start, pos - key_start);
            pos++; // Skip "
            
            // Skip :
            while (pos < json.size() && json[pos] != '"') pos++;
            if (pos >= json.size()) break;
            pos++; // Skip "
            size_t val_start = pos;
            while (pos < json.size() && json[pos] != '"') pos++;
            std::string value = json.substr(val_start, pos - val_start);
            
            metadata[key] = value;
            
            // Skip comma
            while (pos < json.size() && json[pos] != ',' && json[pos] != '}') pos++;
            if (pos < json.size() && json[pos] == ',') pos++;
        }
        return metadata;
    }

    sqlite3* db_;
    std::string db_path_;
    std::vector<unsigned char> salt_;
    std::vector<unsigned char> current_key_;
    bool has_key_ = false;
    bool initialized_;
    mutable std::recursive_mutex mutex_;
};

// ════════════════════════════════════════════════════════════════════════════════════
// Factory
// ════════════════════════════════════════════════════════════════════════════════════

std::unique_ptr<MemoryBank> create_memory_bank() {
    return std::make_unique<MemoryBankImpl>();
}

} // namespace memory_bank