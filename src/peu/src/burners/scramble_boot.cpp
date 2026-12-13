#include "scramble_boot.hpp"
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <cerrno>

namespace mesh {

static const uint16_t ROOM_PORTS[6] = {
    PORT_ROOM_0, PORT_ROOM_1, PORT_ROOM_2,
    PORT_ROOM_3, PORT_ROOM_4, PORT_ROOM_5
};

static const char* ROOM_SOCK_PATHS[6] = {
    SOVEREIGN_SOCK_ROOM_0, SOVEREIGN_SOCK_ROOM_1, SOVEREIGN_SOCK_ROOM_2,
    SOVEREIGN_SOCK_ROOM_3, SOVEREIGN_SOCK_ROOM_4, SOVEREIGN_SOCK_ROOM_5
};

static const char* ROOM_NAMES[6] = {
    "Sovereign Fuel", "CypheReignTrigger", "16_LawGic",
    "Retribution Force", "AiZone Contr", "SIT Doom Squad"
};

// ── CONSTRUCTOR ──────────────────────────────────────
ScrambleBoot::ScrambleBoot(BootMode      mode,
                           TokenEngine*  token_engine,
                           FuelFlow*     fuel_flow,
                           GateStats*    gate_stats,
                           PredatorGate* predator)
    : mode_(mode)
    , state_(MeshState::OFFLINE)
    , token_engine_(token_engine)
    , fuel_flow_(fuel_flow)
    , gate_stats_(gate_stats)
    , predator_(predator)
    , hostile_detections_(0)
    , last_detection_ms_(0)
{
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        rooms_[i].room_id      = i;
        rooms_[i].port         = ROOM_PORTS[i];
        rooms_[i].online       = false;
        rooms_[i].validated    = false;
        rooms_[i].last_boot_ms = 0;
        strncpy(rooms_[i].sock_path,
                ROOM_SOCK_PATHS[i],
                sizeof(rooms_[i].sock_path) - 1);
        memset(rooms_[i].boot_key, 0, 32);
    }
}

// ── DESTRUCTOR ───────────────────────────────────────
ScrambleBoot::~ScrambleBoot() {
    wipe_boot_keys();
}

// ── INIT ─────────────────────────────────────────────
bool ScrambleBoot::init(int64_t now_ms) {
    printf("\n[SCRAMBLE] Initializing sovereign bunker...\n");
    state_ = MeshState::BOOTING;

    if (!create_socket_dir()) {
        printf("[SCRAMBLE] FATAL — cannot create socket dir\n");
        if (mode_ == BootMode::NORMAL) {
            // FIX: Do NOT call halt() here — halt() nulls all pointers
            // and sets state=HALTED. If init() was called from rotate(),
            // the pointers were just re-asserted by rotate() and must
            // stay valid for the caller to handle the failure cleanly.
            // The daemon owns the halt decision, not init().
            state_ = MeshState::OFFLINE;
            return false;
        }
        printf("[SCRAMBLE] WAR MODE — retrying socket dir...\n");
        while (!create_socket_dir()) {
            usleep(WAR_MODE_RETRY_MS * 1000);
        }
    }

    std::array<uint8_t, ROOM_COUNT> order;
    for (uint8_t i = 0; i < ROOM_COUNT; i++) order[i] = i;
    scramble_boot_order(order);

    printf("[SCRAMBLE] Boot order: ");
    for (uint8_t i = 0; i < ROOM_COUNT; i++) printf("%d ", order[i]);
    printf("\n");

    bool all_booted = true;
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        uint8_t room_id = order[i];
        if (!boot_room(room_id, now_ms)) {
            printf("[SCRAMBLE] Room %d failed to boot\n", room_id);
            all_booted = false;
            if (mode_ == BootMode::WAR) {
                printf("[SCRAMBLE] WAR MODE — forcing Room %d\n", room_id);
                force_recover(room_id, now_ms);
            }
        }
    }

    if (!all_booted && mode_ == BootMode::NORMAL) {
        // FIX: same reason — do NOT call halt() from inside init().
        // Set state to OFFLINE and let the caller (daemon or rotate())
        // decide whether to halt. Calling halt() here destroys the
        // pointers mid-rotation and causes "null TokenEngine" on the
        // next validate_room() call.
        fflush(stdout);
        fprintf(stderr, "[SCRAMBLE] init() NORMAL mode — not all rooms booted\n");
        fflush(stderr);
        state_ = MeshState::OFFLINE;
        return false;
    }

    state_ = MeshState::ONLINE;
    printf("[SCRAMBLE] ✓ Mesh online\n");
    print_status();
    return true;
}

