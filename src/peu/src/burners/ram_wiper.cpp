#include "ram_wiper.hpp"
#include <cstdint>
#include <cstddef>
#include <sys/mman.h>

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — RAM WIPER IMPLEMENTATION
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── LOCK PAGE ────────────────────────────────────────
// Prevents OS from swapping this memory to disk
bool RAMWiper::lock_page(void* ptr, size_t size) {
    return mlock(ptr, size) == 0;
}

// ── UNLOCK PAGE ──────────────────────────────────────
void RAMWiper::unlock_page(void* ptr, size_t size) {
    munlock(ptr, size);
}

// ── SECURE ZERO ──────────────────────────────────────
// volatile forces compiler to actually write zeros
// Without it — compiler skips the write (dangerous)
void RAMWiper::secure_zero(void* ptr, size_t size) {
    volatile uint8_t* p = static_cast<volatile uint8_t*>(ptr);
    for (size_t i = 0; i < size; i++) {
        p[i] = 0x00;
    }
    // Memory barrier — CPU cannot reorder past this
    __asm__ __volatile__("" ::: "memory");
}

// ── DEEP WIPE ────────────────────────────────────────
// 4-pass wipe — memory forensics gets nothing
// Pass 1: 0xFF  Pass 2: 0x00
// Pass 3: 0xAA  Pass 4: 0x00
void RAMWiper::deep_wipe(void* ptr, size_t size) {
    volatile uint8_t* p = static_cast<volatile uint8_t*>(ptr);

    // Pass 1 — all ones
    for (size_t i = 0; i < size; i++) p[i] = 0xFF;
    __asm__ __volatile__("" ::: "memory");

    // Pass 2 — all zeros
    for (size_t i = 0; i < size; i++) p[i] = 0x00;
    __asm__ __volatile__("" ::: "memory");

    // Pass 3 — alternating
    for (size_t i = 0; i < size; i++) p[i] = 0xAA;
    __asm__ __volatile__("" ::: "memory");

    // Pass 4 — final zero
    for (size_t i = 0; i < size; i++) p[i] = 0x00;
    __asm__ __volatile__("" ::: "memory");
}

// ── SECURE ALLOC ─────────────────────────────────────
// Zero first then lock
// Never lock garbage data into memory
bool RAMWiper::secure_alloc(void* ptr, size_t size) {
    secure_zero(ptr, size);
    return lock_page(ptr, size);
}

// ── SECURE FREE ──────────────────────────────────────
// Deep wipe first then unlock
// Never let OS see data on the way out
void RAMWiper::secure_free(void* ptr, size_t size) {
    deep_wipe(ptr, size);
    unlock_page(ptr, size);
}

} // namespace mesh
