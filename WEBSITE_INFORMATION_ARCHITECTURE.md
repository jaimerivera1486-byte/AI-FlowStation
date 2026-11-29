# WEB-001 — Website Information Architecture

**Mission:** Public Website Recovery & Upgrade
**Status:** Recommendation for review; not implementation authorization
**Date:** 2026-11-29
**Scope:** AI-FlowStation public website, MexiFLOW Industrial public overview, and the separate Tecuani Imperial website

## 1. Architecture decision

Build an **AI-FlowStation-led ecosystem website**, not a combined product website and not a generic company/SaaS site.

The first screen must answer three questions in this order:

1. **What is AI-FlowStation?** The development factory and AI orchestration ecosystem; the shared technical foundation and integration environment.
2. **What principle governs it?** “AI assists. Operator commands.”
3. **Where can I verify or participate?** Inspect the public repository, review evidence/status, or choose a specific participation path.

Only after those answers should the site introduce the two related initiatives:

- **MexiFLOW Industrial:** a separate industrial flagship application, not AI-FlowStation’s parent and not merely a synonym for the whole ecosystem.
- **Tecuani Imperial:** the separate founder/community and Commander’s Choice initiative, including the first 50 founding Crown Seats.

The current `AI-FLOWSTATION × MEXIFLOW INDUSTRIAL` lockup should not be the primary site identity. A multiplication sign does not explain the relationship and visually collapses two distinct initiatives.

## 2. Identity and content contract

| Initiative | Canonical role | Relationship to the others | Appropriate primary CTA | Must not imply |
|---|---|---|---|---|
| **AI-FlowStation** | Development factory, AI orchestration ecosystem, shared technical foundation and integration environment | Provides the technical environment in which specialized work can be developed and integrated | **Inspect the engineering repository** | That every repository component is finished, hosted, production-ready, or autonomously authorized |
| **MexiFLOW Industrial** | Separate industrial flagship application for industrial workflows, operational coordination, and operational improvement | A specialized application within the wider ecosystem; may use shared foundation capabilities where appropriate | **Explore MexiFLOW Industrial** | That it owns AI-FlowStation, is the parent brand, or provides certified/production-ready machine control |
| **Tecuani Imperial** | Founder/community initiative and home of Commander’s Choice and the first 50 founding Crown Seats | Cultural, founder, and cooperative-creation initiative with its own website and visual expression | **Discover Tecuani Imperial** once its separate URL is operational | Securities, equity, guaranteed returns, investment products, resale value, or an operational payment/registry system |

### Naming rules

- Use **AI-FlowStation** as the site and repository name; use **FlowStation**, **FlowZtation**, **Sovereign PEU**, and **FC_FLOW MESH** only with concise explanations on the platform/research pages.
- Use the exact name **MexiFLOW Industrial** on first mention; `MexiFLOW` is acceptable afterward.
- Use **Tecuani Imperial** as the founder/community identity and **Commander’s Choice** as its ceremony/initiative, not as another software platform.
- Treat **ALAS 2027** as a founder-originated designation requiring an approved plain-language explanation. Do not turn it into a claim about an established organization, institution, partnership, or deployment.
- Resolve terminology conflicts before publication. In particular, repository material currently uses more than one expansion for `PEU`; the website must not invent a canonical expansion.
- Do not use “partner,” “customer,” “validated by,” “certified,” or institution logos unless a specific public evidence record and permission exist.

## 3. Properties and URL ownership

### 3.1 AI-FlowStation property

**Current public base:** `https://jaimerivera1486-byte.github.io/AI-FlowStation/`

This property owns the ecosystem explanation, AI-FlowStation platform narrative, engineering evidence, general participation, and a standalone editorial overview of MexiFLOW Industrial.

A `/mexiflow-industrial/` page on this property is acceptable for launch. It must have its own title, purpose, boundaries, and repository path; it must not be rendered as just another feature card in an AI-FlowStation product grid.

### 3.2 Tecuani Imperial property

**Canonical production URL:** not established in the inspected material.

The local `/root/tecuani-imperial` project should remain a separately deployable website. Do not make `/AI-FlowStation/founding-50/` its permanent canonical home.

Until a real Tecuani URL exists:

- AI-FlowStation may link to its own `/founder/` page for a short, accurate introduction.
- Do not publish a button with a dummy URL, `href="#"`, or a nonfunctional registration link.
- Do not duplicate the full Crown Seat registry, pricing, or ceremonial pages into the AI-FlowStation deployment.

