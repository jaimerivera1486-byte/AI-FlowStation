# Judge Authority Boundary Audit

**Repository:** `jaimerivera1486-byte/AI-FlowStation`
**Target:** `main`
**Audit date:** 2026-12-13
**Authority:** Founder - Juan Jaime Rivera Zamorano

## Executive status

The intended authority model is not fully implemented. LawGic contains Judge-like functions, but judicial decisions can also be synthesized or accepted by adapters, triggers, and Room 0. Several authorization paths do not verify a cryptographic ruling or validate the originating room.

This audit is read-only. No authority code or security behavior was changed.

## Findings summary

| # | Severity | File | Lines | Vulnerability | Confidence |
|---|----------|------|-------|---------------|------------|
| 1 | 🔴 CRITICAL | `src/peu/src/rooms/room2_lawgic/room_core.cpp` | 345-396 | 3FA validation is boolean-only and does not cryptographically validate TOTP, Undisputed, or Flex factors | 9/10 |
| 2 | 🔴 CRITICAL | `src/peu/src/burners/buzzkill.cpp` | 179-219 | Zero-tolerance enforcement can execute without a warrant or Green Light | 10/10 |
| 3 | 🟠 HIGH | `src/peu/peu_adapter.cpp` | 238-279 | Default/stub adapter independently approves operations through a local allow-list | 10/10 |
| 4 | 🟠 HIGH | `src/peu/src/core/predator.cpp` | 190-200, 234-246, 252-264 | Apex Predator broadcasts warrant-like and Room 0 Apex commands | 10/10 |
| 5 | 🟠 HIGH | `src/peu/src/room0/room0.cpp` | 120-145 | Room 0 independently allocates and stores federal warrants | 10/10 |
| 6 | 🟠 HIGH | `src/peu/src/integration/green_light_trigger.cpp` | 166-220, 224-240, 268-294 | Warrant/Green-Light payloads are accepted without signature or originating-room verification | 9/10 |
| 7 | 🟠 HIGH | `src/peu/src/rooms/room2_lawgic/room_core.cpp` | 692-817 | Test-mode override fallback accepts arbitrary nonempty override tokens | 9/10 |
| 8 | 🟠 HIGH | `src/peu/src/auth/judge_bridge.cpp` | 65-112 | Bridge forwards to `/tmp/sovereign/judge_python.sock`, but no `judge_server.py` or Python Judge service is present in this checkout | 10/10 |
| 9 | 🟠 HIGH | `src/peu/src/relay/unix_relay.cpp` | 84-103 | Legacy unsigned relay messages can be accepted when relay authentication is disabled | 9/10 |
| 10 | 🟠 HIGH | `src/peu/peu_adapter_real.cpp` | 312-334 | Real adapter warrant, verification, Buzzkill, and status operations remain false/unimplemented | 10/10 |

## Authoritative implementation findings

### LawGic, Green Lights, and Warrants

- Room 2 LawGic contains Green-Light and warrant logic in `src/peu/src/rooms/room2_lawgic/room_core.cpp:421-459`.
- A separate trigger implementation synthesizes warrant and Green-Light objects in `src/peu/src/integration/green_light_trigger.cpp:51-145`.
- LawGic 3FA validation does not prove TOTP or token cryptography. It accepts caller-supplied booleans and simple presence/state checks in `src/peu/src/rooms/room2_lawgic/room_core.cpp:345-396`.
- The test-mode override path accepts arbitrary nonempty override data in `src/peu/src/rooms/room2_lawgic/room_core.cpp:692-728` whenever no token engine is configured.

**Violation:** Multiple components can create or emulate judicial objects, and the sole-Judge rule is not enforced cryptographically.

### JudgeBridge and Python distribution

- `src/peu/src/auth/judge_bridge.cpp:65-112` sends 3FA/ruling requests to `/tmp/sovereign/judge_python.sock`.
- No `judge_server.py`, matching Python Judge service, or Secretary/Recorder implementation exists in the consolidated checkout.
- The bridge is therefore incomplete from LawGic to a real Python distribution hub.

**Violation:** The C++ implementation has a socket path but no verified Python recipient, and no cryptographic ruling origin can be checked end-to-end.

### Room 0 SOC

- `src/peu/src/room0/room0.cpp:120-145` implements `issue_federal_warrant()` and directly stores the warrant in Room 0.
- `src/peu/src/room0/room0.cpp:176-186` receives SOC intelligence through direct in-process calls.
- `src/peu/src/room0/room0_soc.hpp:1-87` defines the SOC data model.

**Violation:** Room 0 can issue federal warrants, contrary to its SOC-only role.

### Apex Predator

- `src/peu/src/core/predator.cpp:190-200` broadcasts `APEX_HOSTILE` as a warrant.
- `src/peu/src/core/predator.cpp:234-246` broadcasts Room 0 Apex authority commands.
- `src/peu/src/core/predator.cpp:252-264` broadcasts Apex sweep authority commands.
- No confirmed Apex instantiation was found in the daemon initialization path.

