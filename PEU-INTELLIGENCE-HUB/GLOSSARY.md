# GLOSSARY.md

## Terminology Reference

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Date**: 2026-12-08  

---

## Core Terminology

| Term | Definition |
|------|------------|
| **AI-FlowStation** | The development orchestration, workflow automation, and coordination layer. Does not hold enforcement authority. |
| **Sovereign PEU** | The sovereign security and enforcement foundation. Retains final authority over all enforcement decisions. |
| **PEU** | Processing & Enforcement Unit — the sovereign security foundation. |
| **FlowStation** | The orchestration layer (AI-FlowStation). Submits requests; PEU decides. |
| **LawGic** | The sole Green Light authority (Room 2 / Sector 2). Validates 3FA, issues warrants and Green Lights. |
| **Unix Relay** | The secure communication backbone. Authenticated, encrypted Unix domain socket messaging. |
| **ERM** | Evidence & Ruling Manager. Evidence collection, scoring, warrant management, provenance. |
| **Buzzkill** | The enforcement executor. Zero-tolerance execution upon valid Green Light + Warrant. |
| **Censor** | Content filter and policy enforcement layer. |
| **Reflex** | Adaptive response and learning subsystem (in development). |
| **Tecuani** | Independence coordinator. Ensures PEU local operation survives FlowStation disconnect. |
| **CAH** | Coordinated Arbitration Hub. Multi-party arbitration and consensus. |
| **TokenEngine** | HMAC-SHA256 token engine. 3FA token minting (TOTP, Undisputed, Flex). |
| **FuelFlow** | Rate limiting and resource quota management. |
| **PredatorGate** | External threat gate. HMAC verification + replay protection. |
| **ScrambleBoot** | Hardware-bound boot process. MDM detection, force recovery, rotation. |
| **UndisputedCoin** | 6-component HMAC token. Decoy layer, tick salt 0.27s. |
| **CrossBolt** | Core cryptographic primitive. |
| **RAMWiper** | Secure memory clearing. |
| **Unix Relay** | Authenticated, encrypted Unix domain socket communication. |
| **Green Light (GL)** | Authorization token issued by LawGic. Required for Buzzkill execution. |
| **Warrant** | Authorization document issued by LawGic after 3FA validation. |
| **3FA** | Three-Factor Authentication: TOTP + Undisputed Coin + Flex Token. All three required. |
| **TOTP** | Time-based One-Time Password. First factor of 3FA. |
| **Undisputed Coin** | 6-component HMAC token. Second factor of 3FA. |
| **Flex Token** | Flexible token format. Third factor of 3FA. |
| **Green Light Trigger** | Component that receives Green Light and triggers Buzzkill. |
| **ERM Bridge** | Bridge between ERM and LawGic for evidence/warrant flow. |
| **Judge Bridge** | Bridge between LawGic and FlowStation for authorization flow. |
| **Unix Relay** | Secure socket communication layer (abstract namespace, priority dispatch). |
| **War Mode** | Elevated threat state. Auto-warrant at score ≥75. |
| **Room Fall** | Room offline detection. Court points, escalation L2→L5. |
| **Court Points** | Threat scoring system. L1-L5 escalation levels. |
| **Escalation L2/L3/L4/L5** | Escalation levels. L2=Challenge, L3=Engage, L4=Green Light, L5=Warrant. |
| **Lateral Mover** | Threat moving across rooms. Detected by invalid FlexToken. |
| **TuRF** | Tactical Unilateral Response Force. Port states: INN, AVP_OUT, AVP_IN. |
| **INN** | Immovable anchor port — cannot be changed. |
| **AVP_OUT** | Outward-facing port — self-destruct capable. |
| **AVP_IN** | Internal relay port — never leaves, protects core. |
| **Zero Tolerance** | Buzzkill self-defense mode. No warrant required for self-defense. |
| **SIT Escalation** | Buzzkill escalation after 3 zaps to same target. |
| **ZAP** | Buzzkill execution action. Modes: ZAP, HARD, NUKE. |
| **HKDF-SHA256** | HMAC-based Key Derivation Function. Used for key derivation. |
| **HMAC-SHA256** | Keyed-Hash Message Authentication Code with SHA-256. |
| **AEAD** | Authenticated Encryption with Associated Data. |
| **ChaCha20-Poly1305** | Authenticated encryption cipher. |
| **Nonce Store** | Atomic, persistent replay protection. |
| **Per-Core epoll** | Scalable event loop per CPU core. |
| **Abstract Namespace Sockets** | Linux abstract Unix sockets (no filesystem inode). |
| **Priority Dispatch** | Socket priority: Room 0 > Room 3 > standard. |
| **8CV** | 8-Corner Validation. 6 rooms × 300 units = 1800 total. |
| **EnergyBank** | Energy/fuel accounting. |
| **Stabilizer** | System stabilization component. |
| **FCFlowCore** | Figure-8 topology core. |
| **Predator** | Threat detection component. |
| **EnergyBank** | Energy/fuel accounting. |
| **Stabilizer** | System stabilization. |
| **FCFlowCore** | Figure-8 topology core. |
| **Predator** | Threat detection. |
| **LawGic** | The Judge. Room 2. Sole Green Light authority. |
| **Room 0** | Apex / Sovereign Fuel / SOC. Boot coordination, port management. |
| **Room 1** | 3FA Cert Gate / CypheReign Trigger. 3FA collection. |
| **Room 2** | LawGic / 16_LawGic / Judge. Sole Green Light authority. |
| **Room 3** | Retribution Force. First responder, warrant execution. |
| **Room 4** | AiZone / Interceptor / Threat Locator. |
| **Room 5** | SIT / Doom Squad / Special Ops. |
| **Room 0 Port States** | INN (immovable), AVP_OUT (self-destruct), AVP_IN (internal). |
| **Green Light (GL)** | Authorization token issued by LawGic. Required for Buzzkill. |
| **Warrant** | Authorization document from LawGic after 3FA validation. |
| **3FA** | Three-Factor Authentication: TOTP + Undisputed Coin + Flex Token. |
| **TOTP** | Time-based One-Time Password. First factor. |
| **Undisputed Coin** | 6-component HMAC token. Second factor of 3FA. |
| **Flex Token** | Flexible token format. Third factor of 3FA. |
| **Green Light Trigger** | Receives GL, triggers Buzzkill execution. |
| **ERM Bridge** | Evidence/warrant bridge between ERM and LawGic. |
| **Judge Bridge** | Authorization flow bridge between LawGic and FlowStation. |
| **Unix Relay** | Secure socket communication (abstract ns, priority dispatch). |
| **War Mode** | Elevated threat state. Auto-warrant at score ≥75. |
| **Room Fall** | Room offline detection. Court points, escalation L2→L5. |
| **Court Points** | Threat scoring. L1-L5 escalation levels. |
| **Escalation L2/L3/L4/L5** | L2=Challenge, L3=Engage, L4=Green Light, L5=Warrant. |
| **Lateral Mover** | Cross-room threat. Detected by invalid FlexToken. |
| **TuRF** | Tactical Unilateral Response Force. Port states: INN, AVP_OUT, AVP_IN. |
| **INN** | Immovable anchor port. Cannot be changed. |
| **AVP_OUT** | Outward-facing port. Self-destruct capable. |
| **AVP_IN** | Internal relay port. Never leaves, protects core. |
| **Zero Tolerance** | Buzzkill self-defense. No warrant required for self-defense. |
| **SIT Escalation** | Buzzkill escalation after 3 zaps to same target. |
| **ZAP** | Buzzkill execution. Modes: ZAP, HARD, NUKE. |
| **HKDF-SHA256** | HMAC-based Key Derivation Function (SHA-256). |
| **HMAC-SHA256** | Keyed-Hash Message Authentication Code with SHA-256. |
| **AEAD** | Authenticated Encryption with Associated Data. |
| **ChaCha20-Poly1305** | Authenticated encryption cipher. |
| **Nonce Store** | Atomic, persistent replay protection. |
| **Per-Core epoll** | Scalable event loop per CPU core. |
| **Abstract Namespace Sockets** | Linux abstract Unix sockets (no filesystem inode). |
| **Priority Dispatch** | Socket priority: Room 0 > Room 3 > standard. |
| **8CV** | 8-Corner Validation. 6 rooms × 300 units = 1800 total. |
| **EnergyBank** | Energy/fuel accounting. |
| **Stabilizer** | System stabilization. |
| **FCFlowCore** | Figure-8 topology core. |
| **Predator** | Threat detection component. |
| **LawGic** | The Judge. Room 2. Sole Green Light authority. |
| **Room 0** | Apex / Sovereign Fuel / SOC. Boot coordination, port management. |
| **Room 1** | 3FA Cert Gate / CypheReign Trigger. 3FA collection. |
| **Room 2** | LawGic / 16_LawGic / Judge. Sole Green Light authority. |
| **Room 3** | Retribution Force. First responder, warrant execution. |
| **Room 4** | AiZone / Interceptor / Threat Locator. |
| **Room 5** | SIT / Doom Squad / Special Ops. |
| **Room 0 Port States** | INN (immovable), AVP_OUT (self-destruct), AVP_IN (internal). |
| **Green Light (GL)** | Authorization token from LawGic. Required for Buzzkill. |
| **Warrant** | Authorization document from LawGic after 3FA validation. |
| **3FA** | Three-Factor Auth: TOTP + Undisputed Coin + Flex Token. |
| **TOTP** | Time-based One-Time Password. First factor. |
| **Undisputed Coin** | 6-component HMAC token. Second factor of 3FA. |
| **Flex Token** | Flexible token format. Third factor of 3FA. |
| **Green Light Trigger** | Receives GL, triggers Buzzkill. |
| **ERM Bridge** | Evidence/warrant bridge between ERM and LawGic. |
| **Judge Bridge** | Authorization flow bridge between LawGic and FlowStation. |
| **Unix Relay** | Secure socket communication (abstract ns, priority dispatch). |
| **War Mode** | Elevated threat state. Auto-warrant at score ≥75. |
| **Room Fall** | Room offline detection. Court points, escalation L2→L5. |
| **Court Points** | Threat scoring. L1-L5 escalation levels. |
| **Escalation L2/L3/L4/L5** | L2=Challenge, L3=Engage, L4=Green Light, L5=Warrant. |
| **Lateral Mover** | Cross-room threat. Detected by invalid FlexToken. |
| **TuRF** | Tactical Unilateral Response Force. Ports: INN, AVP_OUT, AVP_IN. |
| **INN** | Immovable anchor port. Cannot be changed. |
| **AVP_OUT** | Outward-facing port. Self-destruct capable. |
| **AVP_IN** | Internal relay port. Never leaves, protects core. |
| **Zero Tolerance** | Buzzkill self-defense. No warrant required. |
| **SIT Escalation** | Buzzkill escalation after 3 zaps to same target. |
| **ZAP** | Buzzkill execution. Modes: ZAP, HARD, NUKE. |
| **HKDF-SHA256** | HMAC-based Key Derivation Function (SHA-256). |
| **HMAC-SHA256** | Keyed-Hash Message Authentication Code with SHA-256. |
| **AEAD** | Authenticated Encryption with Associated Data. |
| **ChaCha20-Poly1305** | Authenticated encryption cipher. |
| **Nonce Store** | Atomic, persistent replay protection. |
| **Per-Core epoll** | Scalable event loop per CPU core. |
| **Abstract Namespace Sockets** | Linux abstract Unix sockets (no filesystem inode). |
| **Priority Dispatch** | Socket priority: Room 0 > Room 3 > standard. |
| **8CV** | 8-Corner Validation. 6 rooms × 300 units = 1800 total. |
| **EnergyBank** | Energy/fuel accounting. |
| **Stabilizer** | System stabilization. |
| **FCFlowCore** | Figure-8 topology core. |
| **Predator** | Threat detection. |

