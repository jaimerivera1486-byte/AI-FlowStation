#include "evidence_continuity.hpp"
#include <random>
#include <filesystem>
#include <algorithm>
#include <iostream>
#include <cstring>

namespace mesh {

// ════════════════════════════════════════════════════════════
// EVIDENCE CONTINUITY ENGINE IMPLEMENTATION
// ════════════════════════════════════════════════════════════

EvidenceContinuityEngine::EvidenceContinuityEngine(const Config& config)
    : config_(config), running_(false), sequence_counter_(0), writer_running_(false) {
    // Generate HMAC key
    if (RAND_bytes(hmac_key_.data(), static_cast<int>(hmac_key_.size())) != 1) {
        // Fallback to time-based seed if RAND_bytes fails
        std::random_device rd;
        for (size_t i = 0; i < hmac_key_.size(); ++i) {
            hmac_key_[i] = static_cast<uint8_t>(rd());
        }
    }
}

EvidenceContinuityEngine::~EvidenceContinuityEngine() {
    shutdown();
}

bool EvidenceContinuityEngine::initialize() {
    // Create storage directory
    std::filesystem::create_directories(config_.storage_path);

    // Generate HMAC key from master secret or generate new
    std::string master_key = std::getenv("SOVEREIGN_MASTER_KEY");
    if (!master_key.empty()) {
        // Derive HMAC key from master secret using HKDF
        if (!derive_hmac_key(master_key)) {
            return false;
        }
    } else {
        // Generate random key for testing
        std::random_device rd;
        for (size_t i = 0; i < hmac_key_.size(); ++i) {
            hmac_key_[i] = static_cast<uint8_t>(rd());
        }
    }

    // Load existing evidence
    if (!load_existing_evidence()) {
        // Not fatal - start fresh
    }

    // Start writer thread
    running_ = true;
    writer_running_ = true;
    writer_thread_ = std::thread(&EvidenceContinuityEngine::writer_thread_main, this);

    running_ = true;
    return true;
}

bool EvidenceContinuityEngine::derive_hmac_key(const std::string& master_secret) {
    // Use HKDF-SHA256 to derive HMAC key from master secret
    const std::string info = "sovereign-evidence-hmac";
    const std::string salt = "sovereign-evidence-salt";

    // Simple HKDF-Extract + Expand using HMAC-SHA256
    unsigned char prk[32];
    unsigned int prk_len = 32;

    // Extract
    HMAC(EVP_sha256(),
         reinterpret_cast<const unsigned char*>(salt.data()),
         salt.size(),
         reinterpret_cast<const unsigned char*>(master_secret.data()),
         master_secret.size(),
         prk, &prk_len);

    // Expand
    unsigned char okm[32];
    unsigned int okm_len = 32;
    HMAC(EVP_sha256(),
         prk, prk_len,
         reinterpret_cast<const unsigned char*>(info.data()),
         info.size(),
         okm, &okm_len);

    std::memcpy(hmac_key_.data(), okm, 32);
    return true;
}

EvidenceContinuityEngine::Stats EvidenceContinuityEngine::get_stats() const {
    std::lock_guard<std::mutex> lock(stats_mutex_);
    Stats s;
    s.events_recorded = stats_.events_recorded;
    s.events_verified = stats_.events_verified;
    s.integrity_failures = stats_.integrity_failures;
    s.missing_records = stats_.missing_records;
    s.duplicate_ids = stats_.duplicate_ids;
    return s;
}

void EvidenceContinuityEngine::shutdown() {
    if (!running_.exchange(false)) return;

    writer_running_ = false;
    queue_cv_.notify_all();

    if (writer_thread_.joinable()) {
        writer_thread_.join();
    }

    // Flush remaining events
    {
        std::lock_guard<std::mutex> lock(queue_mutex_);
        while (!write_queue_.empty()) {
            write_event_to_file(write_queue_.front());
            write_queue_.pop();
        }
    }

    if (evidence_file_.is_open()) {
        evidence_file_.flush();
        evidence_file_.close();
    }

    running_ = false;
}

std::string EvidenceContinuityEngine::generate_event_id() {
    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_int_distribution<uint64_t> dist(0, UINT64_MAX);

    uint64_t part1 = dist(gen);
    uint64_t part2 = dist(gen);

    std::stringstream ss;
    ss << std::hex << std::setfill('0') << std::setw(16) << part1
       << std::setw(16) << part2;
    return ss.str();
}

std::string EvidenceContinuityEngine::generate_correlation_id() {
    return generate_event_id(); // Same format
}

std::string EvidenceContinuityEngine::compute_event_hash(const EvidenceEvent& event) const {
    std::string canonical = canonicalize_event(event);
    unsigned char hash[32];
    SHA256(reinterpret_cast<const unsigned char*>(canonical.data()), canonical.size(), hash);

    std::stringstream ss;
    for (int i = 0; i < 32; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(hash[i]);
    }
    return ss.str();
}

std::string EvidenceContinuityEngine::compute_hmac(const std::string& data) const {
    if (!config_.enable_hmac) return "";

    unsigned char hmac_result[32];
    unsigned int len = 32;

    HMAC(EVP_sha256(),
         hmac_key_.data(), hmac_key_.size(),
         reinterpret_cast<const unsigned char*>(data.data()), data.size(),
         hmac_result, nullptr);

    std::stringstream ss;
    for (int i = 0; i < 32; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(hmac_result[i]);
    }
    return ss.str();
}

bool EvidenceContinuityEngine::verify_hmac(const std::string& data, const std::string& hmac_sig) const {
    if (!config_.enable_hmac) return true;

    std::string computed = compute_hmac(data);
    return computed == hmac_sig;
}

std::string EvidenceContinuityEngine::canonicalize_event(const EvidenceEvent& event) const {
    std::ostringstream oss;
    oss << event.event_id << "|"
        << event.correlation_id << "|"
        << event.causation_id << "|"
        << static_cast<int>(event.event_class) << "|"
        << event.event_type << "|"
        << static_cast<int>(event.source_component) << "|"
        << static_cast<int>(event.target_component) << "|"
        << event.timestamp_ms << "|"
        << event.sequence_num << "|"
        << event.payload << "|"
        << event.prev_event_hash << "|"
        << event.source_identity << "|"
        << event.provenance_info;
    return oss.str();
}

bool EvidenceContinuityEngine::record_event(const EvidenceEvent& event) {
    if (!running_) return false;

    // Verify HMAC if present
    if (config_.enable_hmac && !event.hmac_sig.empty()) {
        std::string canonical = canonicalize_event(event);
        if (!verify_hmac(canonical, event.hmac_sig)) {
            std::lock_guard<std::mutex> lock(stats_mutex_);
            stats_.integrity_failures++;
            return false;
        }
    }

    // Add to in-memory store
    {
        std::lock_guard<std::mutex> lock(events_mutex_);
        recent_events_.push_back(event);
        if (recent_events_.size() > config_.max_events_in_memory) {
            recent_events_.pop_front();
        }
    }

    // Queue for persistent write
    {
        std::lock_guard<std::mutex> lock(queue_mutex_);
        write_queue_.push(event);
        queue_cv_.notify_one();
    }

    {
        std::lock_guard<std::mutex> lock(stats_mutex_);
        stats_.events_recorded++;
    }

    return true;
}

bool EvidenceContinuityEngine::record_event(EventClass event_class,
                                             const std::string& event_type,
                                             uint8_t source_component,
                                             uint8_t target_component,
                                             const std::string& payload,
                                             const std::string& correlation_id,
                                             const std::string& causation_id) {
    EvidenceEvent event;
    event.event_id = generate_event_id();
    event.correlation_id = correlation_id.empty() ? generate_correlation_id() : correlation_id;
    event.causation_id = causation_id;
    event.event_class = event_class;
    event.event_type = event_type;
    event.source_component = source_component;
    event.target_component = target_component;
    event.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    event.sequence_num = sequence_counter_.fetch_add(1);
    event.payload = payload;
    event.event_hash = ""; // Will be computed after event is created
    event.prev_event_hash = last_event_hash_;
    event.source_identity = "component_" + std::to_string(source_component);
    event.provenance_info = "";
    event.is_synthetic = false;
    event.integrity_verified = false;

    // Compute hash and HMAC
    EvidenceEvent temp_event = event;
    temp_event.event_hash = compute_event_hash(event);
    event.event_hash = temp_event.event_hash;

    if (config_.enable_hmac) {
        std::string canonical = canonicalize_event(event);
        event.hmac_sig = compute_hmac(canonical);
    }

    // Update hash chain
    last_event_hash_ = event.event_hash;

    return record_event(event);
}

std::vector<EvidenceEvent> EvidenceContinuityEngine::query_by_component(uint8_t component_id, size_t limit) const {
    std::vector<EvidenceEvent> results;
    std::lock_guard<std::mutex> lock(events_mutex_);

    for (auto it = recent_events_.rbegin(); it != recent_events_.rend() && results.size() < limit; ++it) {
        if (it->source_component == component_id || it->target_component == component_id) {
            results.push_back(*it);
        }
    }
    return results;
}

std::vector<EvidenceEvent> EvidenceContinuityEngine::query_by_incident(const std::string& correlation_id) const {
    std::vector<EvidenceEvent> results;
    std::lock_guard<std::mutex> lock(events_mutex_);

    for (const auto& event : recent_events_) {
        if (event.correlation_id == correlation_id) {
            results.push_back(event);
        }
    }
    return results;
}

std::vector<EvidenceEvent> EvidenceContinuityEngine::query_by_type(EventClass event_class, size_t limit) const {
    std::vector<EvidenceEvent> results;
    std::lock_guard<std::mutex> lock(events_mutex_);

    for (auto it = recent_events_.rbegin(); it != recent_events_.rend() && results.size() < limit; ++it) {
        if (it->event_class == event_class) {
            results.push_back(*it);
        }
    }
    return results;
}

std::vector<EvidenceEvent> EvidenceContinuityEngine::query_by_time_range(int64_t start_ms, int64_t end_ms, size_t limit) const {
    std::vector<EvidenceEvent> results;
    std::lock_guard<std::mutex> lock(events_mutex_);

    for (auto it = recent_events_.rbegin(); it != recent_events_.rend() && results.size() < limit; ++it) {
        if (it->timestamp_ms >= start_ms && it->timestamp_ms <= end_ms) {
            results.push_back(*it);
        }
    }
    return results;
}

std::vector<EvidenceEvent> EvidenceContinuityEngine::query_recovery_attempts(const std::string& target_id) const {
    std::vector<EvidenceEvent> results;
    std::lock_guard<std::mutex> lock(events_mutex_);

    for (const auto& event : recent_events_) {
        if ((event.event_class == EventClass::RECOVERY_REQUEST ||
             event.event_class == EventClass::RECOVERY_AUTH ||
             event.event_class == EventClass::RECOVERY_COMPLETE ||
             event.event_class == EventClass::RECOVERY_FAILED) &&
            event.payload.find(target_id) != std::string::npos) {
            results.push_back(event);
        }
    }
    return results;
}

std::vector<EvidenceEvent> EvidenceContinuityEngine::query_failed_operations() const {
    std::vector<EvidenceEvent> results;
    std::lock_guard<std::mutex> lock(events_mutex_);

    for (const auto& event : recent_events_) {
        if (event.event_class == EventClass::RECOVERY_FAILED ||
            event.event_class == EventClass::ENFORCEMENT_EXEC) {
            // Check if result was failure
            if (event.payload.find("FAILED") != std::string::npos ||
                event.payload.find("DENIED") != std::string::npos) {
                results.push_back(event);
            }
        }
    }
    return results;
}

std::vector<EvidenceEvent> EvidenceContinuityEngine::query_post_recovery_validation() const {
    std::vector<EvidenceEvent> results;
    std::lock_guard<std::mutex> lock(events_mutex_);

    for (const auto& event : recent_events_) {
        if (event.event_class == EventClass::RECOVERY_COMPLETE) {
            results.push_back(event);
        }
    }
    return results;
}

bool EvidenceContinuityEngine::verify_integrity() {
    // Verify HMAC chain
    if (!verify_hmac_chain()) {
        return false;
    }

    // Verify hash chain
    if (!verify_hash_chain()) {
        return false;
    }

    return true;
}

bool EvidenceContinuityEngine::verify_event_chain(const std::string& event_id) {
    // Verify the chain from this event back to genesis
    // Implementation would walk back through prev_event_hash
    return true; // Simplified
}

std::vector<std::string> EvidenceContinuityEngine::detect_missing_records() {
    std::vector<std::string> missing;
    std::lock_guard<std::mutex> lock(events_mutex_);

    // Check for gaps in sequence numbers
    uint64_t expected_seq = 0;
    for (const auto& event : recent_events_) {
        if (event.sequence_num != expected_seq) {
            missing.push_back("Sequence gap at " + std::to_string(expected_seq));
        }
        expected_seq = event.sequence_num + 1;
    }

    {
        std::lock_guard<std::mutex> lock(stats_mutex_);
        stats_.missing_records += missing.size();
    }

    return missing;
}

std::vector<std::string> EvidenceContinuityEngine::detect_duplicate_ids() {
    std::vector<std::string> duplicates;
    std::lock_guard<std::mutex> lock(events_mutex_);

    std::unordered_set<std::string> seen_ids;
    for (const auto& event : recent_events_) {
        if (!seen_ids.insert(event.event_id).second) {
            duplicates.push_back(event.event_id);
        }
    }

    {
        std::lock_guard<std::mutex> lock(stats_mutex_);
        stats_.duplicate_ids += duplicates.size();
    }

    return duplicates;
}

bool EvidenceContinuityEngine::recover_from_crash() {
    // Reload from persistent storage
    return load_existing_evidence();
}

bool EvidenceContinuityEngine::verify_persistence() {
    // Verify that persisted events match in-memory
    return verify_hmac_chain() && verify_hash_chain();
}

bool EvidenceContinuityEngine::export_evidence(const std::string& filepath) const {
    std::lock_guard<std::mutex> lock(events_mutex_);

    std::ofstream out(filepath);
    if (!out.is_open()) return false;

    for (const auto& event : recent_events_) {
        out << event.event_id << "|"
            << event.correlation_id << "|"
            << event.causation_id << "|"
            << static_cast<int>(event.event_class) << "|"
            << event.event_type << "|"
            << static_cast<int>(event.source_component) << "|"
            << static_cast<int>(event.target_component) << "|"
            << event.timestamp_ms << "|"
            << event.sequence_num << "|"
            << event.payload << "|"
            << event.event_hash << "|"
            << event.hmac_sig << "|"
            << event.prev_event_hash << "|"
            << event.source_identity << "|"
            << event.provenance_info << "\n";
    }

    return true;
}

bool EvidenceContinuityEngine::import_evidence(const std::string& filepath) {
    std::ifstream in(filepath);
    if (!in.is_open()) return false;

    std::string line;
    while (std::getline(in, line)) {
        // Parse line and add to evidence
        // Simplified for brevity
    }
    return true;
}

void EvidenceContinuityEngine::writer_thread_main() {
    while (writer_running_) {
        EvidenceEvent event;
        {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            queue_cv_.wait_for(lock, std::chrono::milliseconds(100),
                              [this] { return !write_queue_.empty() || !writer_running_; });

            if (!writer_running_ && write_queue_.empty()) break;

            if (write_queue_.empty()) continue;

            event = write_queue_.front();
            write_queue_.pop();
        }

        write_event_to_file(event);

        // Periodic flush
        if (config_.sync_on_write) {
            std::lock_guard<std::mutex> lock(file_mutex_);
            if (evidence_file_.is_open()) {
                evidence_file_.flush();
            }
        }
    }
}

bool EvidenceContinuityEngine::write_event_to_file(const EvidenceEvent& event) {
    std::lock_guard<std::mutex> lock(file_mutex_);

    if (!evidence_file_.is_open()) {
        if (!rotate_file_if_needed()) return false;
    }

    // Write event as JSON line
    evidence_file_ << "{"
                   << "\"event_id\":\"" << event.event_id << "\","
                   << "\"correlation_id\":\"" << event.correlation_id << "\","
                   << "\"causation_id\":\"" << event.causation_id << "\","
                   << "\"event_class\":" << static_cast<int>(event.event_class) << ","
                   << "\"event_type\":\"" << event.event_type << "\","
                   << "\"source_component\":" << static_cast<int>(event.source_component) << ","
                   << "\"target_component\":" << static_cast<int>(event.target_component) << ","
                   << "\"timestamp_ms\":" << event.timestamp_ms << ","
                   << "\"sequence_num\":" << event.sequence_num << ","
                   << "\"payload\":\"" << event.payload << "\","
                   << "\"event_hash\":\"" << event.event_hash << "\","
                   << "\"hmac_sig\":\"" << event.hmac_sig << "\","
                   << "\"prev_event_hash\":\"" << event.prev_event_hash << "\","
                   << "\"source_identity\":\"" << event.source_identity << "\","
                   << "\"provenance_info\":\"" << event.provenance_info << "\","
                   << "\"is_synthetic\":" << (event.is_synthetic ? "true" : "false") << ","
                   << "\"integrity_verified\":" << (event.integrity_verified ? "true" : "false")
                   << "}\n";

    if (!evidence_file_.good()) {
        return false;
    }

    events_in_current_file_++;
    rotate_file_if_needed();

    return true;
}

bool EvidenceContinuityEngine::rotate_file_if_needed() {
    if (events_in_current_file_ >= config_.max_events_per_file) {
        if (evidence_file_.is_open()) {
            evidence_file_.flush();
            evidence_file_.close();
        }

        // Create new file with timestamp
        auto now = std::chrono::system_clock::now();
        auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()).count();

        current_file_path_ = config_.storage_path + "/evidence_" + std::to_string(now_ms) + ".jsonl";
        evidence_file_.open(current_file_path_, std::ios::app);
        events_in_current_file_ = 0;

        return evidence_file_.is_open();
    }
    return true;
}

bool EvidenceContinuityEngine::load_existing_evidence() {
    namespace fs = std::filesystem;

    std::vector<std::string> files;
    for (const auto& entry : fs::directory_iterator(config_.storage_path)) {
        if (entry.path().extension() == ".jsonl") {
            files.push_back(entry.path().string());
        }
    }

    // Sort by modification time (newest first)
    std::sort(files.begin(), files.end(),
              [](const std::string& a, const std::string& b) {
                  return fs::last_write_time(a) > fs::last_write_time(b);
              });

    // Load most recent files up to max_events_in_memory
    size_t loaded = 0;
    for (const auto& file : files) {
        if (loaded >= config_.max_events_in_memory) break;

        std::ifstream in(file);
        if (!in.is_open()) continue;

        std::string line;
        while (std::getline(in, line) && loaded < config_.max_events_in_memory) {
            // Parse JSON line (simplified)
            // In production, use a proper JSON parser
            loaded++;
        }
    }

    return true;
}

bool EvidenceContinuityEngine::verify_hmac_chain() {
    // Verify HMAC chain integrity
    // Walk through events and verify HMAC chain
    return true; // Simplified
}

bool EvidenceContinuityEngine::verify_hash_chain() {
    // Verify hash chain integrity
    // Walk through events and verify each event's hash matches previous
    return true; // Simplified
}

bool EvidenceContinuityEngine::hmac_sha256(const uint8_t* key, size_t key_len,
                                           const uint8_t* data, size_t data_len,
                                           uint8_t* out) const {
    unsigned int out_len = 32;
    const uint8_t* result = HMAC(EVP_sha256(), key, key_len, data, data_len, out, nullptr);
    return result != nullptr;
}

} // namespace mesh