### 3.3 Future MexiFLOW property

A separate MexiFLOW domain or Pages property can be introduced later if product operations require it. If that happens, retain an accessible overview and canonical cross-link from the AI-FlowStation ecosystem page. Do not create a second property merely for visual symmetry.

## 4. Recommended primary navigation

### Desktop

**Wordmark:** `AI-FLOWSTATION` — links to `/`

| Label | Destination | Purpose |
|---|---|---|
| **Platform** | `/platform/` | Development factory, workstation/orchestration concepts, operator doctrine, and component glossary |
| **Ecosystem** | `/ecosystem/` | Side-by-side explanation of the three initiatives and their relationships |
| **Research** | `/research/` | Evidence-led status, prototypes, limitations, and links to source records |
| **Participate** | `/participate/` | Builder, researcher, creator, technology collaborator, and industrial-discovery routes |
| **Founder** | `/founder/` | Jaime Rivera’s approved vision and the separate role of Tecuani Imperial |
| **GitHub ↗** | Verified engineering branch until the default branch exposes current source | High-confidence external action; visually a button, not a sixth content section |

Do not put `Funding`, `Crown Seats`, `Vault`, or `Master Token` in AI-FlowStation’s primary navigation. Those belong to Tecuani Imperial. General collaboration is under **Participate**.

### Mobile

- Show the wordmark, one `Menu` button, and one high-priority GitHub icon/button with an accessible name.
- Menu order matches desktop; no separate or reduced mobile information architecture.
- Use a keyboard-operable disclosure with `aria-expanded` and `aria-controls`; support Escape and return focus to the trigger.
- Keep navigation usable without JavaScript. If JavaScript fails, links remain visible or a native disclosure remains operable.
- Minimum target size: 44 × 44 CSS px; no hover-only menus.

## 5. AI-FlowStation page hierarchy

| Priority | Route | Page job | Required content | Primary next step |
|---|---|---|---|---|
| Launch | `/` | Explain the ecosystem and establish credibility | Hero, three-initiative map, operator doctrine, evidence-led status, MexiFLOW spotlight, participation, founder/Tecuani introduction | Inspect GitHub |
| Launch | `/ecosystem/` | Prevent identity confusion | Three full identity cards, relationship diagram, “what belongs where” examples, cross-links | Choose an initiative |
| Launch | `/platform/` | Explain AI-FlowStation without inflated claims | Development-factory role, modular direction, intended authority flow, concise component glossary, current limitations | Review platform evidence |
| Launch | `/mexiflow-industrial/` | Give the separate flagship a credible overview | Industrial problem focus, workflow/coordination direction, local prototype/repository references where evidenced, safety and deployment boundaries | Review industrial source/demo documentation |
| Launch | `/research/` | Replace vague maturity claims with inspectable evidence | Status taxonomy, dated evidence entries, source links, known limitations, experimental/planned work | Open a cited source record |
| Launch | `/participate/` | Give each visitor a realistic action | Technical contribution, research validation, creator collaboration, technology support, industrial discovery; available channels only | Start a focused GitHub conversation |
| Launch | `/founder/` | Tell an approved, factual founder story | Jaime Rivera, project motivation, Mexican sovereign-technology direction, doctrine, separate Tecuani role | Read the ecosystem vision |
| Launch support | `/404.html` | Recover from obsolete or mistyped routes | Plain explanation and links to Home, Ecosystem, Research, GitHub | Return to a valid route |
| Conditional | `/privacy/` | Explain actual data practices | Required before any interest form, analytics, or tracking; otherwise a simple accurate no-collection statement | Available contact/data-request channel, if applicable |
| Later | `/journal/` or `/research/updates/` | Publish dated, verifiable progress | Only actual changes with evidence links; no fabricated cadence | Inspect a specific update |

### Page-to-page relationships

```text
AI-FLOWSTATION HOME
├── Platform ───────────────┐
├── Ecosystem               ├──> Research / evidence ──> GitHub source or record
│   ├── AI-FlowStation ─────┘
│   ├── MexiFLOW Industrial ──> Industrial overview ──> Relevant repository documentation
│   └── Tecuani Imperial ─────> Separate Tecuani website, when operational
├── Participate ──────────────> Specific GitHub issue/repository route or verified contact
└── Founder ──────────────────> Founder vision + separate Tecuani introduction
```

## 6. Tecuani Imperial page hierarchy

