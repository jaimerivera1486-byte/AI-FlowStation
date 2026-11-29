# MexiFLOW Industrial — Domain Model, Entity Relationships, and Data Dictionary
**Work Package 2 Deliverable**
**Mission 001 — Foundation Forge**

---

## 1. Design Principles

1. **Industrial Reality First** — Entities map to real industrial concepts (ISA-95, ISO 14224)
2. **Minimal Viable Ontology** — Start with core entities; extend only when proven necessary
3. **Explicit Identity** — Every entity has a stable, globally unique identifier (ULID)
4. **Temporal Integrity** — All entities carry creation/modification timestamps; state changes are events
5. **Data Ownership** — Each entity belongs to a Facility; multi-tenancy via Facility isolation
6. **Validation at Boundaries** — Ingestion validates; domain logic assumes valid data
7. **Audit by Default** — Every state transition produces an audit record

---

## 2. Core Entity Definitions

### 2.1 Industrial Organization Hierarchy

```
Organization (1)
  └── Facility (N)          — Physical site (plant, refinery, factory)
        └── Sector (N)      — Logical grouping (process area, utility, packaging)
              └── ProductionLine (N)  — Sequential process flow
                    └── OperationalZone (N)  — Control boundary (safety, environmental)
```

#### Organization
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | Global identifier |
| code | str(32) | unique, not null | Human-readable code (e.g., "MXF") |
| name | str(128) | not null | Display name |
| legal_name | str(256) | | Legal entity name |
| country | str(2) | ISO 3166-1 alpha-2 | Country code |
| timezone | str(64) | IANA tz database | Default timezone for facilities |
| created_at | datetime(UTC) | not null | Creation timestamp |
| updated_at | datetime(UTC) | not null | Last modification |
| is_active | bool | default true | Soft delete flag |

#### Facility
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | Global identifier |
| organization_id | ULID | FK → Organization, not null | Owning organization |
| code | str(32) | unique per org, not null | Site code (e.g., "PLANTA-01") |
| name | str(128) | not null | Display name |
| facility_type | str(32) | enum: plant, refinery, factory, warehouse, depot, other | Classification |
| address | str(512) | | Physical address |
| latitude | float | WGS84 | GPS latitude |
| longitude | float | WGS84 | GPS longitude |
| timezone | str(64) | IANA tz database | Override organization timezone |
| status | str(16) | enum: planned, construction, commissioning, operational, maintenance, decommissioned | Lifecycle state |
| created_at | datetime(UTC) | not null | |
| updated_at | datetime(UTC) | not null | |
| is_active | bool | default true | |

#### Sector
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| facility_id | ULID | FK → Facility, not null | |
| parent_sector_id | ULID | FK → Sector, nullable | Hierarchical sectors |
| code | str(32) | unique per facility, not null | e.g., "PROCESS-AREA-1" |
| name | str(128) | not null | |
| sector_type | str(32) | enum: process, utility, packaging, storage, maintenance, safety, environmental, other | |
| description | str(1024) | | |
| created_at | datetime(UTC) | not null | |
| updated_at | datetime(UTC) | not null | |
| is_active | bool | default true | |

#### ProductionLine
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| sector_id | ULID | FK → Sector, not null | |
| code | str(32) | unique per sector, not null | e.g., "LINE-01" |
| name | str(128) | not null | |
| product_codes | JSON array | | Product codes produced on this line |
| design_capacity | float | | Design throughput (units/hour) |
| design_capacity_unit | str(16) | | e.g., "units/h", "kg/h", "L/h" |
| created_at | datetime(UTC) | not null | |
| updated_at | datetime(UTC) | not null | |
| is_active | bool | default true | |

#### OperationalZone
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| production_line_id | ULID | FK → ProductionLine, nullable | |
| sector_id | ULID | FK → Sector, not null | Direct sector assignment |
| code | str(32) | unique per sector/line, not null | e.g., "ZONE-PUMP-01" |
| name | str(128) | not null | |
| zone_type | str(32) | enum: control, safety, environmental, hazardous, clean, other | |
| safety_class | str(16) | enum: SIL0, SIL1, SIL2, SIL3, SIL4 | IEC 61508 |
| created_at | datetime(UTC) | not null | |
| updated_at | datetime(UTC) | not null | |
| is_active | bool | default true | |

---

### 2.2 Industrial Assets

```
Asset (1)
  ├── Equipment (N)           — Physical equipment (pump, motor, valve, tank)
  │     ├── Sensor (N)        — Measurement points
  │     ├── Controller (N)    — PLC, DCS, RTU, edge gateway
  │     └── CommEndpoint (N)  — Network addresses, protocols
  └── AssetRelationship (N)   — Parent/child, feeds, controls, monitors
```

