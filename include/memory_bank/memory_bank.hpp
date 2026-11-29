#pragma once

#ifndef MEMORY_BANK_HPP
#define MEMORY_BANK_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <expected>
#include <map>
#include <optional>

namespace memory_bank {

// ============================================================================
// AI Memory Bank — WP2
// SQLite persistence, libsodium encryption, integrity validation
// Trusted (operator-approved) vs Untrusted (AI-generated) separation
// ============================================================================

// -- Memory Entry Types --
enum class MemoryType : uint8_t {
    TRUSTED = 0,      // Operator-approved, verified content
    UNTRUSTED = 1,    // AI-generated, requires review
    SYSTEM = 2        // System metadata, not for AI consumption
};

// -- Memory Entry --
struct MemoryEntry {
    std::string id;                    // UUID
    std::string namespace_;            // Logical namespace (e.g., "project.alpha", "session.123")
    std::string key;                   // Key within namespace
    MemoryType type;                   // TRUSTED, UNTRUSTED, SYSTEM
    std::string content;               // Encrypted content (plaintext when decrypted)
    std::string content_hash;          // SHA-256 of plaintext for integrity
    std::chrono::system_clock::time_point created_at;
    std::chrono::system_clock::time_point updated_at;
    std::chrono::system_clock::time_point expires_at;  // Optional TTL
    std::string created_by;            // Operator ID or "AI:<desk_name>"
    std::string approved_by;           // Operator ID who approved (empty if untrusted)
    std::chrono::system_clock::time_point approved_at;
    uint64_t version = 1;              // Optimistic locking
    std::map<std::string, std::string> metadata;  // Additional tags
};

// -- Memory Query --
struct MemoryQuery {
    std::optional<std::string> namespace_;
    std::optional<std::string> key_pattern;  // Glob pattern
    std::optional<MemoryType> type;
    std::optional<std::string> created_by;
    std::optional<std::chrono::system_clock::time_point> after;
    std::optional<std::chrono::system_clock::time_point> before;
    size_t limit = 100;
    size_t offset = 0;
    bool include_content = true;
};

// -- Memory Statistics --
struct MemoryStats {
    uint64_t total_entries = 0;
    uint64_t trusted_entries = 0;
    uint64_t untrusted_entries = 0;
    uint64_t system_entries = 0;
    uint64_t expired_entries = 0;
    uint64_t total_content_bytes = 0;
    uint64_t namespaces = 0;
    std::chrono::system_clock::time_point oldest_entry;
    std::chrono::system_clock::time_point newest_entry;
};

// -- Integrity Check Result --
struct IntegrityResult {
    bool valid = true;
    uint64_t checked = 0;
    uint64_t corrupted = 0;
    std::vector<std::string> corrupted_ids;
};

// -- Memory Bank Interface --
class MemoryBank {
public:
    virtual ~MemoryBank() = default;

    // Initialize / Open database
    virtual std::expected<void, std::string> initialize(const std::string& db_path,
                                                         const std::string& encryption_key = "") = 0;

    // Check if initialized
    virtual bool is_initialized() const = 0;

    // Encryption key management (separate from PIN auth)
    virtual std::expected<void, std::string> set_encryption_key(const std::string& key) = 0;
    virtual std::expected<void, std::string> rotate_encryption_key(const std::string& new_key) = 0;
    virtual bool has_encryption_key() const = 0;

    // Memory CRUD
    virtual std::expected<std::string, std::string> store(const MemoryEntry& entry) = 0;
    virtual std::expected<MemoryEntry, std::string> retrieve(const std::string& id) = 0;
    virtual std::expected<void, std::string> update(const MemoryEntry& entry) = 0;
    virtual std::expected<void, std::string> remove(const std::string& id) = 0;
    virtual std::expected<void, std::string> remove_namespace(const std::string& namespace_) = 0;

    // Query
    virtual std::vector<MemoryEntry> query(const MemoryQuery& query) = 0;
    virtual std::vector<std::string> list_namespaces() = 0;
    virtual std::vector<std::string> list_keys(const std::string& namespace_) = 0;

    // Trust management
    virtual std::expected<void, std::string> approve_entry(const std::string& id, 
                                                            const std::string& operator_id) = 0;
    virtual std::expected<void, std::string> revoke_approval(const std::string& id) = 0;
    virtual std::expected<void, std::string> mark_trusted(const std::string& id,
                                                           const std::string& operator_id) = 0;
    virtual std::expected<void, std::string> mark_untrusted(const std::string& id) = 0;

    // Batch operations
    virtual std::expected<void, std::string> batch_store(const std::vector<MemoryEntry>& entries) = 0;
    virtual std::vector<MemoryEntry> batch_retrieve(const std::vector<std::string>& ids) = 0;

    // Integrity & Maintenance
    virtual IntegrityResult verify_integrity() = 0;
    virtual std::expected<void, std::string> vacuum() = 0;
    virtual std::expected<void, std::string> cleanup_expired() = 0;

    // Statistics & Monitoring
    virtual MemoryStats get_stats() = 0;

    // Backup / Export (encrypted)
    virtual std::expected<void, std::string> export_encrypted(const std::string& output_path) = 0;
    virtual std::expected<void, std::string> import_encrypted(const std::string& input_path) = 0;
};

// -- Factory --
std::unique_ptr<MemoryBank> create_memory_bank();

} // namespace memory_bank

#endif // MEMORY_BANK_HPP