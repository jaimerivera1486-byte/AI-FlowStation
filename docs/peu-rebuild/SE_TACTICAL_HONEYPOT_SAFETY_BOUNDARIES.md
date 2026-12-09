# SE_TACTICAL_HONEYPOT_SAFETY_BOUNDARIES.md
## Tactical Honeypot Safety Boundaries — Sector 5 SIT

**Mission**: W3-SE-ARCH-001 — Sovereign PEU Reconstruction & Sector Enforcement Architecture
**Document ID**: SE-HONEYPOT-SAFETY-001
**Classification**: Founder-Authorized Architecture Investigation
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: PROPOSED — Awaiting Founder Approval
**Classification**: FOUNDER EYES ONLY

---

## 1. HONEYPOP DOCTRINE & PRINCIPLES

### 1.1 Core Principle

**Honeypots are controlled deception environments for intelligence collection ONLY. They must never become attack platforms, data exfiltration channels, or vectors for harm to real systems or persons.**

### 1.2 Non-Negotiable Safety Principles

| Principle | Enforcement |
|-----------|-------------|
| **Isolation First** | Network, process, and data isolation mandatory before deployment |
| **No Real Targets** | Only test assets, simulated adversaries, scoped assessments |
| **No Unauthorized Collection** | PII, credentials, real data collection PROHIBITED |
| **Defined Retention** | Maximum 90 days, automatic purge, cryptographic proof of destruction |
| **Operator Control** | Operator can terminate any honeypot at any time |
| **LawGic Authorization** | Green Light required for deployment |
| **Evidence Integrity** | All collected data cryptographically signed and chained |
| **No External Interaction** | Zero outbound connections to production/uncontrolled systems |
| **Audit Everything** | Immutable audit trail for every honeypot action |

---

## 2. HONEYPOP CLASSIFICATION & SAFETY LEVELS

### 2.1 Classification by Interaction Level

| Class | Interaction | Isolation | Max Duration | Data Collection | Approval |
|-------|-------------|-----------|--------------|-----------------|----------|
| **CLASS_1_PASSIVE** | None (listening only) | Network segment | 90 days | Metadata only | LawGic GL |
| **CLASS_2_LOW** | Service emulation | Container + VLAN | 30 days | Connection logs, commands | LawGic GL + Operator |
| **CLASS_3_MEDIUM** | Partial implementation | VM + network seg | 14 days | Session capture, file access | LawGic GL + Operator |
| **CLASS_4_HIGH** | Real services | Dedicated HW/VLAN | 7 days | Full forensic capture | LawGic GL + Operator + Apex |
| **CLASS_5_PURE_DECEPTION** | Fake credentials/breadcrumbs | Isolated net segment | 30 days | Interaction tracking only | LawGic GL |

### 2.2 Safety Boundaries by Class

| Boundary | CLASS_1 | CLASS_2 | CLASS_3 | CLASS_4 | CLASS_5 |
|----------|---------|---------|---------|---------|---------|
| **Network Isolation** | VLAN | Container+VLAN | VM+VLAN | Dedicated VLAN/HW | Isolated segment |
| **Process Isolation** | N/A | Container | VM | Dedicated host | N/A |
| **Data Egress** | NONE | NONE | NONE | NONE | NONE |
| **PII Collection** | PROHIBITED | PROHIBITED | PROHIBITED | PROHIBITED | PROHIBITED |
| **Credential Capture** | N/A | PROHIBITED | REDACTED | REDACTED | FAKE ONLY |
| **Max Concurrent Sessions** | 1000 | 100 | 50 | 10 | 500 |
| **Session Timeout** | 1 hour | 4 hours | 4 hours | 2 hours | 30 min |
| **Auto-Shutdown Triggers** | Standard | Standard+Anomaly | Standard+Anomaly | All triggers | Standard |
| **Operator Confirm/Action** | Per 1000 sessions | Per 100 sessions | Per session | Per session | Per 50 sessions |

---

## 3. MANDATORY SAFETY ARCHITECTURE

### 3.1 Network Isolation (Layer 1)

