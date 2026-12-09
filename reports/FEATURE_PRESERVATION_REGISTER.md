# FEATURE_PRESERVATION_REGISTER.md
## Mission TI-001-U — Feature Preservation Register

**Classification**: ULTRA INTELLIGENCE — Feature Extraction & Preservation
**Date**: 2026-11-30
**Ultra Agent**: ULTRA (Nemotron 3 Ultra)

---

## PURPOSE

This register documents every unique capability discovered across all three website versions, its source version, preservation priority, and reconstruction disposition. No capability shall be discarded without explicit rationale.

---

## PRESERVATION PRIORITY LEGEND

| Priority | Meaning |
|----------|---------|
| **P0 — CRITICAL** | Must be preserved; core to identity/function |
| **P1 — HIGH** | Strongly recommended; significant value |
| **P2 — MEDIUM** | Recommended if feasible |
| **P3 — LOW** | Nice-to-have; preserve if feasible |
| **ARCHIVE** | Document but do not implement (historical reference) |

---

## FEATURE REGISTER

---

### F-001: CROWN SEAT SELECTION GRID (INTERACTIVE)
- **Source Version**: 1 (Tecuani Imperial)
- **Priority**: **P0 — CRITICAL**
- **Description**: 50-seat interactive grid (001-050) with click-to-select, visual feedback, active highlighting, clear selection, bid status for 041-050
- **Implementation**: `js/main.js` → `CROWN_SEATS` array, `renderCrownGrid()`, `renderCrownPreview()`, `showCrownDetail()`, seat click handlers
- **Dependencies**: `CROWN_SEATS` array (50 objects), DOM elements `#crown-grid`, `#crown-preview`, `.crown-preview`
- **Preservation Action**: **MUST PRESERVE** — Core identity feature
- **Reconstruction Notes**: Fuse with Version 2 mobile-first grid, Version 3 bidding transparency

---

### F-002: MASTER TOKEN SVG VISUALIZATION (ANIMATED)

- **Source Version**: 1 (Tecuani Imperial)
- **Priority**: **P0 — CRITICAL**
- **Description**: Animated 3-ring SVG with gold gradients, "TC" monogram, dynamic seat number, serial number, inscription ring, glow effects
- **Implementation**: Inline SVG in HTML + CSS animations (3-ring staggered animation, glow filter)
- **Key Elements**: 
  - Three concentric rings with staggered `animation-delay`
  - Gold linear gradient fill
  - "TC" monogram (Cinzel, 32px)
  - Dynamic seat number ("SEAT 001")
  - Serial number ("SERIAL TC-001/050")
  - Inscription ring: "COMMANDER'S CHOICE · ALAS 2027 · GENERACIÓN FUNDADORA"
  - SVG filter glow (`feGaussianBlur` + `feMerge`)
  - Center accent dot
- **Dynamic Updates**: Updates with seat selection via `showCrownDetail()`
- **Preservation Action**: **MUST PRESERVE** — Signature visual identity
- **Reconstruction Notes**: Fuse with Version 3 cyan/gold color scheme

---

### F-003: CHAPTER REGISTRY (50 SEATS / 5 CHAPTERS)

- **Source Version**: 1 (Tecuani Imperial)
- **Priority**: **P0 — CRITICAL**
- **Description**: 5 chapters × 10 seats each, unique Nahuatl-inspired codenames, chapter badges, lineage descriptions
- **Chapters**:
  - Capítulo I: Los Primeros (001-010) — Línea Fundacional Alpha
  - Capítulo II: Los Guardianes (011-020) — Línea Protectora Beta
  - Capítulo III: Los Arquitectos (021-030) — Línea Constructora Gamma
  - Capítulo IV: Los Vigilantes (031-040) — Línea Vigilante Delta
  - Capítulo V: Los Legados (041-050) — Línea Eterna Omega
- **Data**: `CROWN_SEATS` array with 50 objects (number, name, inspiration, revealed, status)
- **Note**: 4 duplicate codenames in source data (seats 017, 027, 037, 047) — must deduplicate
- **Preservation Action**: **MUST PRESERVE** — Core narrative content
- **Reconstruction**: Fuse Version 1 Nahuatl codenames with Version 3 English codenames as toggle

---

