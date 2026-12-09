#include "undisputed_coin.hpp"
#include <cstring>
#include <sys/resource.h>
#include <chrono>
#include <openssl/sha.h>
#include <openssl/hmac.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

// ═══════════════════════════════════════════════════════
// UNDISPUTED COIN — FULL IMPLEMENTATION
//
// FC_FLOW — Fuel Command Flow Line
// Own-Stack Withholding
// Where others stay blind
//
// The decoy flies visible on the wire
// Undisputed flies hidden inside the mesh
// Predator doesn't wait — it already moved
// AiZQuaD — the new Mesh Sheriff
// Undisputed_True 2026
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── CONSTRUCTOR ──────────────────────────────────────
UndisputedCoin::UndisputedCoin(
    const uint8_t* master_secret,
    size_t         master_len,
    const uint8_t* termux_dna,
    size_t         termux_len,
    const uint8_t* sovereign_orcid,
    size_t         orcid_len
)
    : master_len_(master_len)
    , termux_len_(termux_len)
    , orcid_len_(orcid_len)
    , sit_ops_active_(false)
{
    // Clamp to buffer sizes
    if (master_len_ > 64) master_len_ = 64;
    if (termux_len_ > 64) termux_len_ = 64;
    if (orcid_len_  > 64) orcid_len_  = 64;
    
    // Copy secrets into locked SecureBuffers
    std::memcpy(master_secret_.data(), master_secret, master_len_);
    std::memcpy(termux_dna_.data(), termux_dna, termux_len_);
    std::memcpy(sovereign_orcid_.data(), sovereign_orcid, orcid_len_);
    
    // Mint first decoy on construction
    current_decoy_ = mint_decoy();
    
    printf("[UNDISPUTED] INITIALIZED — 2026 Edition\n");
    printf("[UNDISPUTED] DECOY LIVE — bait deployed\n");
    printf("[UNDISPUTED] HIDDEN CORE — mesh only\n");
}

// ── DESTRUCTOR ───────────────────────────────────────
UndisputedCoin::~UndisputedCoin() {
    // SecureBuffers auto-wipe on destroy
    printf("[UNDISPUTED] SHUTDOWN — all secrets wiped\n");
}

// ── DECOY LAYER ──────────────────────────────────────

DecoyMasterKey UndisputedCoin::mint_decoy() {
    std::lock_guard<std::mutex> lock(lock_);
    
    auto now = std::chrono::system_clock::now();
    int64_t ts = std::chrono::duration_cast<std::chrono::seconds>(
        now.time_since_epoch()
    ).count();
    
    DecoyMasterKey decoy;
    decoy.issued_at  = ts;
    decoy.expires_at = ts + COIN_ROTATION_SECONDS; // 3 hours
    
    // Build convincing decoy hash
    // Looks exactly like a real key
    // It IS a real key — just not THE key
    decoy.key_hash = build_decoy_hash(ts);
    
    // Sovereign tag — first 16 bytes of ORCID
    char tag[64];
    snprintf(tag, sizeof(tag), "SOVEREIGN:");
    size_t tag_len = strlen(tag);
    
    // Append first 16 bytes of ORCID (hex encoded)
    for (size_t i = 0; i < 8 && i < orcid_len_; i++) {
        snprintf(tag + tag_len + (i * 2), 3, "%02X",
                 sovereign_orcid_.data()[i]);
    }
    decoy.sovereign_tag = tag;
    
    printf("[UNDISPUTED] DECOY MINTED — expires in 3hrs\n");
    printf("[UNDISPUTED] TAG: %s\n", decoy.sovereign_tag.c_str());
    
    return decoy;
}

std::array<uint8_t, 32> UndisputedCoin::build_decoy_hash(int64_t timestamp) {
    // Decoy looks real — SHA256 of visible components
    // Master secret is in here — that's the bait
    // They grab this and think they have everything
    // They don't have the tick salt
    // They don't have the cycle entropy
    // They don't have Undisputed
    
    uint8_t message[256];
    size_t offset = 0;
    
    // Component 1: master_secret
    std::memcpy(message + offset, master_secret_.data(), master_len_);
    offset += master_len_;
    
    // Separator
    message[offset++] = '|';
    
    // Component 2: termux_dna
    std::memcpy(message + offset, termux_dna_.data(), termux_len_);
    offset += termux_len_;
    
    // Separator
    message[offset++] = '|';
    
    // Component 3: timestamp (big-endian)
    for (int i = 7; i >= 0; i--) {
        message[offset++] = static_cast<uint8_t>(
            (timestamp >> (i * 8)) & 0xFF
        );
    }
    
    // SHA256 hash
    std::array<uint8_t, 32> digest;
    SHA256(message, offset, digest.data());
    
    // Wipe message
    RAMWiper::secure_zero(message, sizeof(message));
    
    return digest;
}