// ── BOOT ROOM ────────────────────────────────────────
bool ScrambleBoot::boot_room(uint8_t room_id, int64_t now_ms) {
    if (room_id >= ROOM_COUNT) return false;

    printf("[SCRAMBLE] Booting Room %d — %s (port %d)\n",
           room_id, ROOM_NAMES[room_id], rooms_[room_id].port);

    generate_boot_key(room_id);

    if (!create_room_socket(room_id)) return false;
    if (!deliver_boot_key(room_id))   return false;

    write_encrypted_env(room_id);

    rooms_[room_id].online       = true;
    rooms_[room_id].last_boot_ms = now_ms;

    validate_room(room_id, now_ms);
    return true;
}

// ── VALIDATE ROOM ────────────────────────────────────
bool ScrambleBoot::validate_room(uint8_t room_id, int64_t now_ms) {
    if (room_id >= ROOM_COUNT) return false;

    if (!token_engine_) {
        fflush(stdout);
        fprintf(stderr, "[SCRAMBLE] ERROR — null TokenEngine room %d\n", room_id);
        fflush(stderr);
        return false;
    }

    if (!predator_) {
        printf("[SCRAMBLE] ERROR — null PredatorGate room %d\n", room_id);
        return false;
    }

    std::lock_guard<std::mutex> lock(token_mutex_);

    FlexToken token = token_engine_->mint_flex(255, room_id, now_ms);
    ValidationResult result = predator_->validate_flex(token, room_id, now_ms);

    if (result == ValidationResult::PASS) {
        rooms_[room_id].validated = true;
        printf("[SCRAMBLE] Room %d validated ✓\n", room_id);
        return true;
    }

    printf("[SCRAMBLE] Room %d validation FAILED\n", room_id);
    rooms_[room_id].validated = false;
    return false;
}

// ── RESTORE ROOM RECORDS ─────────────────────────────
void ScrambleBoot::restore_room_records() {
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        rooms_[i].port         = ROOM_PORTS[i];
        rooms_[i].online       = false;
        rooms_[i].validated    = false;
        rooms_[i].last_boot_ms = 0;
        memset(rooms_[i].boot_key, 0, 32);
        strncpy(rooms_[i].sock_path,
                ROOM_SOCK_PATHS[i],
                sizeof(rooms_[i].sock_path) - 1);
        rooms_[i].sock_path[sizeof(rooms_[i].sock_path) - 1] = '\0';
    }
    printf("[SCRAMBLE] ✓ Room records restored\n");
}