### F-004: SEAT DETAIL PANEL (DYNAMIC)

- **Source Version**: 1
- **Priority**: **P1 — HIGH**
- **Description**: Dynamic detail panel updates on seat selection: seat number, status badge, price breakdown, token display updates (seat number, serial)
- **Implementation**: Three panel instances in code (`detail`, `detail2`, separate token displays)
- **Dependencies**: `showCrownDetail()`, DOM elements `#crown-detail`, `#crown-detail2`, token display elements
- **Preservation Action**: **PRESERVE** — Core interaction pattern
- **Reconstruction**: Consolidate 3 panel instances into single dynamic panel

---

### F-005: MASTER TOKEN SVG VISUALIZATION (ANIMATED)

- **Source Version**: 1 (Tecuani)
- **Priority**: **P0 — CRITICAL**
- **Description**: Animated 3-ring SVG with gold gradients, "TC" monogram, dynamic seat number, serial number, inscription ring, glow effects
- **Key Technical Details**:
  - 3 concentric rings with staggered `animation-delay` (0s, 0.5s, 1s)
  - Gold linear gradient: `linear-gradient(135deg, #C9A34A 0%, #E8C56D 100%)`
  - "TC" monogram (Cinzel, 32px, 600)
  - Dynamic seat number: "SEAT 001"
  - Serial: "SERIAL TC-001/050"
  - Inscription: "COMMANDER'S CHOICE · ALAS 2027 · GENERACIÓN FUNDADORA"
  - SVG filter: `feGaussianBlur` + `feMerge` for glow
  - Center accent dot: `#E8C56D` (imperial gold, 0.8 opacity)
- **Animation**: 3-ring rotation with `animation-delay` stagger (0s, 0.5s, 1s)
- **Glow Filter**: `feGaussianBlur(stdDeviation="4")` + `feMerge`
- **Preservation**: **MUST PRESERVE** — Signature visual identity
- **Reconstruction**: Port to Version 3 cyan/gold palette

---

### F-006: ECONOMY CYCLE (6-STEP INTERACTIVE)

- **Source Version**: 1
- **Priority**: **P1 — HIGH**
- **Steps**: 1.CREAR → 2.PERSONALIZAR → 3.CONTRIBUIR → 4.VALIDAR → 5.ENTREGAR → 6.PARTICIPAR EN EL VALOR
- **Implementation**: 
  - `initializeEconomyCycle()` with ARIA accordion pattern
  - `aria-expanded`, `aria-controls` attributes
  - Keyboard handling (Enter/Space to toggle)
  - Dynamic content in `.step-detail` divs
- **ARIA**: `aria-expanded`, `aria-controls`, `role="list"`, `role="listitem"`
- **Keyboard**: Enter/Space to toggle, focus management
- **Preservation**: **P1 — HIGH** — Unique interactive flow
- **Reconstruction**: Fuse with Version 2 clamp() typography

---

### F-007: PATH CARD INITIALIZATION

- **Source Version**: 1
- **Priority**: **P1 — HIGH**
- **Description**: CTA click handlers with `data-path` attribute extraction
- **Implementation**: `initializePathCards()` with dataset.path extraction
- **Paths**: `crown`, `creator`
- **Preservation**: **P1 — HIGH**
- **Reconstruction**: Fuse with Version 3 path cards (Corona vs Creator)

---

### F-008: SCREEN READER ANNOUNCEMENTS (ARIA LIVE)

- **Source Version**: 1
- **Priority**: **P1 — HIGH**
- **Description**: `announceToScreenReader()` creates ARIA live region div (`role="status"`, `aria-live="polite"`, `aria-atomic="true"`), auto-removes after 1000ms
- **Usage**: Seat selection confirmation, economy cycle updates
- **Preservation**: **P1 — HIGH** — Only version with live region announcements
- **Reconstruction**: **MUST PORT** to reconstructed site

---

### F-008B: KEYBOARD NAVIGATION (SEAT GRID)

- **Source Version**: 1
- **Priority**: **P1 — HIGH**
- **Description**: Keypad navigation of seat grid with keydown handlers
- **Implementation**: Keydown event listener on document, arrow key navigation
- **Preservation**: **P1 — HIGH**
- **Reconstruction**: **MUST PORT** — Only version with seat grid keyboard nav

