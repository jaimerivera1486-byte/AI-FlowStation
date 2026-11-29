# PEU Adapter Stub Limitations (Mission 025 Baseline)

**Date**: 2026-11-25
**Mission**: 025 — MEXIFLOW INDUSTRIAL BOOT & SHOWCASE
**Phase**: 1 — INITIALIZATION

---

## Current Behavior

All methods in `PEUAdapterImpl` return success based on operation-name matching only. No real cryptographic verification is performed.

---

## Methods Implemented as Stubs

| Method | Current Behavior | Production Requirement |
|--------|------------------|------------------------|
| `authenticate_operator()` | Returns `true` if credentials non-empty | PBKDF2-SHA256 (260K iter), 6-digit PIN, 4hr TTL, session persistence |
| `validate_undisputed_token()` | Returns `true` if token length >= 32 | 6-component HMAC-SHA256 verification (master_secret + DNA + cycle + room + entropy + tick_salt) |
| `validate_flex_token()` | Returns `true` if token length >= 16 | HMAC-SHA256 + 30s TTL + two-factor + room-to-room binding |
| `request_green_light()` | Returns `true` for allow-listed operations only | Ed25519 signature verification (Room 2 / Justice Py), warrant linkage, scope enforcement, replay protection, revocation |
| `check_fuel_level()` | Returns `true` for sector 0-5 | Real fuel level queries from FuelTank |
| `consume_fuel()` | Returns `true` | Actual fuel consumption with sector limits |
| `get_fuel_level()` | Returns static 300 | Real fuel level from FuelTank |
| `report_incident()` | Logs and returns `true` | Incident logging with evidence, severity, sector routing |
| `request_warrant()` | Returns `true` if target/evidence non-empty | Warrant creation with evidence hash, judge signature, Room 0 copy |
| `verify_warrant()` | Returns `true` if warrant_id non-empty | Full warrant validation: evidence hash, judge signature, expiry, Room 0 copy |
| `trigger_buzzkill()` | Logs and returns `true` | SIGKILL-style enforcement with policy evaluation |
| `check_buzzkill_status()` | Returns `false` | Real status query |
| `send_to_room()` | Logs and returns `true` | Unix relay message delivery to specific room |
| `broadcast_alarm()` | Logs and returns `true` | Broadcast to all rooms with priority |
| `get_sector_status()` | Returns "SECURE" | Real sector health/status query |
| `is_sector_healthy()` | Returns `true` | Real health check |
| `initiate_scramble_boot()` | Returns `true` | MDM detection, force recover, key rotation |
| `verify_boot_integrity()` | Returns `true` | Boot integrity verification |
| `shutdown()` | Logs only | Graceful shutdown with state persistence |

---

## NOT Implemented (Required for Production)

### Cryptographic Grant Verification
- **Ed25519 signature verification for Green Light grants**
- **Warrant validation** (evidence hash, judge signature, Room 0 copy)
- **Undisputed Coin 6-component HMAC verification** (master_secret + DNA + cycle + room + entropy + tick_salt)
- **FLEX Token HMAC-SHA256 + TTL + two-factor verification**
- **Cryptographic grant verification** (scope, expiry, nonce, revocation)

### Key Management
- **Room 2 Ed25519 key generation, storage, rotation**
- **Private key protection** (mlock'd memory, never in swap)
- **Key rotation protocol** with audit trail
- **Public key distribution** to Room 0

### Security Controls
- **Nonce/sequence replay protection**
- **Revocation API** for grants
- **Scope enforcement** (grant for "ai_inference:req-123" ≠ "shell_execute_privileged")
- **Fail-closed on unavailable dependencies**

### Testing Requirements (Negative Tests)
- Forged grant = DENY
- Expired grant = DENY
- Wrong issuer = DENY
- Wrong scope = DENY
- Replayed grant = DENY
- Revoked grant = DENY

---

## Architecture Notes

### Authority Boundaries (Mandatory)
| Authority | Role | Constraint |
|-----------|------|------------|
| **Undisputed** | Single root/boss authority | Not a peer to FLEX |
| **FLEX** | Subordinate operational verification | Not root authority |
| **Room 2 / Justice Py** | **Sole normal issuer** of Warrants & Green Lights | Not Room 0, not FLEX |
| **Room 0** | Auth gateway, entropy, SOC, APEX Predator | **Not Judge** |
| **Startup Emergency** | Narrow containment only | **Cannot issue Green Lights** |
| **AI** | Cannot authorize own execution | Must go through Room 2 |

### Division 5 Must Not Become a Second Judge
- Production signing, key custody, rotation, revocation → PEU Room 2 or explicitly authorized service
- Division 5 verifies authoritative grants using approved public verification material
- Local test signer only for clearly non-production tests

---

## Integration Status

| Component | Status | Notes |
|-----------|--------|-------|
| PEU Adapter (Division 5) | 🔴 STUB | Operation-name matching only |
| Governance (Legacy) | ✅ VERIFIED | Policy-based, Green Light from Room 2 |
| Turf Control (Legacy) | ✅ VERIFIED | Sector policies, FLEX/UNDISPUTED tokens |

---

## Next Steps (Stage 2 — PEU Grant Verification)

Per Mission 025 Integration Sequence:

1. **Room 2 Ed25519 Key Management** (Week 7)
2. **Cryptographic Green Light Grants** (Week 7-8)
3. **Cryptographic Warrant Validation** (Week 8)
4. **Undisputed Coin Verification** (Week 9)
5. **FLEX Token Verification** (Week 9-10)

**Authorization Required**: Stage 2 requires explicit Operator authorization.

---

## Verification

To verify stub behavior:
```bash
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation/build
./test_peu_governance
./test_turf_control
```

Both tests pass with current stub implementation.

---

**Document Status**: BASELINE ESTABLISHED
**Next Update**: After Stage 2 implementation (requires authorization)