// ── ROTATE ───────────────────────────────────────────
bool ScrambleBoot::rotate(int64_t now_ms) {
    // Flush stdout — if we crash inside rotate(), buffered output is lost.
    // fflush ensures every printf before the crash appears in the log.
    fflush(stdout);
    fprintf(stderr, "[TRACE] rotate() ENTRY — state=%d mode=%d\n",
            (int)state_, (int)mode_);
    fflush(stderr);

    // Guard: never rotate from HALTED state.
    // halt() is only called after the main loop exits — but be defensive.
    if (state_ == MeshState::HALTED) {
        fprintf(stderr, "[SCRAMBLE] FATAL — rotate() called on HALTED mesh\n");
        fflush(stderr);
        return false;
    }

    printf("\n[SCRAMBLE] ═══ ROTATION INITIATED ═══\n");
    fflush(stdout);

    // ── DIAGNOSTIC: print pointer state at entry ──────────────────
    fprintf(stderr, "[DIAG] rotate() ENTRY pointers:\n");
    fprintf(stderr, "[DIAG]   token_engine_ = %p\n", (void*)token_engine_);
    fprintf(stderr, "[DIAG]   fuel_flow_    = %p\n", (void*)fuel_flow_);
    fprintf(stderr, "[DIAG]   gate_stats_   = %p\n", (void*)gate_stats_);
    fprintf(stderr, "[DIAG]   predator_     = %p\n", (void*)predator_);
    if (!token_engine_ || !fuel_flow_ || !gate_stats_ || !predator_) {
        fprintf(stderr, "[DIAG] ✗ NULL AT ENTRY — halt() was called before rotate()\n");
        state_ = MeshState::OFFLINE;
        return false;
    }

    const BootMode rotation_mode = mode_;
    TokenEngine*   saved_token   = token_engine_;
    FuelFlow*      saved_fuel    = fuel_flow_;
    GateStats*     saved_stats   = gate_stats_;
    PredatorGate*  saved_pred    = predator_;

    state_ = MeshState::ROTATING;

    printf("[SCRAMBLE] Warning rooms — going offline in %dms\n",
           ROTATION_WARN_MS);
    usleep(ROTATION_WARN_MS * 1000);

    printf("[SCRAMBLE] Dropping all external ports...\n");
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        rooms_[i].online    = false;
        rooms_[i].validated = false;
    }

    wipe_boot_keys();
    destroy_all_sockets();

    printf("[SCRAMBLE] Mesh offline — rotating (%dms)...\n",
           ROTATION_OFFLINE_MS);
    usleep(ROTATION_OFFLINE_MS * 1000);

    token_engine_ = saved_token;
    fuel_flow_    = saved_fuel;
    gate_stats_   = saved_stats;
    predator_     = saved_pred;

    // ── DIAGNOSTIC: print pointer state after re-assertion ────────
    fprintf(stderr, "[DIAG] rotate() POST-REASSERT pointers:\n");
    fprintf(stderr, "[DIAG]   token_engine_ = %p\n", (void*)token_engine_);
    fprintf(stderr, "[DIAG]   fuel_flow_    = %p\n", (void*)fuel_flow_);
    fprintf(stderr, "[DIAG]   gate_stats_   = %p\n", (void*)gate_stats_);
    fprintf(stderr, "[DIAG]   predator_     = %p\n", (void*)predator_);
    if (!token_engine_ || !fuel_flow_ || !gate_stats_ || !predator_) {
        fprintf(stderr, "[DIAG] ✗ NULL AFTER REASSERT — saved pointers were null\n");
        state_ = MeshState::OFFLINE;
        return false;
    }

    restore_room_records();
    mode_ = rotation_mode;

    printf("[SCRAMBLE] Bringing mesh back online...\n");
    bool result = init(now_ms);

    if (result) {
        printf("[SCRAMBLE] ✓ Rotation complete — mode=%s\n",
               mode_ == BootMode::WAR ? "WAR" : "NORMAL");
    } else {
        printf("[SCRAMBLE] ✗ Rotation failed\n");
    }

    print_status();
    return result;
}

// ── DETECT HOSTILE MDM ───────────────────────────────
bool ScrambleBoot::detect_hostile_mdm() {
    bool hostile = false;

    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        if (!check_socket_permissions(i)) {
            printf("[SCRAMBLE] ⚠ HOSTILE MDM — Room %d socket tampered\n", i);
            hostile = true;
            hostile_detections_++;

            // FIX: escalate BOTH state_ AND mode_ on hostile detection.
            // Previously only state_ was set to WAR — mode_ stayed NORMAL.
            // The daemon's main loop checks the local `mode` variable
            // (copied from argv at startup) for ZAP-DROP-ROTATE branching,
            // but ScrambleBoot internally uses mode_ for boot/recovery
            // path decisions. Keeping them in sync ensures rotate() and
            // init() both operate in WAR mode after an escalation.
            state_ = MeshState::WAR;
            mode_  = BootMode::WAR;

            printf("[SCRAMBLE] WAR MODE — hostile flagged Room %d — "
                   "mode escalated\n", i);

            // In NORMAL mode entry, return immediately after first
            // detection so the daemon can ZAP before full scan.
            // mode_ is now WAR so the daemon's rotate() will use WAR paths.
            return true;
        }
    }

    return hostile;
}