#### Asset (Abstract Base — never instantiated directly)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| facility_id | ULID | FK → Facility, not null | |
| sector_id | ULID | FK → Sector, nullable | |
| operational_zone_id | ULID | FK → OperationalZone, nullable | |
| asset_type | str(32) | enum: equipment, sensor, controller, comm_endpoint, instrument, other | Discriminator |
| code | str(64) | unique per facility, not null | Tag number (e.g., "P-101", "TT-205") |
| name | str(128) | not null | Descriptive name |
| manufacturer | str(128) | | |
| model | str(128) | | |
| serial_number | str(128) | | |
| installation_date | date | | |
| commissioning_date | date | | |
| warranty_expiry | date | | |
| status | str(16) | enum: planned, installed, commissioning, operational, standby, maintenance, faulty, decommissioned | |
| criticality | str(16) | enum: A, B, C, D | ISO 14224 criticality class |
| documentation_refs | JSON array | | Links to manuals, drawings, certs |
| created_at | datetime(UTC) | not null | |
| updated_at | datetime(UTC) | not null | |
| created_by | ULID | FK → Operator | |
| updated_by | ULID | FK → Operator | |

#### Equipment (extends Asset)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| equipment_type | str(32) | enum: pump, motor, compressor, turbine, valve, tank, vessel, heat_exchanger, filter, conveyor, robot, other | |
| driven_by | ULID | FK → Equipment (self), nullable | Motor driving this equipment |
| drives | ULID | FK → Equipment (self), nullable | Equipment driven by this |
| process_function | str(64) | | e.g., "charge_pump", "cooling_water_circulation" |
| design_pressure | float | | Design pressure (barg) |
| design_temperature | float | | Design temperature (°C) |
| design_flow | float | | Design flow rate |
| design_flow_unit | str(16) | | |
| material | str(64) | | Construction material |
| p_and_id_ref | str(64) | | P&ID drawing reference |

#### Sensor (extends Asset)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| sensor_type | str(32) | enum: temperature, pressure, flow, level, vibration, current, voltage, speed, torque, position, analytical, other | |
| measurement_variable | str(32) | | e.g., "bearing_temperature", "discharge_pressure" |
| unit | str(16) | not null | Engineering unit (SI preferred) |
| range_min | float | | Instrument range minimum |
| range_max | float | | Instrument range maximum |
| accuracy_class | str(16) | | e.g., "±0.5% FS", "Class 0.2" |
| sample_rate_hz | float | | Sampling frequency |
| deadband | float | | Alarm deadband |
| alarm_limits | JSON | | {HH, H, L, LL} with values and enable flags |
| signal_type | str(16) | enum: 4-20mA, 0-10V, HART, Profibus, Foundation_Fieldbus, Modbus, OPC_UA, MQTT, wireless, other | |
| controller_id | ULID | FK → Controller, nullable | Associated controller |

#### Controller (extends Asset)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| controller_type | str(32) | enum: PLC, DCS, RTU, PAC, Edge_Gateway, Safety_PLC, other | |
| vendor | str(64) | | e.g., "Siemens", "Rockwell", "Schneider", "Emerson", "Honeywell" |
| firmware_version | str(32) | | |
| program_name | str(128) | | Logic program name |
| program_version | str(32) | | |
| scan_time_ms | int | | Cycle time |
| redundancy_mode | str(16) | enum: none, hot_standby, warm_standby, cold_standby | |
| safety_certified | bool | default false | IEC 61511 / ISA 84 |
| ip_address | str(45) | | Primary management IP |
| backup_ip | str(45) | | Redundant IP |

#### CommEndpoint (extends Asset)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| protocol | str(32) | enum: OPC_UA, MQTT, Modbus_TCP, Modbus_RTU, Ethernet_IP, Profinet, HART, WirelessHART, ISA100, other | |
| endpoint_url | str(256) | | Connection string / URL |
| port | int | | Port number |
| authentication | JSON | | Auth config (certs, tokens, user/pass - encrypted at rest) |
| polling_interval_ms | int | | For client-side polling |
| timeout_ms | int | | Connection timeout |
| retry_policy | JSON | | Retry configuration |

#### AssetRelationship
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| source_asset_id | ULID | FK → Asset, not null | |
| target_asset_id | ULID | FK → Asset, not null | |
| relationship_type | str(32) | enum: parent_child, feeds, controls, monitors, powers, communicates_with, redundancy_pair, safety_instrumented_function | |
| description | str(512) | | |
| is_active | bool | default true | |
| created_at | datetime(UTC) | not null | |
| metadata | JSON | | Additional context (e.g., {"flow_direction": "forward"}) |

---

### 2.3 Operational Information

#### TelemetryPoint (Logical measurement definition)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| asset_id | ULID | FK → Asset (Sensor), not null | The sensor defining this point |
| name | str(128) | not null | Logical name (e.g., "P-101 Bearing Temp DE") |
| description | str(512) | | |
| unit | str(16) | not null | Engineering unit |
| data_type | str(16) | enum: float, int, bool, string, enum | |
| sample_rate_hz | float | | Expected sampling rate |
| deadband | float | | Compression deadband |
| is_historized | bool | default true | Store in historian |
| retention_days | int | default 365 | Historian retention |
| created_at | datetime(UTC) | not null | |
| updated_at | datetime(UTC) | not null | |

#### Measurement (Raw ingested value — high volume, append-only)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| telemetry_point_id | ULID | FK → TelemetryPoint, not null | |
| asset_id | ULID | FK → Asset (Sensor), not null | Denormalized for queries |
| value | float | not null | Numeric value (string values stored as JSON in metadata) |
| quality | str(16) | not null, enum: GOOD, UNCERTAIN, BAD, SUBSTITUTED | OPC UA quality |
| quality_substatus | str(32) | | e.g., "SensorFailure", "CommError", "OutOfRange" |
| timestamp | datetime(UTC) | not null, index | Source timestamp |
| received_at | datetime(UTC) | not null, index | Ingestion timestamp |
| source_id | ULID | FK → CommEndpoint/Controller, not null | Data source |
| metadata | JSON | | Raw protocol data, conversion factors, etc. |

**Partitioning**: By month on `timestamp`. **Retention**: Configurable per telemetry point.

#### Event (Detected condition — derived from measurements)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| asset_id | ULID | FK → Asset, not null | |
| sector_id | ULID | FK → Sector, not null | Denormalized |
| facility_id | ULID | FK → Facility, not null | Denormalized |
| event_type | str(32) | not null, enum: threshold_exceeded, rate_of_change, bad_quality, comm_lost, state_change, custom | |
| severity | str(16) | not null, enum: INFO, LOW, MEDIUM, HIGH, CRITICAL | ISA 18.2 |
| priority | int | 1-1000 | Operator display priority |
| message | str(512) | not null | Human-readable description |
| source_measurement_ids | JSON array | ULIDs of triggering measurements | |
| threshold_config | JSON | | Config that triggered (threshold, deadband, etc.) |
| state | str(16) | not null, enum: ACTIVE, ACKNOWLEDGED, SHELVED, CLEARED, SUPPRESSED | |
| first_occurrence | datetime(UTC) | not null | |
| last_occurrence | datetime(UTC) | not null | |
| cleared_at | datetime(UTC) | nullable | |
| acknowledged_at | datetime(UTC) | nullable | |
| acknowledged_by | ULID | FK → Operator, nullable | |
| shelved_until | datetime(UTC) | nullable | |
| shelved_by | ULID | FK → Operator, nullable | |
| count | int | default 1 | Occurrence count (for duplicate handling) |
| created_at | datetime(UTC) | not null | |

#### Alarm (Specialized event requiring operator response)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | Inherits all Event fields |
| alarm_class | str(16) | enum: process, equipment, safety, environmental, security, quality | |
| alarm_group | str(32) | | Logical grouping (e.g., "Pump_Protection") |
| requires_ack | bool | default true | |
| auto_clear | bool | default false | Clear when condition normalizes |
| escalation_policy | str(64) | | Reference to escalation config |
| shelve_allowed | bool | default true | |

#### Incident (Correlated alarm/event cluster requiring investigation)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| facility_id | ULID | FK → Facility, not null | |
| title | str(256) | not null | Brief summary |
| description | str(4096) | | Detailed description |
| severity | str(16) | not null, enum: MINOR, MODERATE, MAJOR, CRITICAL | |
| status | str(16) | not null, enum: OPEN, INVESTIGATING, CONTAINED, RESOLVED, CLOSED | |
| category | str(32) | enum: equipment_failure, process_upset, safety_event, environmental, quality, security, maintenance, other | |
| root_cause | str(2048) | | Determined after investigation |
| corrective_action | str(2048) | | Actions taken |
| preventive_action | str(2048) | | Actions to prevent recurrence |
| related_event_ids | JSON array | ULIDs of Events/Alarms | |
| related_asset_ids | JSON array | ULIDs of Assets | |
| detected_at | datetime(UTC) | not null | First event timestamp |
| acknowledged_at | datetime(UTC) | nullable | |
| acknowledged_by | ULID | FK → Operator, nullable | |
| contained_at | datetime(UTC) | nullable | |
| resolved_at | datetime(UTC) | nullable | |
| closed_at | datetime(UTC) | nullable | |
| closed_by | ULID | FK → Operator, nullable | |
| created_at | datetime(UTC) | not null | |
| updated_at | datetime(UTC) | not null | |

#### OperationalState (Asset/Equipment state machine)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| asset_id | ULID | FK → Asset (Equipment), not null | |
| state | str(32) | not null, enum: STOPPED, STARTING, RUNNING, STOPPING, STANDBY, MAINTENANCE, FAULT, TRIPPED, UNKNOWN | |
| substate | str(64) | | Vendor-specific sub-state |
| reason | str(256) | | Reason for state |
| operator_id | ULID | FK → Operator, nullable | Who initiated |
| started_at | datetime(UTC) | not null | State entry time |
| ended_at | datetime(UTC) | nullable | State exit time |
| is_current | bool | default true, index | Only one current per asset |

#### MaintenanceRecord
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| asset_id | ULID | FK → Asset, not null | |
| work_order_id | str(64) | | CMMS work order reference |
| maintenance_type | str(16) | enum: preventive, predictive, corrective, emergency, modification | |
| description | str(2048) | | Work performed |
| findings | str(2048) | | Observations |
| parts_replaced | JSON array | | Part numbers, quantities |
| labor_hours | float | | |
| cost | float | | |
| performed_by | ULID | FK → Operator, nullable | |
| contractor | str(128) | | External contractor |
| started_at | datetime(UTC) | not null | |
| completed_at | datetime(UTC) | nullable | |
| next_due_at | datetime(UTC) | nullable | Next scheduled |
| created_at | datetime(UTC) | not null | |

#### ProcessCondition (Snapshot of process context)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| production_line_id | ULID | FK → ProductionLine, not null | |
| name | str(128) | not null | e.g., "Normal Operation", "Grade Change", "Startup" |
| description | str(1024) | | |
| expected_ranges | JSON | | {telemetry_point_id: {min, max, target}} |
| is_active | bool | | Currently matching |
| detected_at | datetime(UTC) | not null | |
| ended_at | datetime(UTC) | nullable | |

---

### 2.4 Intelligence Layer

#### AIAgentRole
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| role_code | str(32) | unique, not null | e.g., "INDUSTRIAL_ANALYST" |
| name | str(128) | not null | |
| description | str(1024) | | Responsibilities |
| system_prompt | str(4096) | | Role-specific system prompt |
| capabilities | JSON array | | List of capability codes |
| required_evidence_types | JSON array | | Evidence types this role must reference |
| model_preferences | JSON | | Temperature, max_tokens, preferred providers |
| is_active | bool | default true | |

**Predefined Roles** (from mission spec):
- INDUSTRIAL_ANALYST
- EQUIPMENT_SPECIALIST
- PROCESS_ANALYST
- MAINTENANCE_SPECIALIST
- RELIABILITY_ANALYST
- SAFETY_ANALYST
- OPERATIONS_COORDINATOR
- RESEARCH_AGENT

#### ModelProvider
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| provider_code | str(32) | unique, not null | e.g., "OLLAMA", "OPENAI", "ANTHROPIC", "VLLM" |
| name | str(128) | not null | |
| api_endpoint | str(256) | | Base URL |
| api_key_ref | str(128) | | Reference to encrypted secret store |
| capabilities | JSON array | | chat, completion, embedding, function_calling |
| rate_limits | JSON | | requests/min, tokens/min |
| is_available | bool | default true | Health status |
| priority | int | | Fallback order |

#### AIModel
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| provider_id | ULID | FK → ModelProvider, not null | |
| model_code | str(64) | unique per provider, not null | e.g., "llama3.1:70b", "gpt-4o" |
| name | str(128) | not null | |
| context_window | int | | Max tokens |
| supports_functions | bool | default false | |
| supports_vision | bool | default false | |
| cost_input_per_mtok | float | | USD |
| cost_output_per_mtok | float | | USD |
| is_active | bool | default true | |

#### AnalysisRequest
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| session_id | ULID | | Operator session |
| trigger_type | str(32) | enum: incident_created, alarm_escalated, operator_request, scheduled, threshold_breach | |
| trigger_ref_id | ULID | | Incident/Alarm/Event ID |
| assigned_roles | JSON array | AIAgentRole.role_code | |
| context | JSON | | Relevant measurements, events, asset info, history |
| evidence_refs | JSON array | | ULIDs of Measurement, Event, Incident, MaintenanceRecord |
| priority | str(16) | enum: LOW, NORMAL, HIGH, URGENT | |
| timeout_seconds | int | default 120 | |
| status | str(16) | enum: QUEUED, ROUTING, IN_PROGRESS, CHALLENGE_PHASE, COMPLETED, FAILED, TIMEOUT | |
| created_at | datetime(UTC) | not null | |
| started_at | datetime(UTC) | nullable | |
| completed_at | datetime(UTC) | nullable | |