---

## Acronyms

| Acronym | Expansion |
|---------|-----------|
| PEU | Processing & Enforcement Unit |
| AI-FS | AI-FlowStation |
| GL | Green Light |
| 3FA | Three-Factor Authentication |
| TOTP | Time-based One-Time Password |
| ERM | Evidence & Ruling Manager |
| CAH | Coordinated Arbitration Hub |
| SIT | Special Intelligence Team / Doom Squad |
| SOC | Security Operations Center |
| MDM | Mobile Device Management |
| HMAC | Hash-based Message Authentication Code |
| AEAD | Authenticated Encryption with Associated Data |
| HKDF | HMAC-based Key Derivation Function |
| AEAD | Authenticated Encryption with Associated Data |
| TTL | Time To Live |
| PID | Process ID |
| UID | User ID |
| FS | File System / FlowStation |
| PEU | Processing & Enforcement Unit |
| GL | Green Light |
| 3FA | Three-Factor Authentication |
| TOTP | Time-based One-Time Password |
| ERM | Evidence & Ruling Manager |
| CAH | Coordinated Arbitration Hub |
| SIT | Special Intelligence Team / Doom Squad |
| SOC | Security Operations Center |
| MDM | Mobile Device Management |
| HMAC | Hash-based Message Authentication Code |
| AEAD | Authenticated Encryption with Associated Data |
| HKDF | HMAC-based Key Derivation Function |

---

## Verification Status Categories

| Category | Definition |
|----------|------------|
| **VERIFIED** | Supported by reproducible evidence (test pass, source inspection, diff) |
| **PARTIALLY VERIFIED** | Some required behavior demonstrated, gaps remain |
| **IDENTIFIED — NOT YET RESOLVED** | Known issue, fix not yet implemented |
| **PROPOSED — NOT IMPLEMENTED** | Design exists, not in code |
| **FOUNDER AUTHORIZATION REQUIRED** | Requires explicit Founder approval |
| **UNKNOWN — INSUFFICIENT EVIDENCE** | Cannot determine from available evidence |

---

## Severity Classifications

| Severity | Definition |
|----------|------------|
| **P0** | Critical architectural or security exposure. Blocks production. |
| **P1** | High-priority security or functional deficiency. |
| **P2** | Important incomplete verification or engineering weakness. |

---

**Glossary Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline