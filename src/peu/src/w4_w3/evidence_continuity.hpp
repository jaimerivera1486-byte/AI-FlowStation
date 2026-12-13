#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <deque>
#include <mutex>
#include <atomic>
#include <chrono>
#include <functional>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <openssl/hmac.h>
#include <openssl/sha.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <memory>
#include <thread>
#include <condition_variable>
#include <queue>
#include <unordered_set>

#include "../core/mesh_types.h"
#include "../core/mesh_constants.h"
#include "../burners/token.hpp"
#include "../burners/ram_wiper.hpp"

namespace mesh {

// ═════════════════════════════════════════════════════════════
// EVIDENCE CONTINUITY ENGINE
// Records and retrieves the history of important ecosystem events
// Independent of operational state of the component that generated it
// ═════════════════════════════════════════════════════════════

// Event classification
enum class EventClass : uint8_t {
    SYSTEM_BOOT       = 1,
    ROOM_IGNITION     = 2,
    ROOM_FALL         = 3,
    ROOM_RESTORED     = 4,
    INCIDENT_DETECTED = 5,
    WARRANT_ISSUED    = 6,
    GREEN_LIGHT       = 7,
    ENFORCEMENT       = 8,
    RECOVERY_REQUEST  = 9,
    RECOVERY_AUTH     = 10,
    RECOVERY_COMPLETE = 11,
    RECOVERY_FAILED   = 12,
    ENFORCEMENT_EXEC  = 13,
    OVERRIDE          = 14,
    STATE_CHANGE      = 15,
    HEARTBEAT         = 16,
    KEY_ROTATION      = 17,
    AUDIT_EVENT       = 18
};

struct EvidenceEvent {
    // Unique identifiers
    std::string event_id;           // UUID v4
    std::string correlation_id;     // Groups related events
    std::string causation_id;       // Parent event ID

    // Event metadata
    EventClass event_class;
    std::string event_type;         // Specific type within class
    uint8_t source_component;       // Source room/component ID
    uint8_t target_component;       // Target room/component ID (if applicable)

    // Timing
    int64_t timestamp_ms;           // Unix ms since epoch
    int64_t sequence_num;           // Monotonic sequence number

    // Payload
    std::string payload;            // JSON or structured data
    std::string event_hash;         // SHA256 of payload for integrity

    // Integrity
    std::string hmac_sig;           // HMAC-SHA256 of canonical event
    std::string prev_event_hash;    // Chain to previous event (hash chain)

    // Provenance
    std::string source_identity;    // Component identity string
    std::string provenance_info;    // Additional context

    // Flags
    bool is_synthetic;              // True if synthetic/test event
    bool integrity_verified;        // Set after verification
};

class EvidenceContinuityEngine {
public:
    struct Config {
        std::string storage_path;
        size_t max_events_in_memory;
        size_t max_events_per_file;
        std::chrono::milliseconds flush_interval;
        bool enable_hmac;
        bool enable_hash_chain;
        bool sync_on_write;

        Config()
            : storage_path("/var/lib/sovereign/evidence"),
              max_events_in_memory(100000),
              max_events_per_file(10000),
              flush_interval(std::chrono::milliseconds(1000)),
              enable_hmac(true),
              enable_hash_chain(true),
              sync_on_write(true) {}
    };

    struct Stats {
        uint64_t events_recorded;
        uint64_t events_verified;
        uint64_t integrity_failures;
        uint64_t missing_records;
        uint64_t duplicate_ids;

        Stats()
            : events_recorded(0), events_verified(0), integrity_failures(0),
              missing_records(0), duplicate_ids(0) {}
    };

    explicit EvidenceContinuityEngine(const Config& config = Config());
    ~EvidenceContinuityEngine();

    // Initialize the engine
    bool initialize();

    // Record a new event
    bool record_event(const EvidenceEvent& event);

    // Record event with automatic ID generation
    bool record_event(EventClass event_class,
                      const std::string& event_type,
                      uint8_t source_component,
                      uint8_t target_component,
                      const std::string& payload,
                      const std::string& correlation_id = "",
                      const std::string& causation_id = "");