#### AIResponse
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| request_id | ULID | FK → AnalysisRequest, not null | |
| role_id | ULID | FK → AIAgentRole, not null | |
| model_id | ULID | FK → AIModel, not null | |
| content | str(8192) | not null | Structured response (JSON) |
| reasoning | str(4096) | | Chain of thought |
| evidence_cited | JSON array | | ULIDs of evidence referenced |
| confidence | float | 0.0-1.0 | Self-assessed confidence |
| uncertainty_notes | str(1024) | | What is unknown or uncertain |
| hypotheses | JSON array | | Alternative explanations considered |
| recommendations | JSON array | | Structured recommendations |
| raw_response | str(16384) | | Full model output for audit |
| latency_ms | int | | Response time |
| token_usage | JSON | | input, output, total tokens |
| status | str(16) | enum: SUCCESS, PARTIAL, ERROR, FILTERED | |
| created_at | datetime(UTC) | not null | |

#### DualAgentChallenge
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| primary_response_id | ULID | FK → AIResponse, not null | Agent A |
| challenger_response_id | ULID | FK → AIResponse, not null | Agent B |
| coordinator_response_id | ULID | FK → AIResponse, nullable | Coordinator |
| disagreements | JSON array | | Structured: {point, primary_view, challenger_view, severity} |
| consensus_reached | bool | | |
| consolidated_recommendation | str(4096) | | Final recommendation preserving disagreements |
| created_at | datetime(UTC) | not null | |

#### OperatorDecision
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| analysis_request_id | ULID | FK → AnalysisRequest, not null | |
| incident_id | ULID | FK → Incident, nullable | |
| operator_id | ULID | FK → Operator, not null | |
| decision | str(32) | enum: ACCEPT, REJECT, MODIFY, DEFER, ESCALATE | |
| rationale | str(2048) | | Operator's reasoning |
| modifications | JSON | | If MODIFY: what changed |
| acknowledged_recommendations | JSON array | | AIResponse IDs accepted |
| rejected_recommendations | JSON array | | AIResponse IDs rejected with reasons |
| created_at | datetime(UTC) | not null | |

---

### 2.5 Governance & Execution

#### Operator
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| username | str(64) | unique, not null | |
| email | str(256) | unique | |
| full_name | str(128) | not null | |
| role_codes | JSON array | | e.g., ["OPERATOR", "SUPERVISOR", "ENGINEER"] |
| facility_ids | JSON array | ULIDs | Assigned facilities (empty = all) |
| is_active | bool | default true | |
| last_login | datetime(UTC) | nullable | |
| created_at | datetime(UTC) | not null | |
| password_hash | str(128) | not null | Argon2id |
| mfa_enabled | bool | default false | |
| mfa_secret | str(64) | encrypted | TOTP secret |

#### ApplicationRole
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| role_code | str(32) | unique, not null | e.g., "OPERATOR", "ENGINEER", "MAINTENANCE", "SUPERVISOR", "ADMIN", "AI_SPECIALIST" |
| name | str(64) | not null | |
| description | str(512) | | |
| permissions | JSON array | | Permission codes |
| inherits_from | ULID | FK → ApplicationRole, nullable | Role hierarchy |

#### Session
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| operator_id | ULID | FK → Operator, not null | |
| token_hash | str(128) | not null | Hashed session token |
| ip_address | str(45) | | |
| user_agent | str(512) | | |
| created_at | datetime(UTC) | not null | |
| expires_at | datetime(UTC) | not null | |
| last_activity | datetime(UTC) | not null | |
| is_active | bool | default true | |
| mfa_verified | bool | default false | |

#### Permission
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| permission_code | str(64) | unique, not null | e.g., "asset:read", "asset:write", "incident:acknowledge", "ai:request", "execution:request", "execution:approve" |
| description | str(256) | | |
| resource_type | str(32) | | asset, event, incident, ai, execution, config |
| action | str(16) | | read, write, delete, execute, approve, acknowledge |