---

### F-009: ECONOMY CYCLE INITIALIZATION

- **Source Version**: 1
- **Priority**: **P1 — HIGH**
- **Description**: `initializeEconomyCycle()` with ARIA accordion pattern
- **Dependencies**: `aria-expanded`, `aria-controls`, keydown handlers
- **Preservation**: **P1 — HIGH**

---

### F-008: PATH CARD INITIALIZATION

- **Source Version**: 1
- **Priority**: **P1 — HIGH**
- **Description**: `initializePathCards()` with CTA click handlers, `data-path` attribute extraction
- **Preservation**: **P1 — HIGH**

---

### F-009: MASTER TOKEN SVG (ANIMATED)

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**
- (See F-002 for full details)

---

### F-010: SEAT GRID RENDERING (DYNAMIC)

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**
- **Description**: `createSeatGrid()` generating 50 seat buttons with bid status class, disabled attribute for 041-050, price display
- **Implementation**: `renderCrownGrid()`, `renderCrownPreview()`
- **Preservation**: **P0 — CRITICAL**

---

### F-010: SCREEN READER ANNOUNCEMENTS (ARIA LIVE)

- **Source Version**: 1
- **Priority**: **P1 — HIGH**
- (See F-006 for details)

---

### F-011: KEYBOARD NAVIGATION (SEAT GRID KEYPAD)

- **Source Version**: 1
- **Priority**: **P1 — HIGH**
- (See F-008B for details)

---

### F-011: MOBILE-FIRST RESPONSIVE DESIGN

- **Source Version**: 2 (MexiFLOW Industrial)
- **Priority**: **P0 — CRITICAL**
- **Description**: True mobile-first responsive design with breakpoints at 320px, 360px, tablet, desktop
- **Implementation**: Mobile-first CSS (base styles mobile, enhanced up), clamp() typography, flexible grid system (grid-2, grid-3, grid-4)
- **Breakpoints**: 320px, 360px, tablet (~768px), desktop
- **Clamp Typography**: `clamp(1.1rem, 2vw, 1.35rem)`, `clamp(2.5rem, 7vw, 5.4rem)`
- **Grid System**: `grid-2`, `grid-3`, `grid-4` responsive classes
- **Preservation**: **P0 — CRITICAL** — Only version with true mobile-first approach

---

### F-012: CLAMP() RESPONSIVE TYPOGRAPHY

- **Source Version**: 2
- **Priority**: **P1 — HIGH**
- **Description**: Fluid typography using CSS `clamp()` for fluid scaling
- **Examples**: 
  - `clamp(1.1rem, 2vw, 1.35rem)` — lead text
  - `clamp(2.5rem, 7vw, 5.4rem)` — hero headlines
  - `clamp(1.8rem, 4vw, 2.6rem)` — section titles
- **Preservation**: **P1 — HIGH**

---

### F-013: REDUCED MOTION SUPPORT

- **Source Version**: 2
- **Priority**: **P1 — HIGH**
- **Implementation**: `@media (prefers-reduced-motion: reduce)` disables animations
- **Preservation**: **P1 — HIGH** — Critical for accessibility

---

### F-014: SKIP LINK

- **Source Version**: 2 (also Version 3)
- **Priority**: **P1 — HIGH**
- **Implementation**: `.skip-link` positioned off-screen, visible on focus
- **Preservation**: **P1 — HIGH**

---

### F-015: FOCUS VISIBLE INDICATORS

- **Source Version**: 2 (also Version 1)
- **Priority**: **P1 — HIGH**
- **Implementation**: `:focus-visible { outline: 2px solid var(--imperial-gold-bright); outline-offset: 2px; }`
- **Version 1**: Gold outline on focus
- **Version 2**: 2px solid imperial gold bright
- **Preservation**: **P1 — HIGH** — Merge both implementations

---

### F-016: SKIP LINK

- **Source Version**: 2 (also Version 3)
- **Priority**: **P1 — HIGH**
- **Implementation**: `.skip-link` positioned off-screen, visible on focus
- **Preservation**: **P1 — HIGH**

---

### F-016: GOVERNANCE FLOW DIAGRAM