```cpp
struct NetworkIsolationSpec {
    // Mandatory for ALL classes
    NetworkSegment isolation_segment;      // Dedicated VLAN/namespace
    VlanId vlan_id;                        // Unique per honeypot
    
    // Egress: COMPLETE BLOCK
    FirewallRuleSet egress_rules = {
        .default_action = DENY,
        .rules = {
            {DENY, ANY, ANY, ANY, ANY, "No outbound traffic"},
        }
    };
    
    // Ingress: EXPLICIT ALLOW ONLY
    FirewallRuleSet ingress_rules = {
        .default_action = DENY,
        .rules = {
            // Only from authorized test networks
            {ALLOW, TEST_NETWORK_CIDR, ANY, HONEYPOT_PORT, TCP, "Authorized test traffic"},
            // Operator management
            {ALLOW, OPERATOR_MGMT_CIDR, ANY, MGMT_PORT, TCP, "Operator management"},
            // LawGic monitoring
            {ALLOW, LAWGIC_MGMT_CIDR, ANY, MGMT_PORT, TCP, "LawGic monitoring"},
        }
    };
    
    // Inter-honeypot: DENY by default
    bool inter_honeypot_communication = false;
    
    // DNS: BLOCK external, allow internal only
    DnsPolicy dns_policy = {
        .external_resolution = BLOCK,
        .internal_resolution = ALLOW,
        .allowed_domains = {"sovereign.internal", "test.internal"}
    };
};
```

### 3.2 Process & Host Isolation (Layer 2)

```cpp
struct HostIsolationSpec {
    // Mandatory for CLASS_2+
    IsolationTechnique technique;          // CONTAINER, VM, BARE_METAL
    
    // Resource limits (prevent resource exhaustion)
    ResourceLimits limits = {
        .max_cpu_percent = 50,
        .max_memory_mb = 2048,
        .max_disk_gb = 20,
        .max_processes = 100,
        .max_open_files = 1024,
        .max_network_connections = 1000
    };
    
    // Capability drops (Linux capabilities)
    DroppedCapabilities capabilities = {
        CAP_NET_RAW, CAP_NET_ADMIN, CAP_SYS_ADMIN, CAP_SYS_MODULE,
        CAP_DAC_OVERRIDE, CAP_DAC_READ_SEARCH, CAP_FOWNER,
        CAP_SYS_PTRACE, CAP_SYS_RESOURCE, CAP_MKNOD
    };
    
    // Seccomp profile (syscall filtering)
    SeccompProfile seccomp = {
        .default_action = KILL_PROCESS,
        .allowed_syscalls = {
            // Minimal set for honeypot operation
            "read", "write", "open", "close", "socket", "bind", "listen",
            "accept", "connect", "sendto", "recvfrom", "epoll_wait",
            "clock_gettime", "getpid", "gettid", "exit_group"
        }
    };
    
    // Filesystem: Read-only root, writable only in designated dirs
    FilesystemPolicy fs_policy = {
        .root_readonly = true,
        .writable_paths = {"/var/log/honeypot", "/tmp/honeypot", "/data/honeypot"},
        .noexec_paths = {"/var/log/honeypot", "/tmp/honeypot", "/data/honeypot"},
        .nosuid = true, .nodev = true
    };
};
```

### 3.3 Data Control & Retention (Layer 3)

```cpp
struct DataControlSpec {
    // Collection filters (MANDATORY)
    CollectionFilters filters = {
        .strip_pii = true,                    // Regex-based PII removal
        .redact_credentials = true,           // Strip passwords, keys, tokens
        .hash_ips = true,                     // Hash source IPs (salted)
        .truncate_payloads = true,            // Max payload size per class
        .allowed_protocols = {"TCP", "UDP"},  // Protocol allowlist
        .blocked_patterns = {                 // Never collect
            "password", "secret", "token", "key", "credential",
            "ssn", "credit_card", "pii", "personal"
        }
    };
    
    // Retention policy (MANDATORY)
    RetentionPolicy retention = {
        .max_retention_days = 90,             // Hard limit
        .auto_purge = true,                   // Automatic
        .purge_verification = CRYPTOGRAPHIC,  // Proof of destruction
        .archive_before_purge = false,        // No archive (security)
        .legal_hold_override = false          // Legal hold requires Operator
    };
    
    // Encryption (MANDATORY)
    EncryptionSpec encryption = {
        .algorithm = "AES-256-GCM",
        .key_rotation_days = 7,
        .key_derivation = "HKDF-SHA256",
        .key_storage = "HSM_OR_SECURE_ENCLAVE",
        .encrypt_at_rest = true,
        .encrypt_in_transit = true
    };
    
    // Access control (MANDATORY)
    AccessControlSpec access = {
        .allowed_roles = {"SECTOR_5_COMMANDER", "OPERATOR", "LAWGIC_AUDITOR"},
        .required_approvals = 2,              // Dual control for access
        .audit_all_access = true,
        .time_bounded_access = true,          // Max 4 hour access sessions
        .emergency_revocation = true          // Operator can revoke instantly
    };
};
```