#### ApprovalRequest (for protected operations)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| requester_id | ULID | FK → Operator, not null | |
| operation | str(64) | not null | e.g., "emergency_stop", "valve_override", "setpoint_change" |
| target_asset_id | ULID | FK → Asset, nullable | |
| parameters | JSON | | Operation parameters |
| justification | str(1024) | | Why this is needed |
| risk_assessment | str(1024) | | Risk analysis |
| required_approvers | int | default 1 | Number of approvals needed |
| approver_role_codes | JSON array | | Required roles |
| status | str(16) | enum: PENDING, APPROVED, REJECTED, EXPIRED, CANCELLED | |
| approvals | JSON array | | {approver_id, decision, rationale, timestamp} |
| created_at | datetime(UTC) | not null | |
| expires_at | datetime(UTC) | not null | |
| executed_at | datetime(UTC) | nullable | |
| executed_by | ULID | FK → Operator, nullable | |

#### ExecutionRequest
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| approval_request_id | ULID | FK → ApprovalRequest, not null | |
| operator_id | ULID | FK → Operator, not null | Executing operator |
| command | str(256) | not null | Protocol command |
| target_endpoint_id | ULID | FK → CommEndpoint, not null | |
| expected_response | JSON | | Expected result |
| actual_response | JSON | | Actual result |
| status | str(16) | enum: QUEUED, SENDING, SENT, CONFIRMED, FAILED, TIMEOUT | |
| created_at | datetime(UTC) | not null | |
| sent_at | datetime(UTC) | nullable | |
| completed_at | datetime(UTC) | nullable | |

#### AuditEvent (Append-only, immutable)
| Field | Type | Constraints | Description |
|-------|------|-------------|-------------|
| id | ULID | PK, unique | |
| timestamp | datetime(UTC) | not null, index | |
| actor_id | ULID | FK → Operator, nullable | System actions: null |
| actor_role | str(32) | | Role at time of action |
| action | str(64) | not null | e.g., "asset.create", "incident.acknowledge", "ai.request", "execution.approve" |
| resource_type | str(32) | | asset, event, incident, ai, execution, config, session |
| resource_id | ULID | nullable | |
| facility_id | ULID | FK → Facility, nullable | |
| details | JSON | | Before/after state, parameters |
| result | str(16) | enum: SUCCESS, FAILURE, DENIED, ERROR | |
| error_message | str(512) | nullable | |
| correlation_id | ULID | | Links related audit events |
| ip_address | str(45) | | |
| user_agent | str(512) | | |

---

## 3. Entity Relationship Diagram (Textual)

```
Organization (1) ──────< Facility (N)
Facility (1) ──────────< Sector (N)
Sector (1) ────────────< Sector (N) [hierarchy]
Sector (1) ────────────< ProductionLine (N)
ProductionLine (1) ────< OperationalZone (N)
Sector (1) ────────────< OperationalZone (N)

Facility (1) ──────────< Asset (N)
Asset (1) ─────────────< AssetRelationship (N) [source]
Asset (1) ─────────────< AssetRelationship (N) [target]

Asset (Equipment) (1) ─< Sensor (N) [via AssetRelationship: parent_child]
Asset (Equipment) (1) ─< Controller (N) [via AssetRelationship: parent_child]
Asset (Controller) (1) ─< CommEndpoint (N) [via AssetRelationship: communicates_with]

Sensor (1) ─────────────< TelemetryPoint (1) [1:1 logical]
TelemetryPoint (1) ─────< Measurement (N) [high volume]
CommEndpoint (1) ───────< Measurement (N) [source_id]

TelemetryPoint/Measurement ──> Event (via detection rules)
Event (1) ───────────────< Event [duplicate handling: count++]
Event (N) ───────────────> Incident (N) [correlation]
Alarm (Event specialization) ──> Incident

Asset (Equipment) (1) ───< OperationalState (N) [current state]
Asset (1) ───────────────< MaintenanceRecord (N)
ProductionLine (1) ──────< ProcessCondition (N)

AnalysisRequest (1) ─────< AIResponse (N) [per role]
AIResponse (Primary) ────< DualAgentChallenge (1)
AIResponse (Challenger) ─< DualAgentChallenge (1)
AnalysisRequest (1) ─────< OperatorDecision (1)

Operator (1) ────────────< Session (N)
Operator (1) ────────────< AuditEvent (N) [actor]
ApplicationRole (N) ─────> Permission (N) [many-to-many via role_permissions]

ApprovalRequest (1) ─────< ExecutionRequest (1)
ApprovalRequest (N) ─────< AuditEvent (N)
ExecutionRequest (1) ────< AuditEvent (N)
```

---

## 4. Data Dictionary — Type Definitions