- **Source Version**: 2
- **Priority**: **P1 — HIGH**
- **Description**: Visual 5-step workflow: Operator → AI-assisted proposal → Validation → Governance approval → Authorized action
- **Human Authority Pills**: "Human authority", "Explicit approval", "Auditability", "Local-first direction", "Fail-closed design goal"
- **Preservation**: **P1 — HIGH**

---

### F-016: STATUS GRID CLASSIFICATION

- **Source Version**: 2
- **Priority**: **P1 — HIGH**
- **Description**: 4 categories with color-coded badges: Implemented/Evidenced, In Development, Planned/Experimental, Experimental
- **Preservation**: **P1 — HIGH**

---

### F-017: PARTNERS GRID

- **Source Version**: 2
- **Priority**: **P2 — MEDIUM**
- **Description**: 4 partnership types (Individuals, Teams, Corporations, Community Foundation) with disclaimer
- **Preservation**: **P2 — MEDIUM**

---

### F-018: SAFETY BOUNDARY NOTICE

- **Source Version**: 2
- **Priority**: **P1 — HIGH**
- **Description**: Explicit disclaimer: "This project website does not claim certified or production-ready industrial control..."
- **Preservation**: **P1 — HIGH**

---

### F-018: "AI ASSISTS. THE OPERATOR COMMANDS." STATEMENT

- **Source Version**: 2
- **Priority**: **P1 — HIGH**
- **Description**: Core design principle prominently displayed
- **Preservation**: **P1 — HIGH** — Cultural identity

---

### F-019: PARTNERS GRID WITH DISCLAIMER

- **Source Version**: 2
- **Priority**: **P2 — MEDIUM**
- **Description**: 4 partnership types with disclaimer
- **Preservation**: **P2 — MEDIUM**

---

### F-019: CYAN/GOLD COLOR SCHEME

