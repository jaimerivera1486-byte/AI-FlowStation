# FM-001-K: AI Integration Architecture

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-K — AI Integration Architecture  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report specifies the AI integration architecture for FLOW-MISSION — AI-assisted development with repository-aware assistance, token-efficient context management, reusable computation, result caching, context retrieval, and model selection/routing.

**Critical principle**: AI assists. Operator commands. AI suggestions must not become execution authority. The founder retains final approval over protected operations. The system must fail closed when critical authority components are unavailable. Cached results must never bypass authorization, safety checks, freshness requirements, or PEU authority.

---

## 2. AI INTEGRATION MODEL

### 2.1 Architecture Overview

```
┌─────────────────────────────────────────────────────────────┐
│                    FLOW-MISSION AI LAYER                    │
│  ┌─────────────────────────────────────────────────────┐   │
│  │  AI INTEGRATION LAYER                               │   │
│  │  ┌──────────────┐  ┌──────────────┐  ┌──────────┐   │   │
│  │  │  Context     │  │  Model       │  │  Cache   │   │   │
│  │  │  Manager     │  │  Router      │  │  Store   │   │   │
│  │  └──────────────┘  └──────────────┘  └──────────┘   │   │
│  │                                                       │   │
│  │  ┌──────────────┐  ┌──────────────┐  ┌──────────┐   │   │
│  │  │  Provenance  │  │  Authority   │  │  Retrieval │   │   │
│  │  │  Tracker     │  │  Gate        │  │  Engine  │   │   │
│  │  └──────────────┘  └──────────────┘  └──────────┘   │   │
│  └─────────────────────────────────────────────────────┘   │
│  │                                                          │   │
│  │  OpenCode API  │  OpenAI-compatible  │  Local models   │   │
│  └─────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────┘
```

### 3.2 Component Breakdown

| Component | Technology | Responsibility |
|-----------|-----------|----------------|
| Context Manager | C++ | Repository-aware context assembly, token counting, truncation |
| Model Router | C++ | Model selection based on task type, cost, availability |
| Cache Store | SQLite + disk | Cached AI results with provenance, freshness, validation |
| Provenance Tracker | C++ | Track AI suggestion origin, model used, timestamp, confidence |
| Authority Gate | C++ | Gate AI suggestions through LawGic/ERM/Buzzkill authority |
| Retrieval Engine | C++ + ripgrep | Repository-aware code search, symbol lookup, documentation retrieval |
| OpenCode API Client | C++ | HTTP client to OpenCode API |
| Model Router | C++ | Select optimal model based on task, cost, latency |

---

## 3. AI PROVIDER INTEGRATION

### 3.1 OpenCode API

| Attribute | Value |
|-----------|-------|
| Provider | OpenCode |
| Endpoint | Local or remote OpenCode API |
| Authentication | API key or local trust |
| Models | Nemotron, etc. |
| Capabilities | Chat, code completion, code review, explanation |
| Cost | Free (local) or paid (remote) |
| Privacy | Local processing preferred |

### 3.2 Model Selection Criteria

| Task Type | Preferred Model | Reasoning |
|-----------|----------------|-----------|
| Code completion | Fast, small model | Low latency, high throughput |
| Code review | Larger model | Better reasoning, fewer false positives |
| Architecture discussion | Largest model | Complex reasoning, architectural understanding |
| Bug explanation | Medium model | Balanced speed and accuracy |
| Documentation generation | Medium model | Good summarization, code understanding |
| Test generation | Medium model | Good test pattern knowledge |
| Refactoring suggestion | Large model | Complex code understanding |

---

## 4. CONTEXT MANAGEMENT

### 4.1 Context Window Budget

| Context Type | Max Tokens | Justification |
|--------------|------------|---------------|
| System prompt | 512 | System instructions, role definition |
| Repository context | 2048 | Recent files, file summaries, key symbols |
| Conversation history | 1024 | Recent conversation turns |
| User query | 512 | Current user request |
| Code snippets | 2048 | Relevant code snippets from repository |
| **Total per request** | **~4096** | Fits within most model context windows |

### 4.2 Context Selection Strategy

| Strategy | Description | Use Case |
|----------|-------------|----------|
| Recent files | Include files opened in last 24 hours | Active development |
| Git diff context | Include files with uncommitted changes | Active work |
| Symbol-based | Include files containing referenced symbols | Targeted assistance |
| Semantic search | Include files semantically related to query | Conceptual assistance |
| Manual selection | User explicitly selects files | User-directed assistance |

### 4.3 Context Truncation

| Strategy | Trigger | Behavior |
|----------|---------|----------|
| Drop oldest | Context > 80% of limit | Remove oldest conversation turn |
| Summarize | Context > 70% of limit | Summarize older context into compact form |
| Drop file context | Context > 60% of limit | Remove least recently accessed file |
| Reject request | Context > 95% of limit | Reject with "context too large" message |

---

## 5. CACHING ARCHITECTURE

### 5.1 Cache Types

| Cache Type | Description | TTL | Storage |
|------------|-------------|-----|---------|
| Exact match | Exact prompt + context match | 24 hours | SQLite |
| Semantic match | Semantically similar prompt | 1 hour | SQLite + embedding |
| Code generation | Generated code for specific prompt | 24 hours | SQLite |
| Explanation | AI explanation of code | 24 hours | SQLite |
| Test generation | Generated test cases | 24 hours | SQLite |