### 4.1 Identifier Strategy
- **All primary keys**: ULID (Universally Unique Lexicographically Sortable Identifier)
  - 26 characters, URL-safe, sortable by creation time
  - Format: `01ARZ3NDEKTSV4RRFFQ69G5FAV`
  - Generation: `ulid` library (Python: `ulid-py`)

### 4.2 Timestamp Standards
- **All timestamps**: UTC, ISO 8601 with timezone: `2026-11-26T14:30:00.123456+00:00`
- **Database storage**: `TIMESTAMP WITH TIME ZONE` (PostgreSQL) / `DATETIME` UTC (SQLite)
- **Partitioning key**: `timestamp` for Measurements, `created_at` for Events

### 4.3 Enumeration Values (Reference)

#### Asset Status
`PLANNED`, `INSTALLED`, `COMMISSIONING`, `OPERATIONAL`, `STANDBY`, `MAINTENANCE`, `FAULTY`, `DECOMMISSIONED`

#### Equipment Type
`PUMP`, `MOTOR`, `COMPRESSOR`, `TURBINE`, `VALVE`, `TANK`, `VESSEL`, `HEAT_EXCHANGER`, `FILTER`, `CONVEYOR`, `ROBOT`, `OTHER`

#### Sensor Type
`TEMPERATURE`, `PRESSURE`, `FLOW`, `LEVEL`, `VIBRATION`, `CURRENT`, `VOLTAGE`, `SPEED`, `TORQUE`, `POSITION`, `ANALYTICAL`, `OTHER`

#### Event Severity (ISA 18.2)
`INFO`, `LOW`, `MEDIUM`, `HIGH`, `CRITICAL`

#### Event State
`ACTIVE`, `ACKNOWLEDGED`, `SHELVED`, `CLEARED`, `SUPPRESSED`

#### Incident Severity
`MINOR`, `MODERATE`, `MAJOR`, `CRITICAL`

#### Incident Status
`OPEN`, `INVESTIGATING`, `CONTAINED`, `RESOLVED`, `CLOSED`

#### Operational State
`STOPPED`, `STARTING`, `RUNNING`, `STOPPING`, `STANDBY`, `MAINTENANCE`, `FAULT`, `TRIPPED`, `UNKNOWN`

#### AI Agent Role
`INDUSTRIAL_ANALYST`, `EQUIPMENT_SPECIALIST`, `PROCESS_ANALYST`, `MAINTENANCE_SPECIALIST`, `RELIABILITY_ANALYST`, `SAFETY_ANALYST`, `OPERATIONS_COORDINATOR`, `RESEARCH_AGENT`

#### Operator Role
`OPERATOR`, `SUPERVISOR`, `ENGINEER`, `MAINTENANCE`, `ADMIN`, `AI_SPECIALIST`

#### Permission Resource
`ASSET`, `EVENT`, `INCIDENT`, `AI`, `EXECUTION`, `CONFIG`, `SESSION`

#### Permission Action
`READ`, `WRITE`, `DELETE`, `EXECUTE`, `APPROVE`, `ACKNOWLEDGE`

#### Quality (OPC UA)
`GOOD`, `UNCERTAIN`, `BAD`, `SUBSTITUTED`

---

## 5. Validation Rules

### 5.1 Asset Registration
- `code` must be unique per facility (enforced by unique index)
- `asset_type` must match discriminator (equipment/sensor/controller/comm_endpoint)
- Equipment: `driven_by` and `drives` cannot create cycles (validate on write)
- Sensor: `unit` must be from approved unit list (SI + common industrial)

### 5.2 Telemetry Ingestion
- `timestamp` must not be > 5 minutes in future (clock skew tolerance)
- `timestamp` must not be > 30 days in past (stale data rejection)
- `value` must be within `range_min`/`range_max` × 1.5 (sanity check)
- `quality` must be valid enum
- Duplicate detection: same `telemetry_point_id` + `timestamp` + `value` within 100ms → increment count

### 5.3 Event Generation
- Threshold events: evaluate on each measurement ingest
- Rate-of-change: require minimum 3 measurements in window
- Bad quality: trigger after N consecutive BAD quality (configurable)
- Comm lost: no measurement for > 2× expected sample interval

### 5.4 Incident Correlation
- Time window: events within 5 minutes (configurable)
- Asset proximity: same asset or parent/child relationship
- Process proximity: same production line
- Minimum 2 related events to open incident

### 5.5 AI Response Validation
- `confidence` must be 0.0-1.0
- `evidence_cited` must reference existing ULIDs
- `recommendations` must have: action, target_asset, risk_level, evidence_refs
- Dual-agent challenge: disagreements must be explicit, not hidden

---

## 6. Indexing Strategy (Database)