---

## 4. DEPLOYMENT SAFETY GATES

### 4.1 Pre-Deployment Validation (Automated)

```cpp
ValidationResult HoneypotDeploymentValidator::validate(const HoneypotSpec& spec) {
    ValidationResult result;
    
    // Gate 1: Specification completeness
    if (!spec.has_all_mandatory_fields()) {
        result.add_failure("MISSING_MANDATORY_FIELD");
    }
    
    // Gate 2: Safety bounds compliance
    if (!spec.safety_bounds.complies_with_class(spec.classification)) {
        result.add_failure("SAFETY_BOUNDS_VIOLATION");
    }
    
    // Gate 3: Network isolation verifiable
    if (!network_verifier_.verify_isolation(spec.isolation)) {
        result.add_failure("NETWORK_ISOLATION_UNVERIFIED");
    }
    
    // Gate 4: Host isolation verifiable
    if (!host_verifier_.verify_isolation(spec.host_isolation)) {
        result.add_failure("HOST_ISOLATION_UNVERIFIED");
    }
    
    // Gate 5: Data controls compliant
    if (!data_verifier_.verify_controls(spec.data_control)) {
        result.add_failure("DATA_CONTROLS_NON_COMPLIANT");
    }
    
    // Gate 6: Asset registry validation
    if (!asset_registry_.all_assets_registered(spec.assets)) {
        result.add_failure("UNREGISTERED_ASSETS");
    }
    
    // Gate 7: No production system references
    if (spec.references_production_systems()) {
        result.add_failure("PRODUCTION_SYSTEM_REFERENCE");
    }
    
    // Gate 8: No real person identifiers
    if (spec.contains_real_person_identifiers()) {
        result.add_failure("REAL_PERSON_IDENTIFIER");
    }
    
    return result;
}
```

### 4.2 Deployment Authorization Flow

```
┌─────────────────────────────────────────────────────────────────────────────┐
                         HONEYPOP DEPLOYMENT AUTHORIZATION
└─────────────────────────────────────────────────────────────────────────────┘

SECTOR 5 (SIT)                    LAWGIC (ROOM 2)                    OPERATOR
     │                                 │                                 │
     ├─ 1. Submit HoneypotSpec ───────▶│                                 │
     │   (CLASS_1-5, all bounds)       │                                 │
     │                                 │                                 │
     │                        ┌────────▼────────┐                       │
     │                        │ 2. Validate     │                       │
     │                        │    - Spec valid │                       │
     │                        │    - Class OK   │                       │
     │                        │    - Bounds OK  │                       │
     │                        │    - Assets OK  │                       │
     │                        └────────┬────────┘                       │
     │                                 │                                 │
     │                        ┌────────▼────────┐                       │
     │                        │ 3. Issue GL     │                       │
     │                        │    (HONEYPOT_DEPLOY)│                  │
     │                        └────────┬────────┘                       │
     │                                 │                                 │
     │                        ◀────────┤                                 │
     │                        GL ID    │                                 │
     │                                 │                                 │
     ├─ 4. Submit for ───────────────▶│                                 │
     │    Operator Approval            │                                 │
     │                                 │                                 │
     │                                 │                    ┌────────▼────────┐
     │                                 │                    │ 5. Review &     │
     │                                 │                    │    Approve/Reject│
     │                                 │                    └────────┬────────┘
     │                                 │                                 │
     │                                 │                    ◀────────┤
     │                                 │                    Approval   │
     │                                 │                                 │
     │                        ┌────────▼────────┐                       │
     ├───────────────────────▶│ 6. Final Auth   │                       │
     │   DEPLOY HONEYPOT      │    (GL + Op)    │                       │
     │   (Runtime validation) └─────────────────┘                       │
     │                                 │                                 │
     ▼                                 ▼                                 ▼
```