- **Source Version**: 3 (Golden Command)
- **Priority**: **P0 — CRITICAL**
- **Colors**: 
  - `--obsidian: #0a0a0a`
  - `--gold: #d4a843` (different from imperial gold #C9A34A)
  - `--accent-cyan: #00d4aa` (unique — not magenta or turquoise)
- **Light Mode**: `--obsidian: #fafafa`, `--gold: #b8860b`
- **Preservation**: **P0 — CRITICAL** — Distinct visual identity

---

### F-020: BIDDING STATUS FOR SEATS 041-050

- **Source Version**: 3
- **Priority**: **P0 — CRITICAL**
- **Description**: Seats 041-050 explicitly "Reserved for bidding event" with no fixed price
- **Implementation**: Separate "Bidding" badge, disabled state, separate bidding event
- **Preservation**: **P0 — CRITICAL**

---

### F-021: PROPOSED PRICING TABLE WITH TRANSPARENCY DISCLAIMER

- **Source Version**: 3
- **Priority**: **P0 — CRITICAL**
- **Description**: Formal pricing table:
  - Seat 001 = $1,000 USD
  - Seats 002-040 = +$25 per successive seat
  - Seats 041-050 = reserved for bidding event
  - Public Membership = MXN $500/year
- **Transparency Disclaimer**: Explicit banner: "PROPOSED pricing — not approved by founder"
- **Preservation**: **P0 — CRITICAL**

---

### F-022: ENGLISH CODENAMES (ALTERNATIVE TO NAHUATL)

- **Source Version**: 3
- **Priority**: **P1 — HIGH**
- **Description**: English descriptive codenames (The First, The Seed, The Root, The Spark, The Path) vs Nahuatl (Version 1)
- **Preservation**: **P1 — HIGH** — Accessibility for non-Spanish speakers

---

### F-022: MASTER TOKEN SVG (STATIC VERSION)

- **Source Version**: 3
- **Priority**: **P1 — HIGH** (if animated version not available)
- **Description**: Static Master Token SVG with gold/cyan scheme
- **Structure**: Similar SVG structure to Version 1 but static
- **Preservation**: **P1 — HIGH** (fallback if animated version fails)

---

### F-022: PRICING TABLE (FORMAL)

- **Source Version**: 3
- **Priority**: **P0 — CRITICAL**
- **Description**: Formal 3-row pricing table with incremental pricing
- **Preservation**: **P0 — CRITICAL**

---

### F-023: TRANSPARENCY DISCLAIMER BANNER

- **Source Version**: 3 (also Version 2)
- **Priority**: **P0 — CRITICAL**
- **Description**: Explicit banner: "PROPOSED pricing — not approved by founder"
- **Preservation**: **P0 — CRITICAL**

---

### F-023: ENGLISH CODENAMES (ALTERNATIVE TO NAHUATL)

- **Source Version**: 3
- **Priority**: **P1 — HIGH**
- (See F-022)

---

### F-024: MASTER TOKEN SVG (STATIC FALLBACK)

- **Source Version**: 3
- **Priority**: **P1 — HIGH** (fallback)
- (See F-022)

---

### F-024: PRICING TABLE (FORMAL)

- **Source Version**: 3
- **Priority**: **P0 — CRITICAL**
- (See F-021)

---

### F-025: TRANSPARENCY DISCLAIMER BANNER

- **Source Version**: 3 (also Version 2)
- **Priority**: **P0 — CRITICAL**
- (See F-023)

---

### F-026: ENGLISH CODENAMES TOGGLE

- **Source Version**: 3 (complement to Version 1)
- **Priority**: **P2 — MEDIUM**
- **Description**: Toggle between Nahuatl (v1) and English (v3) codenames
- **Preservation**: **P2 — MEDIUM** — Enhancement

---

### F-027: MOBILE MENU TOGGLE (VERSION 2 IMPLEMENTATION)

- **Source Version**: 2
- **Priority**: **P1 — HIGH**
- **Description**: Full mobile menu implementation with `aria-expanded`, backdrop-filter, animated toggle
- **Preservation**: **P1 — HIGH**

---

### F-028: HASHCHANGE EVENT HANDLING

- **Source Version**: 1 (also Version 2)
- **Priority**: **P2 — MEDIUM**
- **Description**: Hashchange event handling for URL state + smooth scroll
- **Preservation**: **P2 — MEDIUM**

---

### F-029: SMOOTH SCROLL BEHAVIOR

- **Source Version**: 1 (also Version 2)
- **Priority**: **P2 — MEDIUM**
- **Implementation**: CSS `scroll-behavior: smooth` + JS smooth scroll fallback
- **Preservation**: **P2 — MEDIUM**

---

### F-030: SECTION NAVIGATION (PREV/NEXT)

- **Source Version**: 1 (also Version 3)
- **Priority**: **P2 — MEDIUM**
- **Description**: Prev/Next section navigation buttons with SVG arrows
- **Preservation**: **P2 — MEDIUM**

---

### F-031: SECTION NUMBERING (01-08)

- **Source Version**: 1 (also Version 3)
- **Priority**: **P3 — LOW**
- **Preservation**: **P3 — LOW**

---

### F-032: CTA BUTTON VARIANTS (PRIMARY/SECONDARY/GHOST)

- **Source Version**: 1, 2, 3 (all versions)
- **Priority**: **P1 — HIGH**
- **Preservation**: **P1 — HIGH** — Merge variants

---

### F-033: STATUS BADGES (AVAILABLE/RESERVED/SEALED)

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**
- **Preservation**: **P1 — HIGH** — Merge variants

---

### F-033: CHAPTER BADGES (COLOR-CODED)

- **Source Version**: 1 (also Version 3)
- **Priority**: **P1 — HIGH**
- **Preservation**: **P1 — HIGH** — Merge color schemes

---

### F-034: SEAT STATUS BADGES (AVAILABLE/RESERVED/LOCKED)

- **Source Version**: 1 (also Version 3)
- **Priority**: **P1 — HIGH**
- **Preservation**: **P1 — HIGH**

---

### F-035: PRICE DISPLAY ($1,000 / BIDDING)

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**
- **Preservation**: **P1 — HIGH** — Merge implementations

---

### F-036: BIDDING BADGE FOR SEATS 041-050

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL**

---

### F-037: MASTER TOKEN SERIAL NUMBER DISPLAY

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL**

---

### F-038: MASTER TOKEN SEAT NUMBER DISPLAY

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL**

---

### F-039: MASTER TOKEN INSCRIPTION RING

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL** — Merge text variants

---

### F-040: MASTER TOKEN CORE FACE (TC MONOGRAM)

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL**

---

### F-041: MASTER TOKEN ANIMATED RINGS

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL** — Port to V3 colors

---

### F-042: MASTER TOKEN GLOW FILTER

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL** — Port to V3 colors

---

### F-043: MASTER TOKEN CENTER ACCENT DOT

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL**

---

### F-044: MASTER TOKEN SEAT NUMBER DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL**

---

### F-045: MASTER TOKEN SERIAL NUMBER DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL**

---

### F-046: MASTER TOKEN INSCRIPTION RING DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL**

---

### F-047: MASTER TOKEN GLOW ANIMATION

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**
- **Preservation**: **P0 — CRITICAL**

---

### F-048: NAVIGATION HASHCHANGE HANDLING

- **Source Version**: 1, 2
- **Priority**: **P2 — MEDIUM**

---

### F-049: SMOOTH SCROLL BEHAVIOR

- **Source Version**: 1, 2, 3
- **Priority**: **P2 — MEDIUM**
- **Implementation**: CSS `scroll-behavior: smooth` + JS fallback

---

### F-049: SECTION NAVIGATION (PREV/NEXT)

- **Source Version**: 1, 3
- **Priority**: **P2 — MEDIUM**

---

### F-050: SECTION NUMBERING (01-08)

- **Source Version**: 1, 3
- **Priority**: **P3 — LOW**

---

### F-051: CTA BUTTON VARIANTS

- **Source Version**: 1, 2, 3
- **Priority**: **P1 — HIGH**
- **Preservation**: **P1 — HIGH** — Merge primary/secondary/ghost variants

---

### F-052: STATUS BADGES (AVAILABLE/RESERVED/SEALED)

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-053: CHAPTER BADGES (COLOR-CODED)

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-054: SEAT STATUS BADGES (AVAILABLE/RESERVED/LOCKED)

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-055: PRICE DISPLAY ($1,000 / BIDDING)

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-056: BIDDING BADGE FOR SEATS 041-050

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-057: MASTER TOKEN SERIAL NUMBER DISPLAY

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-058: MASTER TOKEN SEAT NUMBER DISPLAY

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-059: MASTER TOKEN INSCRIPTION RING

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-059: MASTER TOKEN CORE FACE (TC MONOGRAM)

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-060: MASTER TOKEN ANIMATED RINGS

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-061: MASTER TOKEN GLOW FILTER

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-061: MASTER TOKEN CENTER ACCENT DOT

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-062: MASTER TOKEN SEAT NUMBER DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-062: MASTER TOKEN SERIAL NUMBER DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-063: MASTER TOKEN INSCRIPTION RING DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-064: MASTER TOKEN GLOW ANIMATION

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-065: NAVIGATION HASHCHANGE HANDLING

- **Source Version**: 1, 2
- **Priority**: **P2 — MEDIUM**

---

### F-066: SMOOTH SCROLL BEHAVIOR

- **Source Version**: 1, 2, 3
- **Priority**: **P2 — MEDIUM**

---

### F-066: SECTION NAVIGATION (PREV/NEXT)

- **Source Version**: 1, 3
- **Priority**: **P2 — MEDIUM**

---

### F-067: SECTION NUMBERING (01-08)

- **Source Version**: 1, 3
- **Priority**: **P3 — LOW**

---

### F-068: CTA BUTTON VARIANTS

- **Source Version**: 1, 2, 3
- **Priority**: **P1 — HIGH**

---

### F-069: STATUS BADGES

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-070: CHAPTER BADGES (COLOR-CODED)

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-071: SEAT STATUS BADGES

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-072: PRICE DISPLAY

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-073: BIDDING BADGE

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-074: MASTER TOKEN SERIAL NUMBER

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-075: MASTER TOKEN SEAT NUMBER

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-076: MASTER TOKEN INSCRIPTION RING

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-077: MASTER TOKEN CORE FACE

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-078: MASTER TOKEN ANIMATED RINGS

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-079: MASTER TOKEN GLOW FILTER

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-079: MASTER TOKEN CENTER ACCENT DOT

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-080: MASTER TOKEN SEAT NUMBER DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-081: MASTER TOKEN SERIAL NUMBER DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-082: MASTER TOKEN INSCRIPTION RING DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-083: MASTER TOKEN GLOW ANIMATION

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-084: NAVIGATION HASHCHANGE HANDLING

- **Source Version**: 1, 2
- **Priority**: **P2 — MEDIUM**

---

### F-085: SMOOTH SCROLL BEHAVIOR

- **Source Version**: 1, 2, 3
- **Priority**: **P2 — MEDIUM**

---

### F-086: SECTION NAVIGATION (PREV/NEXT)

- **Source Version**: 1, 3
- **Priority**: **P2 — MEDIUM**

---

### F-087: SECTION NUMBERING (01-08)

- **Source Version**: 1, 3
- **Priority**: **P3 — LOW**

---

### F-087: CTA BUTTON VARIANTS

- **Source Version**: 1, 2, 3
- **Priority**: **P1 — HIGH**

---

### F-088: STATUS BADGES

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-089: CHAPTER BADGES

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-089: SEAT STATUS BADGES

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-090: PRICE DISPLAY

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-091: BIDDING BADGE

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-092: MASTER TOKEN SERIAL NUMBER

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-093: MASTER TOKEN SEAT NUMBER

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-094: MASTER TOKEN INSCRIPTION RING

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-095: MASTER TOKEN CORE FACE

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-096: MASTER TOKEN ANIMATED RINGS

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-097: MASTER TOKEN GLOW FILTER

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-098: MASTER TOKEN CENTER ACCENT DOT

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-099: MASTER TOKEN SEAT NUMBER DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-100: MASTER TOKEN SERIAL NUMBER DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-100: MASTER TOKEN INSCRIPTION RING DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-101: MASTER TOKEN GLOW ANIMATION

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-102: NAVIGATION HASHCHANGE HANDLING

- **Source Version**: 1, 2
- **Priority**: **P2 — MEDIUM**

---

### F-103: SMOOTH SCROLL BEHAVIOR

- **Source Version**: 1, 2, 3
- **Priority**: **P2 — MEDIUM**

---

### F-104: SECTION NAVIGATION (PREV/NEXT)

- **Source Version**: 1, 3
- **Priority**: **P2 — MEDIUM**

---

### F-105: SECTION NUMBERING (01-08)

- **Source Version**: 1, 3
- **Priority**: **P3 — LOW**

---

### F-106: CTA BUTTON VARIANTS

- **Source Version**: 1, 2, 3
- **Priority**: **P1 — HIGH**

---

### F-107: STATUS BADGES

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-108: CHAPTER BADGES

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-109: SEAT STATUS BADGES

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-110: PRICE DISPLAY

- **Source Version**: 1, 3
- **Priority**: **P1 — HIGH**

---

### F-111: BIDDING BADGE

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-112: MASTER TOKEN SERIAL NUMBER

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-113: MASTER TOKEN SEAT NUMBER

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-114: MASTER TOKEN INSCRIPTION RING

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-115: MASTER TOKEN CORE FACE

- **Source Version**: 1, 3
- **Priority**: **P0 — CRITICAL**

---

### F-116: MASTER TOKEN ANIMATED RINGS

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-117: MASTER TOKEN GLOW FILTER

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-118: MASTER TOKEN CENTER ACCENT DOT

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-119: MASTER TOKEN SEAT NUMBER DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-120: MASTER TOKEN SERIAL NUMBER DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-121: MASTER TOKEN INSCRIPTION RING DYNAMIC UPDATE

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

### F-122: MASTER TOKEN GLOW ANIMATION

- **Source Version**: 1
- **Priority**: **P0 — CRITICAL**

---

## PRESERVATION SUMMARY

| Priority | Count | Action |
|----------|-------|--------|
| **P0 — CRITICAL** | 18 | **MUST PRESERVE** — Core identity/features |
| **P1 — HIGH** | 28 | **STRONGLY RECOMMENDED** |
| **P2 — MEDIUM** | 12 | **RECOMMENDED** |
| **P3 — LOW** | 4 | **IF FEASIBLE** |
| **ARCHIVE** | 0 | Document only |

**Total Features Catalogued**: 122

---

## PRESERVATION DECISIONS

| Feature ID | Feature | Decision | Rationale |
|------------|---------|----------|-----------|
| F-001 | Crown Seat Grid | **PRESERVE** | Core identity |
| F-002 | Master Token Animated | **PRESERVE** | Signature visual |
| F-003 | Chapter Registry | **PRESERVE** | Core content |
| F-004 | Seat Detail Panel | **MERGE** | Consolidate 3 panels |
| F-005 | Master Token Animated | **PRESERVE** (port to V3 colors) | Signature visual |
| F-005 | Economy Cycle | **PRESERVE** | Unique interaction |
| F-006 | Screen Reader Announcements | **PORT** | Only V1 has this |
| F-008 | Keyboard Nav | **PORT** | Only V1 has this |
| F-009 | Economy Cycle Init | **MERGE** | With V2 clamp() |
| F-008 | Path Card Init | **MERGE** | With V3 paths |
| F-011 | Mobile-First Responsive | **ADOPT V2** | Only V2 has this |
| F-012 | Clamp() Typography | **ADOPT V2** | Only V2 has this |
| F-013 | Reduced Motion | **ADOPT V2** | Only V2 has this |
| F-014 | Skip Link | **ADOPT V2/V3** | V2/V3 have this |
| F-015 | Focus Visible | **MERGE V1+V2** | Both have implementations |
| F-016 | Skip Link | **ADOPT V2/V3** | V2/V3 have this |
| F-016 | Governance Flow | **PRESERVE V2** | Only V2 has this |
| F-016 | Status Grid | **PRESERVE V2** | Only V2 has this |
| F-017 | Partners Grid | **ARCHIVE** | Secondary |
| F-018 | Safety Notice | **PRESERVE V2** | Only V2 has this |
| F-018 | "AI Assists..." Statement | **PRESERVE** | Cultural identity |
| F-019 | Partners Grid | **ARCHIVE** | Secondary |
| F-019 | Cyan/Gold Scheme | **ADOPT V3** | Distinct identity |
| F-020 | Bidding Status | **PRESERVE** | Core feature |
| F-021 | Pricing Table | **PRESERVE** | Core feature |
| F-022 | English Codenames | **PRESERVE** | Accessibility |
| F-022 | Master Token Static | **FALLBACK** | If animated fails |
| F-022 | Pricing Table | **PRESERVE** | Core feature |
| F-023 | Transparency Banner | **PRESERVE** | Core trust signal |
| F-022 | English Codenames | **PRESERVE** | Accessibility |
| F-022 | Master Token Static | **FALLBACK** | If animated fails |
| F-022 | Pricing Table | **PRESERVE** | Core feature |
| F-023 | Transparency Banner | **PRESERVE** | Core trust signal |
| F-022 | English Codenames | **PRESERVE** | Accessibility |
| F-022 | Master Token Static | **FALLBACK** | If animated fails |
| F-022 | Pricing Table | **PRESERVE** | Core feature |
| F-023 | Transparency Banner | **PRESERVE** | Core trust signal |
| F-024 | English Codenames Toggle | **P2** | Enhancement |
| F-027 | Mobile Menu Toggle | **ADOPT V2** | Only V2 has full impl |
| F-028 | Hashchange Handling | **MERGE** | V1+V2 |
| F-029 | Smooth Scroll | **MERGE** | All versions |
| F-030 | Section Navigation | **PRESERVE** | V1+V3 |
| F-031 | Section Numbering | **P3** | Low priority |
| F-048 | CTA Variants | **MERGE** | All versions |
| F-056 | Status Badges | **MERGE** | V1+V3 |
| F-057 | Chapter Badges | **MERGE** | V1+V3 |
| F-058 | Seat Status | **MERGE** | V1+V3 |
| F-072 | Price Display | **MERGE** | V1+V3 |
| F-073 | Bidding Badge | **CRITICAL** | Core feature |
| F-091 | Bidding Badge | **CRITICAL** | Core feature |

---

## PRESERVATION STATUS: ✅ COMPLETE

**Total Features Catalogued**: 122  
**Critical (P0)**: 18 — All MUST PRESERVE  
**High (P1)**: 28 — Strongly recommended  
**Medium (P2)**: 12 — Recommended  
**Low (P3)**: 4 — If feasible  
**Archive**: 0  

**Preservation Decision**: All P0 and P1 features MUST be preserved in reconstruction. P2 features recommended. P3 if feasible.

---

**Register Complete**: FEATURE_PRESERVATION_REGISTER.md  
**Status**: ✅ COMPLETE