**Violation:** Apex contains warrant-like/enforcement broadcasts even though its intended role is correlation and threat hunting.

### ERM and enforcement

- `src/peu/src/burners/buzzkill.cpp:179-219` can execute directly.
- Room 3 calls this execution path in `src/peu/src/rooms/room3_retribution/room_core.cpp:379-394`.
- Room 4 calls similar enforcement in `src/peu/src/rooms/room4_aizone/aizone.cpp:437-449`.
- Generic room cores contain direct enforcement access in `src/peu/src/core/room_core.cpp:192-205`.
- ERM bridge behavior is in `src/peu/src/integration/erm_bridge.cpp:62-95,112-151`.

**Violation:** Enforcement is reachable without a verified warrant/Green-Light origin.

### Adapter and bridge bypass

- `src/peu/peu_adapter.cpp:238-279` independently grants Green Lights for named operation classes.
- `src/peu/python/peu_adapter_python.cpp:55-57` forces the stub adapter factory binding.
- `src/peu/peu_adapter_real.cpp:312-334` leaves warrant and enforcement operations unimplemented.
- `src/peu/src/integration/green_light_trigger.cpp:224-240` accepts fields such as `issued_by == 2` but does not verify a signature.
- `src/peu/src/integration/green_light_trigger.cpp:268-294` forcibly sets `issued_by = 2` while parsing and never validates `judge_signature`.

**Violation:** Adapters and triggers can approve or normalize authorization payloads without cryptographic Room 2 origin verification.

### Relay origin and authentication

- `src/peu/src/relay/unix_relay.cpp:84-103` allows unsigned legacy messages when authentication is disabled.
- `src/peu/src/daemon/sovereign_daemon.cpp:242-245` provisions a KEK on one relay, but an end-to-end per-room relay provisioning path was not established.
- Room relay methods in Room 1, Room 2, and Room 3 are logging stubs rather than verified socket sends:
  - `src/peu/src/rooms/room1_3fa_cert/room_core.cpp:138-141`
  - `src/peu/src/rooms/room2_lawgic/room_core.cpp:156-158`
  - `src/peu/src/rooms/room3_retribution/room_core.cpp:179-181`

**Violation:** A room can accept or send authorization or alarm data without an established end-to-end origin-validation path.

## Verified data-flow diagrams

### Intended decision path

```text
Room 2 LawGic
  -> signed warrant/Green-Light ruling
  -> Python judge_server.py Secretary/Recorder/Distribution Hub
  -> designated room Unix relays
  -> enforcement or controlled operation
```

**Current status:** Not verified end-to-end. Room 2 can synthesize decisions locally; the Python Secretary service is absent; room relay delivery is incomplete; accepted payloads lack cryptographic sender verification.

### Intended alarm path

```text
Room relays
  -> Python judge_server.py distribution hub
  -> Room 0 SOC
  -> Apex Predator correlation/threat hunting
  -> findings returned to LawGic for judgment
```

**Current status:** Partially present but not wired end-to-end. Unix relay ALARM broadcast exists in `src/peu/src/relay/unix_relay.cpp:248-251`; CAH can receive alarm traffic in `src/peu/src/daemon/sovereign_daemon.cpp:159-162`; but no room-to-SOC relay path, Python Secretary implementation, or confirmed Apex-to-SOC instantiation was found.

## Mock, experimental, and unverified implementations

- Default PEU adapter: local allow-list and simulated authorization.
- Python PEU binding: forces stub adapter behavior.
- LawGic override fallback: arbitrary test-mode acceptance.
- Room relay relay-to-room methods: logs only.
- JudgeBridge: socket recipient absent.
- Real PEU adapter: warrant/enforcement operations false.
- ERM: external server behavior unverified.
- Apex: implementation exists, but instantiation and SOC wiring are unverified.

## Recommended corrective actions

1. Make Room 2 LawGic the only code path that creates warrant/Green-Light objects.
2. Implement cryptographic 3FA validation and ruling signatures before any decision is issued.
3. Add mandatory `sender_room == 2` and signature verification in every warrant/Green-Light receiver.
4. Remove independent warrant APIs from Room 0 and all warrant-like broadcast methods from Apex Predator.
5. Remove zero-tolerance execution and adapter/trigger approval paths that lack verified LawGic rulings.
6. Add `judge_server.py` only as Secretary/Recorder/Unix Distribution Hub, with no approval APIs.
7. Replace unsigned legacy relay support or fail closed outside isolated test processes.
8. Wire room alarm relay delivery to Room 0 SOC and make Apex emit observations only.
9. Re-run authority tests after separate Founder authorization; do not weaken tests or security behavior.

## Founder review status

Mission 002 may not be declared complete until these authority violations are resolved or explicitly accepted. No authority code was modified during this audit.