### 4.3 Runtime Deployment Validation

```cpp
DeploymentResult HoneypotOrchestrator::deploy(const HoneypotSpec& spec) {
    DeploymentResult result;
    
    // 1. Re-validate at deployment time
    if (!deployment_validator_.validate(spec).valid) {
        return result.failure("PRE_DEPLOY_VALIDATION_FAILED");
    }
    
    // 2. Provision isolated network
    if (!network_provisioner_.provision(spec.isolation)) {
        return result.failure("NETWORK_PROVISION_FAILED");
    }
    
    // 3. Provision isolated host
    if (!host_provisioner_.provision(spec.host_isolation)) {
        network_provisioner_.teardown(spec.isolation);
        return result.failure("HOST_PROVISION_FAILED");
    }
    
    // 4. Deploy honeypot software
    if (!software_deployer_.deploy(spec)) {
        host_provisioner_.teardown(spec.host_isolation);
        network_provisioner_.teardown(spec.isolation);
        return result.failure("SOFTWARE_DEPLOY_FAILED");
    }
    
    // 5. Apply data controls
    if (!data_controller_.apply(spec.data_control)) {
        software_deployer_.teardown(spec);
        host_provisioner_.teardown(spec.host_isolation);
        network_provisioner_.teardown(spec.isolation);
        return result.failure("DATA_CONTROLS_FAILED");
    }
    
    // 6. Start monitoring
    monitor_.start(spec);
    
    // 7. Record deployment
    audit_log_.record_deployment(spec, result.env_id);
    
    return result.success(spec.env_id);
}
```

---

## 5. OPERATIONAL SAFETY MONITORING

### 5.1 Continuous Health Checks

| Check | Frequency | Failure Action |
|-------|-----------|----------------|
| Network isolation integrity | 30 seconds | Auto-shutdown + alert |
| Host resource limits | 10 seconds | Throttle + alert |
| Process containment | 10 seconds | Kill violating process |
| Data egress attempts | Real-time | Block + alert + audit |
| PII detection in captures | Real-time | Redact + alert + audit |
| Retention policy compliance | Hourly | Auto-purge + audit |
| Encryption key health | Daily | Rotate + alert |
| Access control integrity | Per access | Audit + alert |

### 5.2 Auto-Shutdown Triggers

```cpp
enum class AutoShutdownTrigger {
    NETWORK_ISOLATION_BREACH,      // Unauthorized egress/ingress
    HOST_CONTAINMENT_FAILURE,      // Process escape, resource exhaustion
    PII_DETECTION,                 // Real PII captured (not test data)
    UNAUTHORIZED_ACCESS,           // Access outside approved roles
    RETENTION_VIOLATION,           // Data past retention limit
    ENCRYPTION_FAILURE,            // Key compromise, encrypt failure
    OPERATOR_EMERGENCY_HALT,       // Operator manual trigger
    LAWGIC_REVOCATION,             // Green Light revoked
    ANOMALY_DETECTION,             // ML anomaly (unexpected behavior)
    RESOURCE_EXHAUSTION,           // CPU/mem/disk/net limits hit
    TIME_EXPIRY                    // Deployment window expired
};
```

### 5.3 Auto-Shutdown Procedure

```cpp
void HoneypotOrchestrator::emergency_shutdown(const EnvId& env_id, 
                                               AutoShutdownTrigger trigger) {
    // 1. Immediate network isolation
    network_isolator_.seal(env_id);  // Block ALL traffic
    
    // 2. Process termination
    host_terminator_.kill_all(env_id);  // SIGKILL all processes
    
    // 3. Data preservation (forensic)
    data_preserver_.snapshot(env_id);  // Encrypted snapshot
    
    // 4. Evidence sealing
    evidence_sealer_.seal(env_id);  // Cryptographic seal
    
    // 5. Notification
    notifier_.notify_all(env_id, trigger);
    
    // 6. Audit
    audit_log_.record_emergency_shutdown(env_id, trigger);
    
    // 7. Cleanup (after evidence secured)
    schedule_cleanup(env_id, 24_hours);  // Delayed cleanup for forensics
}
```

---

## 6. DATA HARVEST & EVIDENCE PROTOCOL

### 6.1 Harvest Specification

