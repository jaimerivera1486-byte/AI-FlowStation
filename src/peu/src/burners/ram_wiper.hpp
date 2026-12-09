#pragma once

#include <cstddef>
#include <cstdint>
#include <sys/mman.h>

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — RAM WIPER
// Secure memory — lock, zero, wipe
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

class RAMWiper {
public:
    static bool lock_page(void* ptr, size_t size);
    static void unlock_page(void* ptr, size_t size);
    static void secure_zero(void* ptr, size_t size);
    static void deep_wipe(void* ptr, size_t size);
    static bool secure_alloc(void* ptr, size_t size);
    static void secure_free(void* ptr, size_t size);
};

// ── SCOPED WIPER ─────────────────────────────────────
// Auto-wipes when it goes out of scope
template<size_t N>
class SecureBuffer {
public:
    SecureBuffer() {
        RAMWiper::secure_alloc(data_, N);
    }

    ~SecureBuffer() {
        RAMWiper::secure_free(data_, N);
    }

    uint8_t*       data()       { return data_; }
    const uint8_t* data() const { return data_; }
    size_t         size() const { return N; }

    // No copy — sensitive data never duplicates
    SecureBuffer(const SecureBuffer&)            = delete;
    SecureBuffer& operator=(const SecureBuffer&) = delete;

private:
    uint8_t data_[N];
};

} // namespace mesh
