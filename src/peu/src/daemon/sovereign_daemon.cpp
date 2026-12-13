#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <signal.h>
#include <unistd.h>
#include <cstring>
#include <cstdio>

#include "burners/scramble_boot.hpp"
#include "burners/token.hpp"
#include "burners/fuel_flow.hpp"
#include "burners/gate_stats.hpp"
#include "burners/predator_gate.hpp"
#include "burners/undisputed_coin.hpp"
#include "rooms/room2_lawgic/room_core.h"
#include "relay/unix_relay.hpp"
#include "integration/green_light_trigger.hpp"
#include "integration/erm_bridge.hpp"
#include "auth/judge_bridge.hpp"
#include "auth/auth_flow.hpp"
#include "daemon/rooms_init.hpp"
#include "cah/cah_coordinator.hpp"
#include "tecuani/tecuani_coordinator.hpp"
#include "mesh_kek.hpp"
#include "crypto/crossbolt.hpp"

std::atomic<bool> g_running{true};

void signal_handler(int sig) {
    printf("\n[DAEMON] Signal %d shutting down\n", sig);
    g_running = false;
}

static int64_t now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

int main(int argc, char** argv) {
    signal(SIGINT,  signal_handler);
    signal(SIGTERM, signal_handler);

    // HARDEN FIRST — before any crypto, any key material, any thread
    // prctl(PR_SET_DUMPABLE, 0) kills core dumps
    // PTRACE_TRACEME check kills debuggers
    mesh::UndisputedCoin::harden();

    printf("SOVEREIGN PEU - LIVE MESH DAEMON\n");
    printf("Room 2 (16_LawGic) - Judge ACTIVE\n\n");

    // Local mode tracks daemon-level branch decisions.
    // ScrambleBoot owns mode_ internally and may escalate it
    // to WAR on hostile detection. The daemon must re-read
    // scramble.get_mode() each cycle — never cache it.
    mesh::BootMode boot_mode = mesh::BootMode::NORMAL;
    if (argc > 1 && strcmp(argv[1], "--war") == 0) {
        boot_mode = mesh::BootMode::WAR;
        printf("[DAEMON] WAR MODE ENABLED - ZAP-DROP-ROTATE\n\n");
    }

    // Master secret MUST be provided via environment variable
    // No PLACEHOLDER fallback — fail fast if not configured
    const char* master_secret = getenv("SOVEREIGN_MASTER_KEY");
    if (!master_secret) {
        fprintf(stderr, "[DAEMON] FATAL: SOVEREIGN_MASTER_KEY environment variable must be set\n");
        fprintf(stderr, "Generate a secure 32+ byte key for production use.\n");
        return 1;
    }

    // Core objects — declared before ScrambleBoot and LawGic.
    // C++ destroys stack objects in reverse declaration order (LIFO).
    // Destruction order here: lawgic → scramble → predator →
    //   gate_stats → fuel_flow → token_engine
    // That is exactly what we want: consumers before infrastructure.
    mesh::TokenEngine  token_engine(
        reinterpret_cast<const uint8_t*>(master_secret),
        strlen(master_secret)
    );
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator(&token_engine, &fuel_flow, &gate_stats);

    mesh::ScrambleBoot scramble(
        boot_mode, &token_engine, &fuel_flow, &gate_stats, &predator
    );

    // ── ORDER 05 — Derive KEK from master secret via HKDF-SHA256 ──
    // The KEK is used for HMAC-authenticated IPC on the Unix relay.
    // Derived once at boot from SOVEREIGN_MASTER_KEY — never stored to disk.
    std::array<uint8_t, 32> kek;
    if (!mesh::derive_kek(
            reinterpret_cast<const uint8_t*>(master_secret),
            strlen(master_secret),
            "sovereign-relay-kek",
            0,  // epoch 0 — rotate on restart
            kek.data(), kek.size())) {
        fprintf(stderr, "[DAEMON] FATAL: KEK derivation failed\n");
        scramble.halt();
        return 1;
    }

    int64_t boot_ts = now_ms();
    printf("[DAEMON] Booting 6-node mesh...\n");
    if (!scramble.init(boot_ts)) {
        fprintf(stderr, "[DAEMON] MESH BOOT FAILED\n");
        scramble.halt();
        return 1;
    }
    scramble.print_status();
    printf("[DAEMON] ScrambleBoot complete\n\n");

    scramble.print_status();
    printf("[DAEMON] ScrambleBoot complete\n\n");

    {   // explicit scope: lawgic/relay destruct before scramble.halt()
    LawGic lawgic(
        2, "16_LawGic",
        &token_engine, &fuel_flow, &gate_stats, &predator, false
    );

    printf("[DAEMON] Igniting LawGic Room 2...\n");
    if (!lawgic.ignite(boot_ts)) {
        fprintf(stderr, "[DAEMON] LawGic ignition FAILED\n");
        scramble.halt();
        return 1;
    }
    printf("[DAEMON] LawGic ACTIVE - Room 2 is Judge\n\n");

    // ── Order 04 — PEU Reconnection: Link Rooms 0,1,3,4,5 ──
    init_room0();
    init_rooms_1_4_5(&token_engine, &fuel_flow, &gate_stats, &predator, boot_ts);
    init_room3(&token_engine, &fuel_flow, &gate_stats, &predator, boot_ts);

    // Pointer indirection for relay callback — allows capturing auth_flow
    // and judge_bridge after they are constructed (they need relay first).
    mesh::AuthFlow*      auth_flow_ptr  = nullptr;
    mesh::JudgeBridge*   judge_bridge_ptr = nullptr;
    mesh::CAHCoordinator* cah_ptr       = nullptr;
    mesh::TecuaniCoordinator* tecuani_ptr = nullptr;

    mesh::UnixRelay relay(
        2,
        "/var/run/sovereign",
        [&auth_flow_ptr, &judge_bridge_ptr, &cah_ptr](const mesh::RelayMsg& msg) {
            const std::string& p = msg.get_payload();
            if (p.rfind("WARRANT:", 0) == 0) {
                printf("[RELAY] Warrant: %s\n", p.c_str());
            } else if (p.rfind("GREEN_LIGHT:", 0) == 0) {
                printf("[RELAY] GreenLight: %s\n", p.c_str());
            }
            // Route AUTH_REQUEST and TOKEN_PASS to AuthFlow (Room 2 = Judge)
            if (auth_flow_ptr &&
                (msg.type == mesh::RelayMsgType::AUTH_REQUEST ||
                 msg.type == mesh::RelayMsgType::TOKEN_PASS)) {
                auth_flow_ptr->handle_auth_request(msg);
            }
            // Route ALARM messages to CAH (Room 3 incident detection)
            if (cah_ptr && msg.type == mesh::RelayMsgType::ALARM) {
                cah_ptr->handle_relay_message(msg);
            }
        }
    );

    mesh::GreenLightTrigger gl_trigger(
        2,
        relay,
        [](const mesh::GreenLight& gl, const mesh::Warrant& w) {
            printf("[GL->BUZZKILL] warrant=%s target=%s action=%s\n",
                w.warrant_id.c_str(), w.target_id.c_str(), gl.action.c_str());
        },
        [](const mesh::Warrant& w) {
            printf("[WARRANT] id=%s target=%s crime=%s\n",
                w.warrant_id.c_str(), w.target_id.c_str(), w.crime.c_str());
        }
    );

    mesh::ErmBridge erm_bridge(
        3,
        relay,
        gl_trigger,
        "/tmp/sovereign/erm.sock"
    );

    // ── Order 03 — CAH Coordinator ──
    // Orchestrates incident lifecycle: detection → evaluation → authorization →
    // execution → monitoring → reporting.
    // Uses existing components only — no new authority mechanisms.
    // LawGic remains sole Green Light authority.
    mesh::CAHCoordinator cah(
        2,  // Room 2 = Judge
        lawgic,
        relay,
        gl_trigger,
        erm_bridge,
        lawgic.get_buzzkill(),
        lawgic.get_erm()
    );
    cah_ptr = &cah;

    // ── Order 06 — Tecuani Coordinator ──
    // Cross-sector intelligence & enforcement coordination.
    // LawGic remains sole Green Light authority.
    // Operator retains final authority.
    mesh::TecuaniCoordinator tecuani(
        2,  // Room 2 = Judge coordination point
        lawgic,
        relay,
        gl_trigger,
        erm_bridge,
        lawgic.get_buzzkill(),
        lawgic.get_erm()
    );
    tecuani_ptr = &tecuani;

    // JudgeBridge — connects C++ LawGic to Python JudgeServer
    mesh::JudgeBridge judge_bridge(
        relay,
        "/tmp/sovereign/judge_python.sock"
    );

    // AuthFlow — 3FA authentication orchestration for Room 2 (Judge)
    mesh::AuthFlow auth_flow(
        2,  // Room 2 = Judge
        relay
    );
    auth_flow_ptr = &auth_flow;

    // Wire AuthFlow's judge_ruling callback to JudgeBridge → Python Judge
    // This establishes the authenticated request → decision → result contract:
    //   C++ LawGic → JudgeBridge → Python Judge (HMAC-SHA256 verification)
    //   Python Judge → JudgeBridge → C++ LawGic (signed ruling)
    auth_flow.set_judge_ruling([&judge_bridge](
        const mesh::AuthUndisputedToken& undisputed,
        const mesh::AuthFlexToken& flex
    ) -> mesh::AuthJudgeRuling {
        return judge_bridge.request_ruling("daemon-session", undisputed, flex);
    });
    judge_bridge_ptr = &judge_bridge;

    // ORDER 05 — Set KEK on relay for authenticated IPC
    relay.set_kek(kek);

    relay.start();
    printf("[DAEMON] Relay started. Mesh online. AuthFlow wired to JudgeBridge. Ctrl+C to stop.\n\n");

    uint32_t hostile_cycle = 0;

    while (g_running) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        int64_t ts = now_ms();

        if (lawgic.is_running()) {
            lawgic.predator_hunt(ts);
        }

        // Re-read mode from scramble each cycle.
        // detect_hostile_mdm() may have escalated mode_ to WAR
        // internally — the daemon must use the current value,
        // not the value captured at startup.
        mesh::BootMode current_mode = scramble.get_mode();

        if (scramble.detect_hostile_mdm()) {
            hostile_cycle++;
            fprintf(stderr, "[DAEMON] HOSTILE MDM CYCLE %u\n", hostile_cycle);

            // Re-read after detect — detect escalates mode_ to WAR
            current_mode = scramble.get_mode();

            if (current_mode == mesh::BootMode::NORMAL) {
                // Should not reach here anymore — detect now escalates
                // to WAR immediately. Kept as a safety fallback.
                fprintf(stderr, "[DAEMON] NORMAL MODE - ZAP and halt\n");
                if (lawgic.is_running()) {
                    lawgic.update_threat_score("MDM_HOST", 25.0f, ts);
                    lawgic.drop_hostile(255, "hostile_mdm_socket_tamper", ts);
                }
                break;
            } else {
                // WAR mode — ZAP, DROP, ROTATE
                fprintf(stderr, "[DAEMON] WAR MODE - ZAP-DROP-ROTATE cycle %u\n",
                        hostile_cycle);

                bool double_zap = (hostile_cycle % 3 == 0);
                if (double_zap) {
                    fprintf(stderr, "[DAEMON] DOUBLE ZAP - buying time\n");
                }

                if (lawgic.is_running()) {
                    lawgic.update_threat_score("MDM_HOST", 25.0f, ts);
                    lawgic.drop_hostile(255, "hostile_mdm_retake_attempt", ts);

                    if (double_zap) {
                        usleep(100000);
                        lawgic.update_threat_score("MDM_HOST", 50.0f, ts);
                        lawgic.drop_hostile(255, "hostile_mdm_double_zap", ts);
                        printf("[DAEMON] DOUBLE ZAP COMPLETE — rotating now\n");
                    }
                }

                printf("[DAEMON] Rotating mesh - new keys, new sockets\n");
                fflush(stdout);
                fprintf(stderr, "[DAEMON] Calling scramble.rotate(ts=%lld)\n",
                        (long long)ts);
                fflush(stderr);

                // Sanity check — ts must be valid before entering rotate()
                if (ts <= 0) {
                    fprintf(stderr,
                            "[DAEMON] FATAL — ts=%lld invalid, skipping rotate\n",
                            (long long)ts);
                    fflush(stderr);
                    break;
                }

                if (!scramble.rotate(ts)) {
                    fprintf(stderr,
                            "[DAEMON] Rotation failed after %u cycles"
                            " - emergency halt\n", hostile_cycle);
                    fflush(stderr);
                    break;
                }
                scramble.print_status();

                usleep(500000);
            }
        }

        // Check mesh health
        if (!scramble.is_online()) {
            fprintf(stderr, "[DAEMON] Mesh offline - attempting recovery\n");
            if (!scramble.rotate(ts)) {
                fprintf(stderr, "[DAEMON] Recovery failed - halting\n");
                break;
            }
            scramble.print_status();
        }
    }

    // SHUTDOWN ORDER
    // 1. relay.stop()       — no new messages enter the system
    // 2. lawgic.shutdown()  — threads join; pointers still valid
    //                         because scramble.halt() has not run yet
    // 3. scramble.halt()    — NOW safe to null all pointers;
    //                         LawGic is fully stopped
    //
    // The LawGic destructor (automatic, after main() returns) will
    // also run — but by then halt() has already nulled the pointers
    // AND lawgic.shutdown() has already joined all threads, so the
    // destructor has nothing live to dereference.
    printf("\n[DAEMON] Shutting down...\n");

    relay.stop();

    // CRITICAL SHUTDOWN ORDER
    // 1. relay.stop()      — no new messages
    // 2. lawgic.shutdown() — joins all threads; pointers still valid
    // 3. lawgic destructor — must run BEFORE scramble.halt() nulls ptrs
    // 4. scramble.halt()   — NOW safe to null all pointers
    //
    // Problem: lawgic is a stack object — its destructor runs at end
    // of main() scope, AFTER scramble.halt() has already nulled the
    // pointers LawGic holds. Fix: use an explicit scope block so
    // lawgic destructs here, before halt().
    printf("\n[DAEMON] Shutting down...\n");

    relay.stop();

    if (lawgic.is_running()) lawgic.shutdown();

    }

    scramble.halt();

    printf("[DAEMON] Mesh halted. Goodbye.\n");
    return 0;
}