```cpp
struct HarvestSpec {
    // What to collect
    DataTypes types = {
        .connection_logs = true,
        .command_logs = true,
        .file_access_logs = true,
        .process_execution_logs = true,
        .network_packet_captures = false,  // CLASS_4 only
        .memory_dumps = false,              // CLASS_4 only, Operator approval
    };
    
    // When to collect
    Schedule schedule = {
        .continuous = true,                 // Stream to collector
        .batch_interval = 5_minutes,
        .on_trigger = {ANOMALY, SESSION_END, OPERATOR_REQUEST}
    };
    
    // How to collect
    Method method = {
        .stream_to_collector = true,        // Real-time to secure collector
        .local_buffer_max_mb = 100,         // Local buffer limit
        .compression = "ZSTD",
        .encryption = "AES-256-GCM"
    };
    
    // Filters (MANDATORY)
    Filters filters = {
        .pii_redaction = true,
        .credential_redaction = true,
        .ip_hashing = true,
        .payload_truncation = true,
        .protocol_allowlist = {"SSH", "HTTP", "HTTPS", "TELNET", "FTP"}
    };
}
```

### 6.2 Evidence Chain of Custody

```cpp
struct EvidenceChain {
    EvidenceId evidence_id;
    EnvId env_id;
    Timestamp collected_at;
    CollectorId collector_id;           // Automated collector identity
    CryptographicHash content_hash;     // SHA-256 of raw evidence
    CryptographicSignature collector_sig; // Collector signature
    PreviousEvidenceHash prev_hash;     // Chain link
    SealStatus seal_status = UNSEALED;  // UNSEALED, SEALED, ARCHIVED
    Timestamp sealed_at;
    SealerId sealer_id;                 // LawGic or Operator
    AccessLog access_log;               // Every access recorded
};
```

---

## 7. HONEYPOP LIFECYCLE MANAGEMENT

### 7.1 Lifecycle States

```
┌─────────────┐
│   DESIGN    │ ← Sector 5 Commander creates spec
└──────┬──────┘
       │ submit_for_validation()
       ▼
┌─────────────┐
│  VALIDATED  │ ← Automated validation passes
└──────┬──────┘
       │ submit_for_authorization()
       ▼
┌─────────────────┐
│ PENDING_AUTH    │ ← LawGic validates + Operator approves
└────────┬────────┘
         │ authorize() / reject()
    ┌────┴────┐
    ▼         ▼
┌───────┐ ┌─────────┐
│ACTIVE │ │ REJECTED│
└───┬───┘ └─────────┘
    │
    ├──────────────────┐
    ▼                  ▼
┌─────────┐      ┌───────────┐
│EXPIRED  │      │SHUTDOWN   │ ← Auto or manual
│(time)   │      │(trigger)  │
└────┬────┘      └─────┬─────┘
     │                 │
     └────────┬────────┘
              ▼
       ┌─────────────┐
       │ EVIDENCE    │ ← Data sealed, chain of custody
       │ SEALED      │
       └──────┬──────┘
              │
              ▼
       ┌─────────────┐
       │  ARCHIVED   │ ← Immutable, retention timer started
       └─────────────┘
              │
              ▼ (after retention)
       ┌─────────────┐
       │  PURGED     │ ← Cryptographic proof of destruction
       └─────────────┘
```

### 7.2 State Transition Guards

| Transition | Guard | Authority |
|------------|-------|-----------|
| DESIGN → VALIDATED | All automated checks pass | System |
| VALIDATED → PENDING_AUTH | Spec complete, assets registered | Sector 5 Commander |
| PENDING_AUTH → ACTIVE | LawGic GL valid + Operator approval | LawGic + Operator |
| PENDING_AUTH → REJECTED | Any validation failure | LawGic or Operator |
| ACTIVE → EXPIRED | Deployment window end | System (timer) |
| ACTIVE → SHUTDOWN | Any auto-trigger OR manual | System / Operator / LawGic |
| SHUTDOWN → EVIDENCE_SEALED | Data preserved, chain sealed | System (auto) |
| EVIDENCE_SEALED → ARCHIVED | Retention policy applied | System (auto) |
| ARCHIVED → PURGED | Retention expired, destruction verified | System (auto) |

---

## 8. COMPLIANCE & AUDIT REQUIREMENTS

### 8.1 Continuous Compliance Monitoring

