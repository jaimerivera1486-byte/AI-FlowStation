AI-FlowStation

A Public AI Workstation, Modular Building Ecosystem, and Sovereign Security Platform

AI-FlowStation is an expandable AI ecosystem designed to bring together software development, AI assistance, creative tools, public module building, cybersecurity, automation, and intelligent orchestration.

It is not limited to industrial automation, cybersecurity, or software development. It is intended to be a platform where developers, creators, operators, and everyday users can build, extend, and use their own AI-powered tools.

The ecosystem is built around three major components:

- FlowStation — The modular AI workstation and public development environment.
- Sovereign PEU / FC_FLOW MESH — The privacy enforcement, authorization, and defensive security architecture.
- FlowZtation — The orchestration engine for coordinating AI-assisted workflows and real-world operations.

The objective is to create an ecosystem that people can use, extend, develop for, and contribute to.

---

# MexiFLOW Industrial — Local Development & Demo

MexiFLOW Industrial is the industrial deployment profile of AI-FlowStation, providing a working local development and demonstration environment for industrial automation, process control, and sovereign security operations.

## Quick Start

```bash
# Clone and enter the repository
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation

# Start MexiFLOW Industrial (runs pipeline demo + dashboard)
./start_mexiflow.sh

# Access the dashboard at http://localhost:8080
# Or on your phone via Termux: http://<device-ip>:8080

# Stop when done
./stop_mexiflow.sh
```

### Startup Options

```bash
# Run in foreground (blocks terminal, useful for debugging)
./start_mexiflow.sh --foreground

# Skip pipeline demo, start dashboard only
./start_mexiflow.sh --no-demo

# Custom port (default: 8080)
MEXIFLOW_PORT=3000 ./start_mexiflow.sh

# Custom host binding (default: 0.0.0.0 for LAN access)
MEXIFLOW_HOST=127.0.0.1 ./start_mexiflow.sh
```

### Dashboard Features

The web dashboard at `http://localhost:8080` provides real-time visibility into:

- **Identity** — MexiFLOW Industrial version, platform, security model
- **Pipeline Status** — All 4 phases (Forge, Split, Sort, Integrate) with file counts
- **Mesh Rooms** — 6 sovereign rooms + demo room with lock status, module counts, versions
- **8-Core Engine** — Visual core status (active/idle)
- **Security** — PEU status, workstation lock state, session expiry, audit log count
- **Resources** — Disk usage, CPU load, memory, platform info
- **Recent Audit** — Last 10 security/audit events with timestamps

The dashboard auto-refreshes every 3 seconds and works on mobile browsers.

### Pipeline Demo

The startup script runs a complete 4-phase pipeline on the `mexiflow-demo` room:

1. **LOCK** — Cryptographic logic lock with SHA-256 signature
2. **SPLIT** — AST-based decomposition into 6 modules (functions, classes, constants)
3. **SORT** — Sovereign categorization into core/config/utils directories
4. **INTEGRATE** — Merge, seal, surface generation, mesh wiring

This demonstrates the full FC_FLOW MESH workflow with Sovereign PEU authorization.

### Architecture

```
MexiFLOW Industrial
├── AI-FlowStation (Workstation & Modules)
├── Sovereign PEU (Privacy Enforcement Unit)
│   ├── Undisputed — Sovereign Authority
│   └── FLEX — Subordinate Verification Divisions
├── FC_FLOW MESH (Fuel Command Flow Own-Stack Withholding)
│   ├── CrossBolt — Dual-Witness Integrity
│   ├── Reflex — Sub-5ms Halt Enforcement
│   └── Triage — S0/S3/S5 Witness Paths
└── FlowZtation — AI Orchestration Engine
```

### Development Workflow

```bash
# Run tests
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation
# Python pipeline tests
.venv/bin/python -m pytest src/pipeline/tests/ -v
# C++ tests
cd build && ctest --output-on-failure

# Manual pipeline commands
.venv/bin/python src/pipeline/flow_lock.py lock my-room v1
.venv/bin/python src/pipeline/flow_split.py split my-room
.venv/bin/python src/pipeline/flow_sort.py sort my-room
.venv/bin/python src/pipeline/flow_integrate.py unlock  # Enter PIN: 123456
.venv/bin/python src/pipeline/flow_integrate.py merge my-room
.venv/bin/python src/pipeline/flow_integrate.py seal my-room
.venv/bin/python src/pipeline/flow_integrate.py surface my-room
.venv/bin/python src/pipeline/flow_integrate.py wire my-room

# Check status
.venv/bin/python src/pipeline/lab_status.py
```