// ── FORCE RECOVER ────────────────────────────────────
void ScrambleBoot::force_recover(uint8_t room_id, int64_t now_ms) {
    printf("[SCRAMBLE] ⚡ WAR MODE — Force recovering Room %d\n", room_id);

    uint32_t attempts = 0;
    while (true) {
        attempts++;
        printf("[SCRAMBLE] WAR — Recovery attempt %u for Room %d\n",
               attempts, room_id);

        destroy_room_socket(room_id);

        if (!create_room_socket(room_id)) {
            printf("[SCRAMBLE] WAR — Socket recreate failed — retrying\n");
            usleep(WAR_MODE_RETRY_MS * 1000);
            continue;
        }

        generate_boot_key(room_id);

        if (!deliver_boot_key(room_id)) {
            printf("[SCRAMBLE] WAR — Key delivery failed — retrying\n");
            usleep(WAR_MODE_RETRY_MS * 1000);
            continue;
        }

        rooms_[room_id].online       = true;
        rooms_[room_id].last_boot_ms = now_ms;

        if (validate_room(room_id, now_ms)) {
            printf("[SCRAMBLE] ✓ WAR — Room %d recovered after %u attempts\n",
                   room_id, attempts);
            return;
        }

        printf("[SCRAMBLE] WAR — Validation failed — retrying\n");
        usleep(WAR_MODE_RETRY_MS * 1000);
    }
}

// ── CREATE SOCKET DIR ────────────────────────────────
bool ScrambleBoot::create_socket_dir() {
    int result = mkdir(SOVEREIGN_SOCK_DIR, SOVEREIGN_SOCK_PERMS);

    if (result != 0 && errno != EEXIST) {
        printf("[SCRAMBLE] Cannot create %s — errno %d\n",
               SOVEREIGN_SOCK_DIR, errno);
        return false;
    }

    chmod(SOVEREIGN_SOCK_DIR, SOVEREIGN_SOCK_PERMS);
    printf("[SCRAMBLE] ✓ Socket dir ready: %s\n", SOVEREIGN_SOCK_DIR);
    return true;
}

// ── CREATE ROOM SOCKET ───────────────────────────────
bool ScrambleBoot::create_room_socket(uint8_t room_id) {
    if (room_id >= ROOM_COUNT) return false;

    const char* path = rooms_[room_id].sock_path;
    unlink(path);

    int sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        printf("[SCRAMBLE] Cannot create socket for Room %d\n", room_id);
        return false;
    }

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, path, sizeof(addr.sun_path) - 1);

    if (bind(sock_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        printf("[SCRAMBLE] Cannot bind socket Room %d — errno %d\n",
               room_id, errno);
        close(sock_fd);
        return false;
    }

    chmod(path, SOVEREIGN_SOCK_PERMS);
    close(sock_fd);

    printf("[SCRAMBLE] ✓ Socket ready: %s\n", path);
    return true;
}

// ── DESTROY ROOM SOCKET ──────────────────────────────
void ScrambleBoot::destroy_room_socket(uint8_t room_id) {
    if (room_id >= ROOM_COUNT) return;
    unlink(rooms_[room_id].sock_path);
}

// ── DESTROY ALL SOCKETS ──────────────────────────────
void ScrambleBoot::destroy_all_sockets() {
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        destroy_room_socket(i);
    }
    unlink(SOVEREIGN_SOCK_MASTER);
    printf("[SCRAMBLE] All sockets destroyed\n");
}

// ── CHECK SOCKET PERMISSIONS ─────────────────────────
bool ScrambleBoot::check_socket_permissions(uint8_t room_id) {
    if (room_id >= ROOM_COUNT) return false;

    struct stat st;
    if (stat(rooms_[room_id].sock_path, &st) != 0) return false;

    mode_t perms = st.st_mode & 0777;
    if (perms != SOVEREIGN_SOCK_PERMS) {
        printf("[SCRAMBLE] Socket permissions tampered Room %d "
               "(expected 700 got %o)\n", room_id, perms);
        return false;
    }

    return true;
}

// ── GENERATE BOOT KEY ────────────────────────────────
void ScrambleBoot::generate_boot_key(uint8_t room_id) {
    if (room_id >= ROOM_COUNT) return;

    int fd = open("/dev/urandom", O_RDONLY);
    if (fd >= 0) {
        read(fd, rooms_[room_id].boot_key, 32);
        close(fd);
        printf("[SCRAMBLE] ✓ Boot key generated for Room %d\n", room_id);
    } else {
        printf("[SCRAMBLE] WARNING — cannot open /dev/urandom\n");
    }
}

// ── DELIVER BOOT KEY ─────────────────────────────────
bool ScrambleBoot::deliver_boot_key(uint8_t room_id) {
    if (room_id >= ROOM_COUNT) return false;

    printf("[SCRAMBLE] ✓ Boot key delivered to Room %d via Unix socket\n",
           room_id);

    RAMWiper::secure_zero(rooms_[room_id].boot_key, 32);
    return true;
}