### PostgreSQL (Production)
```sql
-- Measurements (partitioned by month on timestamp)
CREATE INDEX idx_measurements_point_time ON measurements (telemetry_point_id, timestamp DESC);
CREATE INDEX idx_measurements_asset_time ON measurements (asset_id, timestamp DESC);
CREATE INDEX idx_measurements_received ON measurements (received_at DESC);

-- Events
CREATE INDEX idx_events_asset_time ON events (asset_id, first_occurrence DESC);
CREATE INDEX idx_events_facility_time ON events (facility_id, first_occurrence DESC);
CREATE INDEX idx_events_severity_state ON events (severity, state) WHERE state IN ('ACTIVE', 'ACKNOWLEDGED');
CREATE INDEX idx_events_cleared ON events (cleared_at) WHERE cleared_at IS NOT NULL;

-- Incidents
CREATE INDEX idx_incidents_facility_status ON incidents (facility_id, status) WHERE status IN ('OPEN', 'INVESTIGATING');
CREATE INDEX idx_incidents_detected ON incidents (detected_at DESC);

-- Assets
CREATE UNIQUE INDEX idx_assets_facility_code ON assets (facility_id, code) WHERE is_active;
CREATE INDEX idx_assets_sector ON assets (sector_id) WHERE is_active;
CREATE INDEX idx_assets_type_status ON assets (asset_type, status) WHERE is_active;

-- Audit (append-only, partition by month)
CREATE INDEX idx_audit_timestamp ON audit_events (timestamp DESC);
CREATE INDEX idx_audit_actor ON audit_events (actor_id, timestamp DESC);
CREATE INDEX idx_audit_resource ON audit_events (resource_type, resource_id);
CREATE INDEX idx_audit_correlation ON audit_events (correlation_id);
```

### SQLite (Development)
- Same indexes (no partitioning)
- Use `PRAGMA journal_mode=WAL` for concurrency

---

## 7. API Resource Mapping

| Entity | REST Resource | Key Operations |
|--------|---------------|----------------|
| Organization | `/api/v1/organizations` | CRUD |
| Facility | `/api/v1/facilities` | CRUD, `/telemetry`, `/events`, `/incidents` |
| Sector | `/api/v1/sectors` | CRUD |
| ProductionLine | `/api/v1/production-lines` | CRUD |
| OperationalZone | `/api/v1/operational-zones` | CRUD |
| Asset | `/api/v1/assets` | CRUD, `/relationships`, `/telemetry`, `/events`, `/maintenance`, `/state` |
| TelemetryPoint | `/api/v1/telemetry-points` | CRUD, `/measurements` |
| Measurement | `/api/v1/measurements` | POST (ingest), GET (query with time range) |
| Event | `/api/v1/events` | GET, PATCH (acknowledge, shelve) |
| Alarm | `/api/v1/alarms` | GET, PATCH (acknowledge, shelve) |
| Incident | `/api/v1/incidents` | CRUD, `/events`, `/decisions` |
| OperationalState | `/api/v1/assets/{id}/state` | GET (current), POST (transition) |
| MaintenanceRecord | `/api/v1/assets/{id}/maintenance` | CRUD |
| ProcessCondition | `/api/v1/process-conditions` | CRUD |
| AnalysisRequest | `/api/v1/ai/analysis` | POST (request), GET (status) |
| AIResponse | `/api/v1/ai/responses/{id}` | GET |
| DualAgentChallenge | `/api/v1/ai/challenges/{id}` | GET |
| OperatorDecision | `/api/v1/ai/decisions` | POST |
| ApprovalRequest | `/api/v1/approvals` | CRUD, POST (approve/reject) |
| ExecutionRequest | `/api/v1/executions` | POST (request), GET (status) |
| AuditEvent | `/api/v1/audit` | GET (query) |
| Session | `/api/v1/auth/session` | POST (login), DELETE (logout), GET (current) |

---

## 8. Deliverable Checklist (Work Package 2)

- [x] Industrial organization hierarchy defined
- [x] Asset hierarchy with discriminator types defined
- [x] Operational information entities defined (telemetry, measurement, event, alarm, incident, state, maintenance, process condition)
- [x] Intelligence layer entities defined (roles, providers, models, requests, responses, dual-agent challenge, operator decisions)
- [x] Governance & execution entities defined (operators, roles, sessions, permissions, approvals, executions, audit)
- [x] Entity relationships documented
- [x] Data dictionary with types, constraints, enums
- [x] Validation rules specified
- [x] Indexing strategy defined
- [x] API resource mapping complete

---

**Next Step**: Work Package 3 — Application Foundation (config, logging, database, API structure, frontend/backend communication)