### Mobile/Termux Usage

On Android with Termux + Debian PRoot:

1. Install dependencies: `pkg install python git cmake build-essential libssl-dev`
2. Clone repo to `~/FlowStation-CommandCenter/repos/AI-FlowStation`
3. Run `./start_mexiflow.sh`
4. Access dashboard at `http://localhost:8080` (on device) or `http://<phone-ip>:8080` (from network)

The dashboard is responsive and works on phone screens.

### Security Notes

- Workstation requires 6-digit PIN (default demo: `123456`)
- Session expires after 4 hours of inactivity
- All operations audit-logged to `shared/audit.log`
- Sovereign PEU protects LOCK and INTEGRATE phases
- No cloud dependencies — fully local operation
- No credentials or secrets exposed in dashboard

### File Structure

```
AI-FlowStation/
├── start_mexiflow.sh          # Main startup script
├── stop_mexiflow.sh           # Shutdown script
├── src/
│   ├── pipeline/
│   │   ├── mexiflow_dashboard.py   # Web dashboard server
│   │   ├── flow_lock.py            # Phase 1: Logic lock
│   │   ├── flow_split.py           # Phase 2: Module split
│   │   ├── flow_sort.py            # Phase 3: Sovereign sort
│   │   ├── flow_integrate.py       # Phase 4: Integrate + PIN auth
│   │   ├── lab_status.py           # Terminal status display
│   │   └── tests/                  # pytest test suite
│   ├── operator/shell.cpp      # Real PTY terminal with IPC
│   ├── execution/console.cpp   # Pipeline execution console
│   ├── native_ai/              # Native AI desk & providers
│   ├── security/               # Security modules
│   └── ...                     # PEU, FC_FLOW, Triage adapters
├── build/                      # CMake build output
├── forge/                      # Phase 1 workspace
├── splitter/                   # Phase 2 output
├── sorter/                     # Phase 3 output
├── integration/                # Phase 4 output (mesh)
└── shared/                     # Session, PIN, audit logs
```

---

1. The FlowStation Vision

FlowStation is intended to be more than an AI assistant or a conventional IDE.

It is a modular workstation where different capabilities can operate together while remaining independently expandable.

The platform is designed to support:

- Software development and programming.
- AI-assisted engineering and problem solving.
- Terminal and command-center environments.
- Local and external AI model integration.
- Image editing and visual design.
- Music and creative-production tools.
- Custom applications and user-created modules.
- Automation and productivity workflows.
- Cybersecurity and system administration tools.
- Industrial development and operational applications.
- Future modules developed by the public community.

Public Building Ecosystem

One of FlowStation's central objectives is to make AI-assisted development accessible to the public.

Users and developers should be able to:

- Create their own modules.
- Extend existing FlowStation capabilities.
- Develop specialized AI tools.
- Build independent applications and workflows.
- Integrate supported external services.
- Share and contribute modules to the wider ecosystem.

FlowStation is intended to become a foundation for public innovation rather than a closed collection of applications.

The platform provides the workstation. The community builds its capabilities.

2. FlowStation Architecture

FlowStation is designed around a modular structure.

Each module can provide a specialized capability while communicating through defined interfaces and shared platform services.

The intended architecture includes:

- User interface and workspace management.
- Module management and integration.
- AI model orchestration.
- Terminal and development services.
- Authentication and authorization.
- Inter-module communication.
- Workflow execution and monitoring.
- Extensible APIs and developer interfaces.

Modules should not automatically receive unrestricted access to the workstation or other modules. Their permissions should be governed by the applicable security architecture.

---

3. Sovereign PEU — Privacy Enforcement Unit

PEU stands for Privacy Enforcement Unit.

Sovereign PEU is the security and authorization architecture intended to protect the FlowStation ecosystem and its connected systems.

It is designed around sovereign authority, subordinate verification, sector-based security, controlled authorization, and reactive defense.

Its purpose is to establish privacy and security boundaries while coordinating trust and permissions between protected components.

Undisputed — The Sovereign Authority

Undisputed is the single sovereign authority within the PEU architecture.

It is responsible for ultimate authorization and the governing trust decisions of the system.

Its architectural responsibilities include:

- Sovereign authorization.
- Trust and validation decisions.
- Governing access across protected sectors.
- Authorization of sensitive operations.
- Recovery and revalidation authority.
- Maintaining the authority hierarchy.

Undisputed is not a peer division competing with FLEX.

Undisputed is the authority. FLEX operates under that authority.

FLEX — The Operational Security Divisions

FLEX is the subordinate operational security and coordination architecture within Sovereign PEU.