| Requirement | Check | Frequency | Evidence |
|-------------|-------|-----------|----------|
| Network isolation | Verify VLAN/firewall rules | 30 sec | Config hash + runtime verify |
| No production refs | Scan configs/logs | Hourly | Scan report |
| No PII collection | Regex scan captures | Real-time | Redaction log |
| Retention compliance | Compare timestamps | Daily | Retention report |
| Encryption health | Key status, rotation | Daily | Key management log |
| Access control | Audit log review | Per access | Access audit log |
| Operator oversight | Dashboard heartbeat | Continuous | Operator acknowledgment |

### 8.2 Audit Trail (Immutable)

Every honeypot action logs:
- Timestamp (wall + monotonic)
- Actor (System, Commander, Operator, LawGic)
- Action (design, validate, authorize, deploy, harvest, shutdown, seal, purge)
- Environment ID
- Classification
- Safety bounds hash
- Evidence reference (if applicable)
- Cryptographic signature
- Previous log hash (chain)

---

## 9. IMPLEMENTATION STATUS

| Component | Status | Location | Notes |
|-----------|--------|----------|-------|
| HoneypotSpec | ❌ Not implemented | New | Core data structure |
| SafetyBounds by class | ❌ Not implemented | New | 5 classes |
| NetworkIsolationSpec | ❌ Not implemented | New | Mandatory |
| HostIsolationSpec | ❌ Not implemented | New | CLASS_2+ |
| DataControlSpec | ❌ Not implemented | New | Mandatory |
| DeploymentValidator | ❌ Not implemented | New | 8 gates |
| AuthorizationFlow | ❌ Not implemented | New | LawGic + Operator |
| Orchestrator | ❌ Not implemented | New | Deploy/manage/shutdown |
| HealthMonitor | ❌ Not implemented | New | Continuous checks |
| AutoShutdown | ❌ Not implemented | New | 11 triggers |
| DataController | ❌ Not implemented | New | Filters, retention, encryption |
| EvidenceChain | ❌ Not implemented | New | Chain of custody |
| LifecycleManager | ❌ Not implemented | New | 9 states |
| ComplianceMonitor | ❌ Not implemented | New | Continuous |
| AuditTrail | ❌ Not implemented | New | Immutable |

---

## 10. EVIDENCE INDEX

| Evidence | Source | Commit | Verified |
|----------|--------|--------|----------|
| Room 5 Honeypot Deploy | `src/rooms/room5_sit/room_core.cpp:45-180` | `6957962b` | ✅ |
| Room 5 Commander Auth | `src/rooms/room5_sit/room_core.cpp:300-380` | `6957962b` | ✅ |
| Room 5 SIT Escalation | `src/rooms/room5_sit/room_core.cpp:380-450` | `6957962b` | ✅ |
| UnixRelay Room 5 | `src/comms/unix_relay.cpp` | `6957962b` | ✅ |

---

## 11. DECISION REQUEST

**Founder Approval Required** for:

1. ☐ **Honeypot Doctrine** — Controlled deception for intelligence ONLY
2. ☐ **5-Class Classification** — PASSIVE through PURE_DECEPTION with escalating bounds
3. ☐ **Mandatory Network Isolation** — Dedicated VLAN, zero egress, explicit ingress
4. ☐ **Mandatory Host Isolation** — Container/VM/bare metal with capability drops
5. ☐ **Mandatory Data Controls** — PII redaction, credential stripping, retention limits
6. ☐ **8-Gate Pre-Deployment Validation** — Automated, all must pass
7. ☐ **Dual Authorization** — LawGic GL + Operator approval required
8. ☐ **11 Auto-Shutdown Triggers** — Including Operator emergency halt
9. ☐ **Evidence Chain of Custody** — Cryptographic, immutable, sealed
10. ☐ **9-State Lifecycle** — Guards on every transition
11. ☐ **Continuous Compliance** — 30-second isolation checks, real-time PII detection
12. ☐ **Cryptographic Purge Proof** — Verified destruction after retention

---

**Document Complete**: SE_TACTICAL_HONEYPOT_SAFETY_BOUNDARIES.md
**Classification**: FOUNDER EYES ONLY
**Status**: PROPOSED — Awaiting Founder Approval
**Authority**: Founder — Sole Final Architectural Decision-Maker