### 5.2 Cache Key Structure

```
cache_key = hash(
  provider + model + 
  prompt_hash + 
  context_hash + 
  temperature + 
  max_tokens
)
```

### 5.3 Cache Validation

| Check | Implementation |
|-------|---------------|
| Provenance | Store model, timestamp, prompt hash with cached result |
| Freshness | Check TTL before serving cached result |
| Validity | Verify cached code compiles/passes tests |
| Authority | Verify cached suggestion doesn't bypass authority |
| Uncertainty | Mark cached results with confidence score |

---

## 6. AUTHORITY BOUNDARIES

### 6.1 AI Authority Levels

| Level | Description | Examples |
|-------|-------------|----------|
| Suggestion | AI suggests, operator decides | Code suggestions, documentation, explanations |
| Recommendation | AI recommends, operator confirms | Refactoring suggestions, test generation |
| Execution | AI executes, operator approves | File writes, command execution (requires explicit approval) |
| Autonomous | AI executes autonomously | **NOT PERMITTED** |

### 6.2 Authority Enforcement

| Boundary | Enforcement Point | Enforcement Mechanism |
|----------|-----------------|----------------------|
| No autonomous enforcement | Authority Gate | AI suggestions never directly modify code without operator approval |
| No bypass of LawGic | Authority Gate | AI cannot issue warrants or Green Lights |
| No bypass of Buzzkill | Authority Gate | AI cannot execute enforcement without warrant+GL |
| No bypass of UnixRelay | Authority Gate | AI cannot send IPC messages without authorization |
| No cache bypass | Cache Store | Cached results must pass same authority checks |
| No stale cache | Cache Store | Cached results expire after TTL |
| No unauthorized model | Model Router | Only approved models can be used |

### 6.3 Fail-Closed Behavior

| Failure Mode | Behavior |
|--------------|----------|
| AI service unavailable | Fall back to manual operation, cache read-only |
| Authority check fails | Deny AI suggestion, log denial |
| Cache corruption | Ignore cache, regenerate from source |
| Model unavailable | Fall back to alternative model or manual operation |
| Network failure | Fall back to local-only mode, cache read-only |

---

## 7. RETRIEVAL ENGINE

### 7.1 Search Capabilities

| Search Type | Implementation | Use Case |
|-------------|---------------|----------|
| File name search | ripgrep -l | Find files by name |
| Content search | ripgrep -n | Find code by content |
| Symbol search | ctags/ctags-index | Find symbol definitions |
| Semantic search | Embedding + cosine similarity | Find conceptually related code |
| Git history search | git log -p | Find changes over time |
| Dependency search | Import graph analysis | Find files that import a module |

### 7.2 Retrieval Pipeline

```
User query
    │
    ▼
Parse query (extract keywords, symbols, file references)
    │
    ▼
Parallel search:
  ├─ File name search (ripgrep -l)
  ├─ Content search (ripgrep -n)
  ├─ Symbol search (ctags)
  └─ Semantic search (embedding + cosine similarity)
    │
    ▼
Merge and rank results
    │
    ▼
Filter by relevance score (>0.7)
    │
    ▼
Limit to top 10 results
    │
    ▼
Return to context manager
```

---

## 8. PROVENANCE TRACKING

### 8.1 Provenance Fields

| Field | Description |
|-------|-------------|
| model | AI model used |
| version | Model version |
| prompt_hash | Hash of the prompt |
| context_hash | Hash of the context |
| timestamp | When the suggestion was generated |
| confidence | AI confidence score (0-1) |
| operator_approved | Whether operator approved the suggestion |
| operator_modified | Whether operator modified the suggestion |
| final_outcome | What happened with the suggestion |

### 8.2 Provenance Storage

| Storage | Format | Purpose |
|---------|--------|---------|
| SQLite | provenance table | Persistent storage |
| Log file | JSON lines | Audit trail |
| Export | JSON/CSV | External analysis |

---

## 9. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/daemon/sovereign_daemon.cpp` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/src/relay/unix_relay.cpp` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/src/burners/buzzkill.cpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `src/peu/src/burners/erm.cpp` | AI-FlowStation | `9f0d98f` |
| R-05 | `OpenCode API documentation` | External | N/A |
| R-06 | `FM-001-F_Interface_Specification.md` | AI-FlowStation reports/fm-001 | Current |
| R-07 | `FM-001-G_Floating_Control_Architecture.md` | AI-FlowStation reports/fm-001 | Current |

---

## 10. GAPS FOR FM-001-L

| Gap | Severity | Impact |
|-----|----------|--------|
| No AI integration implementation | HIGH | Cannot integrate AI into FLOW-MISSION |
| No OpenCode API client | HIGH | Cannot communicate with OpenCode |
| No provenance tracker | MEDIUM | Cannot track AI suggestion origin |
| No authority gate | HIGH | Cannot enforce authority boundaries |
| No retrieval engine | MEDIUM | Cannot search repository context |

---

**End of Report FM-001-K — AI Integration Architecture**

**AI Integration: OpenCode API + C++ integration layer + context manager + model router + cache store + provenance tracker + authority gate + retrieval engine. Fail-closed: AI cannot bypass LawGic/ERM/Buzzkill authority. Cached results must pass same authority checks.**

**Next: FM-001-L — Sovereign Authority Integration Architecture**