Its purpose is to provide specialized verification, authorization, coordination, and security functions without replacing Undisputed's authority.

The FLEX architecture is intended to support multiple specialized divisions and mechanisms.

Their responsibilities can include:

- Cross-sector verification.
- Dual-lock coordination.
- Authorization and permission-fuel management.
- Heartbeat-based permission renewal.
- Protected communication between sectors.
- Operational monitoring.
- Recovery and revalidation support.
- Coordinated defensive operations.

FLEX is designed as a layered operational mechanism. Its responsibilities can be separated into specialized divisions rather than placing every security responsibility into one overloaded component.

The Authority Relationship

Undisputed → FLEX → Authorized Sectors and Operations

Undisputed establishes authority. FLEX provides subordinate verification and coordination. Protected sectors and modules operate within the permissions granted to them.

Sector-Based Security

The PEU architecture uses sector-based separation to organize responsibilities and security boundaries.

Each sector can have its own responsibilities, validation requirements, and defensive mechanisms.

The intended benefits include:

- Separation of responsibilities.
- Controlled communication.
- Independent validation boundaries.
- Reduced exposure between components.
- Coordinated threat response.
- Recovery without granting unrestricted system access.

Permission Fuel and Heartbeats

Within the architecture, Sector 0 supplies sector fuel.

This represents short-lived permission leases rather than unrestricted or permanent authorization.

Permissions are renewed through heartbeat mechanisms. If authorization cannot be renewed, the affected operation should no longer be treated as authorized.

This approach is intended to limit the lifetime of access and reduce the risks associated with stale permissions.

---

4. FC_FLOW MESH — Fuel Command Flow Own-Stack Withholding

FC_FLOW stands for Fuel Command Flow Own-Stack Withholding.

FC_FLOW MESH is a core technology of the Sovereign PEU ecosystem.

It represents the coordinated security architecture connecting authorization, sector operations, verification, permission fuel, and defensive response.

Rather than relying on a single authentication check, the architecture is designed around multiple coordinated security mechanisms.

Its intended capabilities include:

- Sovereign authorization through Undisputed.
- Subordinate operational verification through FLEX.
- Sector-based security boundaries.
- Dual-lock mechanisms.
- Heartbeat-renewed permission leases.
- Controlled inter-sector communication.
- Reactive defensive monitoring.
- Threat escalation and response coordination.
- Recovery and revalidation.

What FC_FLOW MESH Means

The FC_FLOW architecture is designed around controlled command and permission flow.

Fuel represents short-lived operational authorization. Command and verification mechanisms govern how that authorization is granted, renewed, and used. Own-stack withholding represents the restriction of unauthorized access to protected operational resources.

FC_FLOW MESH is intended to provide a security layer that can extend beyond FlowStation into other compatible applications and systems.

Why FC_FLOW MESH Matters

A modular ecosystem creates a challenge: independent tools and services must communicate without automatically trusting one another.

FC_FLOW MESH is intended to address that challenge by establishing controlled authorization and verification between protected components.

The objective is to make security part of the architecture rather than an afterthought added to individual applications.

---

5. Buzzkill — Reactive Custom SIGKILL Enforcement

Buzzkill is a reactive enforcement concept within the Sovereign PEU defensive architecture.

It is intended to provide a custom, policy-controlled SIGKILL-style response to verified threats and unauthorized activity.

Rather than acting as an indiscriminate process killer, Buzzkill is designed to work within a broader authorization and threat-response framework.

Intended Enforcement Capabilities

Depending on the authorized response policy, Buzzkill can support actions such as:

- Targeted process termination.
- Process containment.
- Revocation of permissions.
- Network access restriction.
- Socket closure.
- Capability restriction.
- Escalation to higher-level defensive mechanisms.
- Reporting and recording enforcement actions.

Reactive Defense

Buzzkill belongs within a coordinated defensive response architecture.

A potential response sequence is:

1. A security event is detected.
2. The event is evaluated against authorization and threat policy.
3. The appropriate response level is selected.
4. An authorized enforcement action is initiated.
5. The action and its result are recorded.
6. Higher-level review or escalation occurs when necessary.

The objective is controlled enforcement, not uncontrolled termination.

Buzzkill is intended to be marketed as a reactive custom SIGKILL-style enforcement system, with actual supported actions documented according to implementation and testing status.

---

6. FlowZtation — The AI Orchestration Engine

FlowZtation is the orchestration engine envisioned for coordinating AI-assisted workflows and operational processes.

It extends FlowStation beyond the workstation and provides a path toward specialized automation and real-world system integration.

Potential application areas include:

- Industrial development.
- Robotics and machine integration.
- PLC and operational technology workflows.
- Software and system operations.
- Multi-stage AI-assisted processes.
- Specialized automation.
- Future domain-specific orchestration modules.

Human-Controlled Orchestration

The intended operational pipeline is:

Operator → FlowZtation → Local AI → Validation → Governance → Authorized Execution

AI can analyze, recommend, prepare, and coordinate actions.

The authorization and execution layers determine whether an action is permitted.

AI assists. The operator commands.

FlowZtation is not intended to make industrial automation the limit of the ecosystem. Industrial orchestration is one major application of a broader architecture.

---

7. The Unified Ecosystem

The major components have different responsibilities but are designed to work together.

Component| Primary responsibility
FlowStation| Workstation, development, modules, and user experience
Sovereign PEU| Privacy enforcement and authorization architecture
Undisputed| Sovereign authority
FLEX divisions| Subordinate verification and coordination
FC_FLOW MESH| Connected security and permission architecture
Buzzkill| Reactive custom SIGKILL-style enforcement
FlowZtation| AI-assisted workflow and operational orchestration

The intended relationship is:

Public Developers and Users → FlowStation → Modules and AI Services → Sovereign PEU / FC_FLOW MESH → Authorized Workflows and Execution

Not every module requires industrial orchestration. Not every workflow requires the same security permissions. The architecture is intended to apply controls appropriate to the module and its risk.

---

8. Public Development and Community Participation

FlowStation is intended to encourage public development and experimentation.

The long-term vision includes an ecosystem where developers can build, share, and improve modules for different needs.

Potential community contributions include:

- IDE extensions.
- AI assistants.
- Developer utilities.
- Creative applications.
- Image and media tools.
- Automation modules.
- Security tools.
- Industrial integrations.
- Custom user workflows.

The project aims to make AI-assisted development and useful tools more accessible.

Security and module permissions remain important considerations. Publicly contributed code should be reviewed and should not automatically receive privileged access to protected services.

---

9. Design Principles

AI-FlowStation is guided by the following principles:

1. Public building: Make it possible for users and developers to create new capabilities.
2. Modularity: Keep components expandable and independently maintainable.
3. Sovereign authority: Undisputed remains the ultimate authority in the PEU model.
4. Layered security: FLEX provides subordinate verification and coordination.
5. Reactive defense: Security events should be handled through defined policies and response levels.
6. Controlled execution: AI should not independently acquire authority to execute consequential actions.
7. Interoperability: Modules should communicate through defined interfaces.
8. Transparency: Clearly distinguish implemented capabilities from planned architecture.
9. Extensibility: The ecosystem should be able to grow beyond its original applications.

---

10. Development Status

AI-FlowStation is an evolving project.

Its architectural vision includes multiple components, divisions, and capabilities that are being developed and integrated progressively.

The presence of a component in this README does not automatically mean that it is fully implemented, production-ready, or independently validated.

The repository should distinguish:

- Implemented: Present in the source and verified.
- In development: Partially implemented or undergoing integration.
- Planned: Part of the architecture or future roadmap.
- Experimental: Available for testing but not considered production-ready.

Build instructions, supported platforms, dependencies, and test results should be documented against the actual repository state.

---

11. Security and Responsible Use

AI-FlowStation and Sovereign PEU are intended for authorized development, system protection, and controlled automation.

Security mechanisms should operate only within systems and environments where the operator has appropriate authorization.

Particular care should be taken with:

- Process termination.
- Network restrictions.
- Privileged operations.
- Industrial equipment.
- Robotics and PLC integration.
- Cross-sector authorization.
- Automated execution.

Industrial and safety-critical deployments require appropriate engineering validation, independent safety controls, and human oversight.

The architecture described here should not be interpreted as a certification or a guarantee of security.

---

12. Long-Term Direction

The long-term objective is to build an expandable ecosystem in which AI-assisted development, public creativity, privacy enforcement, security, and operational orchestration can coexist.

- FlowStation provides the environment.
- Sovereign PEU establishes the privacy enforcement and authorization model.
- FC_FLOW MESH connects the security architecture.
- Undisputed governs.
- FLEX verifies and coordinates.
- Buzzkill provides reactive enforcement.
- FlowZtation coordinates AI-assisted operations.

Together, they form the foundation for a broader AI ecosystem that can grow into applications and industries beyond its original development environment.

---

Project Philosophy

One workstation. Public building. Sovereign security. Expandable intelligence. Operator control.

AI-FlowStation is not intended to be just another AI application.

It is intended to become a platform people can build with, build on, and build for.