DecoyMasterKey UndisputedCoin::get_current_decoy() const {
    std::lock_guard<std::mutex> lock(lock_);
    return current_decoy_;
}

void UndisputedCoin::rotate_decoy() {
    printf("[UNDISPUTED] DECOY ROTATION — disconnecting\n");
    
    {
        std::lock_guard<std::mutex> lock(lock_);
        current_decoy_ = mint_decoy();
    }
    
    printf("[UNDISPUTED] ROTATION COMPLETE — new decoy live\n");
}

void UndisputedCoin::force_rotate() {
    printf("[UNDISPUTED] FORCE ROTATION — COMMANDER TRIGGERED\n");
    rotate_decoy();
}

// ── UNDISPUTED CORE — HIDDEN DERIVATION ──────────────

UndisputedCore UndisputedCoin::derive(
    uint64_t       cycle_id,
    uint8_t        room_id,
    const uint8_t* cycle_entropy,
    size_t         entropy_len
) {
    // This is the real one
    // Lives inside the mesh cycle only (0.27s)
    // Never stored, never transmitted raw
    // By the time they see the swoosh
    // this derivation is already history
    
    // Generate tick salt — lives 0.27s
    auto tick_salt = generate_tick_salt();
    
    UndisputedCore core;
    core.cycle_id     = cycle_id;
    core.room_binding = room_id;
    core.valid        = true;
    
    // Hidden 6-component derivation
    core.live_hash = derive_hidden_core(
        cycle_id,
        room_id,
        cycle_entropy,
        entropy_len,
        tick_salt.data(),
        tick_salt.size()
    );
    
    // Wipe tick salt immediately
    RAMWiper::secure_zero(tick_salt.data(), tick_salt.size());
    
    return core;
}

std::array<uint8_t, 32> UndisputedCoin::derive_hidden_core(
    uint64_t       cycle_id,
    uint8_t        room_id,
    const uint8_t* entropy,
    size_t         entropy_len,
    const uint8_t* tick_salt,
    size_t         salt_len
) {
    // The real derivation
    // All six components must be correct simultaneously
    // That's the time machine problem
    //
    // Component 1: master_secret  — they might get this (decoy)
    // Component 2: termux_dna     — hardware only, SD card
    // Component 3: cycle_id       — which 0.27s tick
    // Component 4: room_id        — which room right now
    // Component 5: entropy        — mesh-generated this cycle
    // Component 6: tick_salt      — lives 0.27s then gone
    //
    // They need ALL SIX at the SAME TIME
    // That's the time machine problem
    
    uint8_t message[512];
    size_t offset = 0;
    
    // Component 1: master_secret
    std::memcpy(message + offset, master_secret_.data(), master_len_);
    offset += master_len_;
    message[offset++] = '|';
    message[offset++] = '|';
    
    // Component 2: termux_dna
    std::memcpy(message + offset, termux_dna_.data(), termux_len_);
    offset += termux_len_;
    message[offset++] = '|';
    message[offset++] = '|';
    
    // Component 3: cycle_id (big-endian)
    for (int i = 7; i >= 0; i--) {
        message[offset++] = static_cast<uint8_t>(
            (cycle_id >> (i * 8)) & 0xFF
        );
    }
    message[offset++] = '|';
    message[offset++] = '|';
    
    // Component 4: room_id
    message[offset++] = room_id;
    message[offset++] = '|';
    message[offset++] = '|';
    
    // Component 5: cycle_entropy
    size_t entropy_copy = entropy_len;
    if (entropy_copy > 128) entropy_copy = 128;
    std::memcpy(message + offset, entropy, entropy_copy);
    offset += entropy_copy;
    message[offset++] = '|';
    message[offset++] = '|';
    
    // Component 6: tick_salt
    std::memcpy(message + offset, tick_salt, salt_len);
    offset += salt_len;
    
    // HMAC-SHA256 keyed with sovereign ORCID
    std::array<uint8_t, 32> result;
    unsigned int hmac_len = 32;
    
    HMAC(
        EVP_sha256(),
        sovereign_orcid_.data(),
        static_cast<int>(orcid_len_),
        message,
        offset,
        result.data(),
        &hmac_len
    );
    
    // Wipe message
    RAMWiper::secure_zero(message, sizeof(message));
    
    return result;
}

// ── VALIDATION ───────────────────────────────────────

bool UndisputedCoin::validate(
    const UndisputedCore& core,
    uint64_t              expected_cycle,
    uint8_t               expected_room
) {
    // Wrong cycle = invalid — already gone
    if (core.cycle_id != expected_cycle) {
        printf("[UNDISPUTED] VALIDATION FAILED — wrong cycle\n");
        return false;
    }
    
    // Wrong room = invalid — token is room-bound
    if (core.room_binding != expected_room) {
        printf("[UNDISPUTED] VALIDATION FAILED — wrong room binding\n");
        return false;
    }
    
    // Already dissolved
    if (!core.valid) {
        printf("[UNDISPUTED] VALIDATION FAILED — already dissolved\n");
        return false;
    }
    
    // Empty hash — never derived properly
    bool empty = true;
    for (size_t i = 0; i < 32; i++) {
        if (core.live_hash[i] != 0) {
            empty = false;
            break;
        }
    }
    if (empty) {
        printf("[UNDISPUTED] VALIDATION FAILED — empty core\n");
        return false;
    }
    
    printf("[UNDISPUTED] VALIDATED — cycle %llu room %d\n",
           (unsigned long long)core.cycle_id, core.room_binding);
    
    return true;
}

// ── DISSOLVE / DENY ──────────────────────────────────

void UndisputedCoin::dissolve(UndisputedCore& core) {
    // Token dies
    // Decoy survives — still out there as bait
    // They think they won if they grabbed the decoy
    // They got one line, one heartbeat
    // Already rotated, already gone
    
    core.valid = false;
    core.live_hash.fill(0); // Wipe the live hash
    // cycle_id and room_binding stay for audit trail
    
    printf("[UNDISPUTED] DISSOLVED — token dead\n");
    printf("[UNDISPUTED] DECOY INTACT — bait still live\n");
}

void UndisputedCoin::deny(UndisputedCore& core, bool route_to_sit) {
    // Attacker path — caught red-handed
    // Dissolve the token AND activate SIT routing
    
    core.valid = false;
    core.live_hash.fill(0);
    
    if (route_to_sit) {
        set_sit_ops(true);
        printf("[UNDISPUTED] DENY — ATTACKER DETECTED\n");
        printf("[UNDISPUTED] SIT OPS ACTIVATED — routing to Room 5\n");
    } else {
        printf("[UNDISPUTED] DENY — no SIT routing\n");
    }
}

// ── SIT OPS ──────────────────────────────────────────

void UndisputedCoin::set_sit_ops(bool active) {
    std::lock_guard<std::mutex> lock(lock_);
    sit_ops_active_ = active;
    printf("[UNDISPUTED] SIT OPS %s\n",
           active ? "ACTIVE" : "CLEARED");
}

bool UndisputedCoin::is_sit_active() const {
    std::lock_guard<std::mutex> lock(lock_);
    return sit_ops_active_;
}

// ── TICK SALT ────────────────────────────────────────

std::array<uint8_t, 16> UndisputedCoin::generate_tick_salt() {
    // Lives exactly 0.27 seconds
    // Generated from OS entropy
    // Never stored
    // This is the component they can never get in time
    // even if they have everything else
    
    std::array<uint8_t, 16> salt;
    
    if (RAND_bytes(salt.data(), salt.size()) != 1) {
        // Fallback to time-based if RAND fails
        auto ns = std::chrono::high_resolution_clock::now()
                      .time_since_epoch().count();
        
        uint8_t fallback[128];
        size_t offset = 0;
        
        // ns timestamp
        for (int i = 7; i >= 0; i--) {
            fallback[offset++] = static_cast<uint8_t>(
                (ns >> (i * 8)) & 0xFF
            );
        }
        
        // master_secret
        std::memcpy(fallback + offset, master_secret_.data(), master_len_);
        offset += master_len_;
        
        // SHA256
        unsigned char digest[SHA256_DIGEST_LENGTH];
        SHA256(fallback, offset, digest);
        
        // Take first 16 bytes
        std::memcpy(salt.data(), digest, 16);
        
        // Wipe fallback
        RAMWiper::secure_zero(fallback, sizeof(fallback));
    }
    
    return salt;
}

} // namespace mesh

// ── HARDENING IMPLEMENTATION ────────────────────────────

namespace mesh {

void UndisputedCoin::harden() {
    // Disable core dumps (prevents secrets leaking via crash dumps)
    struct rlimit rl;
    rl.rlim_cur = 0;
    rl.rlim_max = 0;
    ::setrlimit(RLIMIT_CORE, &rl);
    
    // Lock memory pages (prevent OS swapping sensitive buffers)
    mlockall(MCL_CURRENT | MCL_FUTURE);
    
    // Seed OpenSSL random number generator with system entropy
    RAND_poll();
}

} // namespace mesh