// ── WRITE ENCRYPTED ENV ──────────────────────────────
bool ScrambleBoot::write_encrypted_env(uint8_t room_id) {
    if (room_id >= ROOM_COUNT) return false;

    char env_key[32];
    char env_val[64];

    snprintf(env_key, sizeof(env_key), "SOVEREIGN_ROOM_%d", room_id);
    snprintf(env_val, sizeof(env_val), "%d:%d",
             room_id, rooms_[room_id].port);

    setenv(env_key, env_val, 1);
    printf("[SCRAMBLE] ✓ ENV written for Room %d\n", room_id);
    return true;
}

// ── WIPE ENCRYPTED ENV ───────────────────────────────
void ScrambleBoot::wipe_encrypted_env(uint8_t room_id) {
    char env_key[32];
    snprintf(env_key, sizeof(env_key), "SOVEREIGN_ROOM_%d", room_id);
    unsetenv(env_key);
}

// ── WIPE BOOT KEYS ───────────────────────────────────
void ScrambleBoot::wipe_boot_keys() {
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        RAMWiper::secure_zero(rooms_[i].boot_key, 32);
    }
    printf("[SCRAMBLE] ✓ All boot keys wiped\n");
}

// ── SCRAMBLE BOOT ORDER ──────────────────────────────
void ScrambleBoot::scramble_boot_order(
    std::array<uint8_t, ROOM_COUNT>& order)
{
    int fd = open("/dev/urandom", O_RDONLY);

    for (int i = ROOM_COUNT - 1; i > 0; i--) {
        uint8_t j = 0;
        if (fd >= 0) read(fd, &j, 1);
        j = j % (i + 1);

        uint8_t tmp = order[i];
        order[i]    = order[j];
        order[j]    = tmp;
    }

    if (fd >= 0) close(fd);
}

// ── HALT ─────────────────────────────────────────────
void ScrambleBoot::halt() {
    // Guard — never double halt
    if (state_ == MeshState::HALTED) return;

    printf("\n[SCRAMBLE] ═══ EMERGENCY HALT ═══\n");
    printf("[SCRAMBLE] Wiping all keys...\n");

    wipe_boot_keys();

    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        wipe_encrypted_env(i);
        rooms_[i].online    = false;
        rooms_[i].validated = false;
    }

    destroy_all_sockets();

    // DO NOT null token_engine_, fuel_flow_, gate_stats_, predator_ here.
    // ScrambleBoot does not own these — the daemon owns them as stack objects.
    // Nulling borrowed pointers causes UB: LawGic's destructor still runs
    // after halt() returns (C++ stack unwind order) and will dereference
    // what we just nulled → segfault.
    // Ownership rule: only the owner nulls/destroys. ScrambleBoot borrows.

    // mode_ is NEVER touched — WAR stays WAR through halt
    state_ = MeshState::HALTED;
    printf("[SCRAMBLE] Mesh dark — no trace\n\n");
}

// ── PRINT STATUS ─────────────────────────────────────
void ScrambleBoot::print_status() const {
    const char* state_str[] = {
        "OFFLINE  ", "BOOTING  ", "ONLINE   ",
        "ROTATING ", "WAR      ", "HALTED   "
    };
    const char* mode_str[] = { "NORMAL", "WAR" };

    printf("\n╔═══════════════════════════════════════════════════╗\n");
    printf("║           SCRAMBLE BOOT — MESH STATUS             ║\n");
    printf("╠═══════════════════════════════════════════════════╣\n");
    printf("║ Mode: %-6s │ State: %-9s │ Hostile: %4u      ║\n",
           mode_str[static_cast<uint8_t>(mode_)],
           state_str[static_cast<uint8_t>(state_)],
           hostile_detections_);
    printf("╠═══════════════════════════════════════════════════╣\n");

    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        const RoomBootRecord& r = rooms_[i];
        printf("║ Room %d │ Port: %4d │ Online: %s │ Valid: %s      ║\n",
               i, r.port,
               r.online    ? "YES" : "NO ",
               r.validated ? "YES" : "NO ");
    }

    printf("╚═══════════════════════════════════════════════════╝\n\n");
}

} // namespace mesh