Tecuani should not inherit AI-FlowStation’s software-navigation structure. Its narrative order is founder → community → ceremony → recognitions → provenance → participation.

| Route/section | Purpose | Required boundary |
|---|---|---|
| `/` | Founder/community vision and cooperative creation | Do not open with pricing, a payment-like selector, or investment-style language |
| `#commanders-choice` or `/commanders-choice/` | Explain the ceremony and its founder-originated meaning | Identify ALAS 2027 only with approved wording |
| `#crown-seats` or `/crown-seats/` | Explain the 50 numbered founding recognitions | No real-time availability, ownership, reservation, or allocation claims without an authoritative registry |
| `#archive` or `/archive/` | Preserve emblem, codename, lineage, and provenance material | Clearly distinguish founder-originated and proposed material from repository-verified engineering |
| `#participate` or `/participate/` | Explain creator/community participation | A non-paid participation route must remain visible; do not make Crown Seat contribution the only way to belong |
| Conditional privacy/terms routes | Support a real interest or contribution workflow | Publish only reviewed, complete documents and real contact channels |

**Recommended Tecuani primary CTA before a backend exists:** `Explore the founding vision` or `Read the Crown Seat principles`—an anchor to real content, not `Register Interest`.

**Prohibited launch behavior:** fake availability, simulated reservation, simulated email success, browser-only storage presented as registration, or payment controls without an approved and tested provider flow.

## 7. Core user journeys

### Journey A — First-time visitor trying to understand the project

1. Lands on `/`.
2. Reads “development factory and AI orchestration ecosystem” plus “AI assists. Operator commands.”
3. Sees the three-initiative map and selects the identity matching their interest.
4. Reaches a dedicated overview with current boundaries.
5. Chooses repository evidence or a participation route.

**Success measure:** In a five-person moderated five-second test, at least four can identify AI-FlowStation as the technical foundation and state that MexiFLOW and Tecuani are distinct initiatives.

### Journey B — Developer or technical contributor

1. Home → Platform or Research.
2. Reads the component glossary and current limitations.
3. Opens a specific repository path or evidence record.
4. Uses GitHub Issues to propose a scoped contribution or ask a technical question.

**Success measure:** No page promises a hosted module SDK, public API, login, or marketplace. The visitor reaches a real repository/issue URL in no more than three clicks.

### Journey C — Research or technology collaborator

1. Home → Research.
2. Filters or scans by `Repository-present`, `Test-evidenced`, `Prototype/demo`, `In integration`, and `Planned`.
3. Opens the citation and last-reviewed date for a claim.
4. Uses the available GitHub channel to propose validation, hardware, mentorship, or research collaboration.

**Success measure:** Every maturity claim has a status label and source; no institution is presented as an existing partner merely because collaboration is invited.

### Journey D — Industrial visitor

1. Home → MexiFLOW Industrial spotlight → dedicated industrial page.
2. Understands the focus on workflows, operational coordination, and organizational improvement.
3. Reads the explicit industrial safety boundary before any machine/PLC/robotics material.
4. Reviews actual local demo/source documentation if relevant.
5. Uses a real discovery channel; until one exists, uses a scoped GitHub issue rather than a fake contact form.

**Success measure:** The visitor is never led to believe the public website provides a hosted industrial dashboard, certified control, or a confirmed pilot.

### Journey E — Founder/community visitor

1. Home → Founder or Ecosystem → Tecuani Imperial.
2. Reads the founder vision and cooperative-creation purpose before Crown Seat details.
3. Continues to the separate Tecuani website when its production URL is verified.
4. Reads recognition terms and non-investment disclaimer before any future interest workflow.

**Success measure:** Crown Seats are described as recognitions, not financial products; no payment or registration success is simulated.

### Journey F — Visitor following an old founding-page URL

1. Opens `/AI-FlowStation/commanders-choice.html` or another legacy research route.
2. During recovery, sees an honest static review/holding notice or a working normal-link migration page—not a pseudo-registration form.
3. After the separate Tecuani launch, reaches its canonical equivalent through a documented accessible redirect/link page.

**Success measure:** No old public route exposes the current simulated form, stale pricing, or placeholder legal links.

## 8. Evidence and status model

Do not use a single `Implemented / evidenced` bucket. It conflates the existence of a file with validation.