    // Query events
    std::vector<EvidenceEvent> query_by_component(uint8_t component_id, size_t limit = 100) const;
    std::vector<EvidenceEvent> query_by_incident(const std::string& correlation_id) const;
    std::vector<EvidenceEvent> query_by_type(EventClass event_class, size_t limit = 100) const;
    std::vector<EvidenceEvent> query_by_time_range(int64_t start_ms, int64_t end_ms, size_t limit = 1000) const;
    std::vector<EvidenceEvent> query_recovery_attempts(const std::string& target_id) const;
    std::vector<EvidenceEvent> query_failed_operations() const;
    std::vector<EvidenceEvent> query_post_recovery_validation() const;

    // Evidence integrity
    bool verify_integrity();
    bool verify_event_chain(const std::string& event_id);
    std::vector<std::string> detect_missing_records();
    std::vector<std::string> detect_duplicate_ids();

    // Recovery
    bool recover_from_crash();
    bool verify_persistence();

    // Export/import for backup
    bool export_evidence(const std::string& filepath) const;
    bool import_evidence(const std::string& filepath);

    // Statistics
    Stats get_stats() const;

    // Shutdown
    void shutdown();

private:
    Config config_;
    std::atomic<bool> running_{false};
    std::atomic<uint64_t> sequence_counter_{0};

    // In-memory event store (recent events)
    std::deque<EvidenceEvent> recent_events_;
    mutable std::mutex events_mutex_;

    // Persistent storage
    std::ofstream evidence_file_;
    std::string current_file_path_;
    size_t events_in_current_file_{0};
    std::string last_event_hash_;  // For hash chain
    std::mutex file_mutex_;

    // Background writer thread
    std::thread writer_thread_;
    std::atomic<bool> writer_running_{false};
    std::queue<EvidenceEvent> write_queue_;
    std::mutex queue_mutex_;
    std::condition_variable queue_cv_;

    // Statistics
    mutable std::mutex stats_mutex_;
    struct StatsInternal {
        uint64_t events_recorded = 0;
        uint64_t events_verified = 0;
        uint64_t integrity_failures = 0;
        uint64_t missing_records = 0;
        uint64_t duplicate_ids = 0;
    } stats_;

    // HMAC key
    std::array<uint8_t, 32> hmac_key_;

    // Internal methods
    std::string generate_event_id();
    std::string generate_correlation_id();
    std::string compute_event_hash(const EvidenceEvent& event) const;
    std::string compute_hmac(const std::string& data) const;
    bool verify_hmac(const std::string& data, const std::string& hmac_sig) const;
    std::string canonicalize_event(const EvidenceEvent& event) const;

    void writer_thread_main();
    bool write_event_to_file(const EvidenceEvent& event);
    bool rotate_file_if_needed();
    bool load_existing_evidence();
    bool verify_hmac_chain();
    bool verify_hash_chain();

    // HMAC operations
    bool hmac_sha256(const uint8_t* key, size_t key_len,
                     const uint8_t* data, size_t data_len,
                     uint8_t* out) const;

    bool derive_hmac_key(const std::string& master_secret);
};

// Recovery event types
enum class RecoveryEventType : uint8_t {
    RECOVERY_REQUESTED    = 1,
    AUTHORIZATION_PENDING = 2,
    RECOVERY_AUTHORIZED   = 3,
    RECOVERY_IN_PROGRESS  = 4,
    POST_RECOVERY_VALIDATION = 5,
    RECOVERED             = 6,
    RECOVERY_FAILED       = 7,
    QUARANTINED           = 8
};

struct RecoveryEvent {
    std::string recovery_id;
    std::string target_id;
    RecoveryEventType event_type;
    int64_t timestamp_ms;
    std::string details;
    std::string authorization_evidence;
    std::string recovery_outcome;
    std::string verification_result;
    std::string correlation_id;
};

} // namespace mesh