| Public label | Meaning | Minimum display requirement |
|---|---|---|
| **Repository-present** | A source, document, prototype, or test file exists | Permanent link to path/commit and last-reviewed date |
| **Test-evidenced** | A named test/build was run with a recorded result | Test command, result, environment, date, and linked record; no inference from file existence |
| **Prototype/demo** | A local or recorded demonstration exists | Runtime context, demo limitations, and whether public access is available |
| **In integration** | Components exist but the complete workflow is not established | Known gap and next validation step |
| **Experimental** | Exploratory behavior is not stable or production-ready | Explicit limitation and safety note where relevant |
| **Planned** | Intended future capability | No present-tense capability wording |
| **Founder-originated** | Identity/history declared by the founder | Identify as narrative provenance, not independent technical verification |
| **Proposed** | Unapproved offer, design, price, codename, or concept | Visible proposal status; exclude from transactional UI |

Use both text and icon/shape; never communicate status through color alone. Research entries should link directly to evidence rather than asking visitors to trust a summary card.

## 9. CTA and channel policy

| CTA | Allowed destination now | Not acceptable |
|---|---|---|
| Inspect the engineering repository | `https://github.com/jaimerivera1486-byte/AI-FlowStation/tree/mission/001-foundation` until the default branch provides equivalent source navigation | A styled button with no href or a landing page with no visible engineering route |
| Review research/status | `/research/` and cited source links | Unlinked “verified” badges |
| Start a technical conversation | Repository Issues; a specific issue form only after its fields are reviewed | Discord/community links that are not operational |
| Explore MexiFLOW Industrial | `/mexiflow-industrial/` and real repository documentation | A nonexistent hosted dashboard/login |
| Discover Tecuani Imperial | `/founder/` until a separate verified production URL exists | Dummy external URL or duplicate founding registry |
| Register interest | **Not available until a real endpoint, privacy notice, failure handling, and confirmation path exist** | LocalStorage, simulated delay, or an unconditional email-confirmation promise |
| Purchase/reserve a Crown Seat | **Outside WEB-001 launch scope** | Any control presented as operational before separate commercial/legal approval |

Repository Discussions was disabled in the public repository metadata inspected on 2026-11-29, so it must not be used as a recommended channel until enabled. Issues was enabled.

## 10. Legacy URL and content migration

| Existing material | Recommended treatment |
|---|---|
| Live `/commanders-choice.html` | P0: remove the simulated workflow from the public artifact or replace it with an honest static recovery page; preserve historical source in git, not as an active form |
| Live `/FOUNDING_ARCHIVE.md` | Preserve as a source record, but do not use raw Markdown as the main public reading experience; publish a reviewed HTML archive on Tecuani later |
| Research `/founding-50.html` and `/founding-50/` | Consolidate only after selecting one approved Tecuani content source; do not deploy both competing versions |
| Research `/funding/` | Split general collaboration into AI-FlowStation `/participate/`; move Crown Seat-specific material to Tecuani only after approval |
| Research `/research/` | Retain the route, rebuild around direct evidence links and a stricter status model |
| Untracked `docs/flow-operations.html` | Keep out of the public artifact unless separately reviewed as a deliberately public prototype; it is not a substitute for a public product demo |
| Placeholder legal/contact links | Remove until real destinations exist; never ship `href="#"` |

GitHub Pages cannot supply normal server-side 301 rules for this static setup. If redirects are needed, use a minimal HTML page with a canonical link, a normal visible link, and an accessible meta-refresh only after the destination is verified. Keep a custom 404 for everything else.

## 11. Information-architecture acceptance criteria

- [ ] Homepage hero names AI-FlowStation and its development-factory/orchestration role before any other initiative.
- [ ] The operator doctrine and one real primary CTA appear in the first viewport at 360 × 800 and 1440 × 900.
- [ ] The three initiatives have separate descriptions, destinations, and visual labels; no combined `×` master brand remains.
- [ ] MexiFLOW has a standalone industrial page and explicit safety/deployment boundaries.
- [ ] Tecuani has a separate deployment plan and is not canonically nested under Founding 50 on the AI-FlowStation site.
- [ ] Every navigation and footer link resolves to a real page, anchor, repository, or verified external property.
- [ ] No CTA claims registration, payment, login, API, or contact success without a tested operational service.
- [ ] Every public capability status maps to the taxonomy above and includes a source.
- [ ] Crown Seats never appear as securities, equity, guaranteed-return products, or investment opportunities.
- [ ] ALAS and institutional references use only approved, supported wording.
- [ ] Mobile and desktop expose equivalent content and actions.
- [ ] A visitor can reach GitHub, evidence, MexiFLOW, and the founder introduction in no more than three clicks from Home.
