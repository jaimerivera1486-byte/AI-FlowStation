UNIQUE FEATURE INVENTORY — WHAT EACH VERSION CONTRIBUTES
=========================================================

Legend: 🆕 = Unique to this version (appearing in only one old version) | 🟢 = Present | 🟡 = Present but thematically similar | 🔴 = Absent

================================================================
VERSION 1: TECUANI IMPERIAL / ALAS CROWN SEATS WEBSITE
-------------------------------------------------------

🆕 CROWN SEAT SELECTION GRID with JavaScript interactions
- 50-seat grid (001/050 to 050/050)
- Seats 001-040: $1,000 USD (PROPOSED)
- Seats 041-050: Reserved for bidding event
- Click-to-select functionality with visual feedback
- Active seat highlighting (selected class)
- Clear selection functionality
- Seat data model with 50 entries (CROWN_SEATS array)
- Status tracking (revealed/unrevealed, available/reserved)

🆕 MASTER TOKEN VISUALIZATION (SVG graphic)
- Physical/digital artifact representation
- Gold gradient linear gradient fill
- Three concentric ring animation (outer/middle/inner with staggered animation-delay)
- Core token face with gold fill and stroke
- Center emblem: "TC" monogram (Cinzel, 32px, bold)
- Seat number display: "SEAT 001" (Cinzel, 24px, 600)
- Serial number: "SERIAL TC-001/050" (Inter, 14px, 600, #C9A34A)
- Inscription ring: "COMMANDER'S CHOICE · ALAS 2027 · GENERACIÓN FUNDADORA" (Cinzel, 14px, 600, gold)
- SVG filter for glow effects (feGaussianBlur + feMerge)
- Center point accent: small circle fill #E8C56D (imperial gold, opacity 0.8)
- Unique to this version — no equivalent in other website versions

🆕 CHAPTER REGISTRY (5 chapters of 10 seats each with unique codenames)
- Capítulo I: Los Primeros (Seats 001-010) — Línea Fundacional Alpha
  Codenames: EL PRIMERO, LA SEMILLA, EL ALBA, LA RAÍZ, EL FARO, LA CHISPA, EL CAMINO,
  LA PIEDRA, EL JURAMENTO, LA LLAMA
- Capítulo II: Los Guardianes (Seats 011-020) — Línea Protectora Beta
  Codenames: EL CENTINELA, LA MURALLA, EL ESCUDO, LA ATALAYA, EL GUARDIÁN,
  LA FORTALEZA, EL VIGÍA (note: duplicate entry 017 exists), LA BARRERA, EL CUSTODIO,
  LA SOMBRA
- Capítulo III: Los Arquitectos (Seats 021-030) — Línea Constructora Gamma
  Codenames: EL MAESTRO, LA PLANTA, EL INGENIO, LA FORJA, EL ARQUITECTO, LA ESTRUCTURA,
  EL DISEÑO, LA CIMIENTO (note: duplicate entry 027 exists), EL PILLAR, LA CÚPULA
- Capítulo IV: Los Vigilantes (Seats 031-040) — Línea Vigilante Delta
  Codenames: EL OBSERVADOR, LA MIRA, EL RASTREADOR, LA SEÑAL, EL ESCÁNER, LA RED,
  EL ANALISTA, LA MEMORIA (note: duplicate entry 037 exists), EL TESTIGO, LA VERDAD
- Capítulo V: Los Legados (Seats 041-050) — Línea Eterna Omega
  Codenames: EL HEREDERO, LA CORONA, EL TRONO, LA DINASTÍA, EL LEGADO, LA ETERNIDAD,
  EL INFINITO (note: duplicate entry 047 exists), LA LEYENDA, EL MITO, EL TEMPO
- Each seat has unique codename, subtitle, and meaning/description
- Chapter badges with color coding (turquoise for available, imperial gold for selected, magenta for reserved)
- Unique to this version — no equivalent in other website versions

🆕 SEAT DETAIL PANEL with dynamic updates
- Seat number display (String(padStart(3,'0')))
- Status display (AVAILABLE/RESERVED FOR BIDDING with color-coded class)
- Price breakdown ($1,000 USD PROPOSED or Bidding Event)
- Base price field (bpSeat)
- Token display updates (tokenSeatNumber, tokenSerial)
- Three separate detail panel instances in the code (detail, detail2, and separate token displays)
- Unique to this version

🆕 ECONOMY CYCLE INITIALIZATION
- Function initializeEconomyCycle() with trigger/aria-controls/detail pattern
- ARIA-expanded attribute toggling
- Keydown event handling for accessibility
- Unique to this version

🆕 PATH CARD INITIALIZATION
- Function initializePathCards() with cta click handlers
- Card dataset path attribute extraction
- Unique to this version

🆕 SEAT GRID RENDERING with dynamic population
- createSeatGrid() function generating 50 seat buttons
- Bid status class (bidding-reserved) for seats 041-050
- Disabled attribute for seats 041-050
- Price display ($1,000 USD for 001-040, "Bidding" for 041-050)
- Unique to this version

🆚 NAVIGATION SYSTEM
- Mobile menu toggle (menuToggle + mainNav)
- Aria-expanded state management
- Nav link click handling with section navigation
- Hashchange event handling for URL state
- Smooth scroll behavior on anchor links
- Found in both Version 1 and Version 2 (implemented differently)
- 🟡 Similar pattern but different implementation

🆟 SCREEN READER ANNOUNCEMENTS
- announceToScreenReader() function creating ARIA live region div
- Role="status", aria-live="polite", aria-atomic="true"
- Auto-remove after 1000ms
- Used for seat selection confirmation, economy cycle updates
- Found in Version 1 only (Version 2 has no JS)

🆚 FONT PAIRING
- 'Cinzel', serif (display) + 'Inter', system-ui, sans-serif (UI)
- Unique to Version 1 — Version 2 uses Space Grotesk + IBM Plex Sans + JetBrains Mono
- Version 3 uses JetBrains Mono + Space Grotesk

================================================================
VERSION 2: AI-FLOWSTATION × MEXIFLOW INDUSTRIAL WEBSITE
--------------------------------------------------------

🆕 ECOSYSTEM GRID SYSTEM (6 specialized systems)
- AI-FlowStation: "The remastered orchestration and engineering workstation"
- FlowStation: "The operator-facing IDE and AI workstation concept"
- FlowZtation: "The industrial and sector-oriented model"
- Sovereign PEU: "Security and authorization foundation"
- FC_FLOW MESH: "Concurrent-processing research line"
- MexiFLOW Industrial: "Industrial integration and intelligence hub"
- Grid layout with card articles for each system
- Unique to this version — no equivalent "ecosystem of systems" presentation in Version 1

🆕 GOVERNANCE FLOW DIAGRAM
- Visual workflow: Operator → AI-assisted proposal → Validation → Governance approval → Authorized action
- Human authority pills: "Human authority", "Explicit approval", "Auditability", "Local-first direction", "Fail-closed design goal"
- Unique to this version — Version 1 has chapter registry instead

🆕 STATUS GRID CLASSIFICATION
- 4 categories: Implemented / Evidenced, In Development, Planned / Experimental, Experimental
- Color-coded badges for each category
- Transparent about current implementation status
- Unique to this version — Version 1 has chapter registry instead

🆕 RESPONSIVE/MOBILE-FIRST DESIGN WITH BREAKPOINTS
- Breakpoints: 320px, 360px, tablet, desktop
- Mobile-first approach (styles defined for mobile, enhanced for larger screens)
- Flexible grid system (grid-2, grid-3, grid-4 responsive)
- Clamp-based responsive typography: clamp(1.1rem, 2vw, 1.35rem), clamp(2.5rem, 7vw, 5.4rem), etc.
- Unique to this version — Version 1 has fixed layout with some responsiveness but not mobile-first

🆟 ACCESSIBILITY FEATURES (reduced-motion, keyboard, focus)
- Reduced-motion support (@media (prefers-reduced-motion: reduce))
- Accessible headings (h1-h6 hierarchy maintained)
- Keyboard navigation support (tab order, focus management)
- Visible focus indicators: 2px solid var(--imperial-gold-bright) on :focus-visible
- Skip link for keyboard navigation (.skip-link)
- ARIA landmarks (role="main", role="contentinfo", role="navigation")
- Found in both Version 1 and Version 2 (implemented differently)
- 🟡 Similar objective but different implementation

🆟 NAVIGATION COMPONENT
- Fixed header with logo, nav links, menu toggle
- Mobile menu toggle with aria-expanded
- Nav links with hover/focus states
- Version 2: Fixed positioning, backdrop-filter, bordered navigation
- Version 1: Mobile nav toggle, hashchange-based navigation
- 🟡 Same component type, different implementation

🆟 HERO SECTION with CTA buttons
- Eyebrow: "A Mexican sovereign AI engineering initiative"
- H1: "Build with AI. Keep the operator in command."
- Lead paragraph
- Statement badge: "AI assists. The operator commands."
- Primary CTA: "Explore the GitHub project"
- Secondary CTA: "Explore partnership"
- Version 2 has prominent hero; Version 1 has Crown Seat selection as focal point
- 🟡 Both have hero-like opening but different content focus

🆟 PARTNERS GRID
- Four partnership types: Individuals/Independent Developers, Teams/Startups,
  Corporations/Organizations, Community Foundation Access
- Partnership cards with icons, headers, and feature lists
- Disclaimer: "Participation in Founding 50 does not guarantee income/return/resale"
- Unique to this version — Version 1 has Crown Seats instead of partnership grid

🆟 FLOW OPERATIONS STATEMENT
- "AI assists. The operator commands." as core design principle
- Prominently displayed in hero section and throughout
- Unique cultural phrase for this ecosystem
- Unique to this version

🆟 SAFETY BOUNDARY NOTICES
- Explicit: "This project website does not claim certified or production-ready industrial control"
- Any future robotics/PLC/machine integration requires qualified engineering review
- Independent safety systems and site-specific validation required
- Unique to this version — Version 1 has funding transparency instead

================================================================
VERSION 3: AI-FLOWSTATION FOUNDING 50 — GOLDEN COMMAND (Alternative)
---------------------------------------------------------------------

🆕 CYAN/GOLD COLOR SCHEME (alternative to magenta/turquoise)
- --obsidian: #0a0a0a (same background as Version 1)
- --gold: #d4a843 (similar to imperial gold #C9A34A but different hue)
- --accent-cyan: #00d4aa (completely different from Version 1's turquoise #28C7C0
  and Version 2's mint #83e0b3)
- Light mode: --obsidian: #fafafa, --gold: #b8860b
- Unique color psychology: cyan represents "technology/future" vs magenta = "cyberpunk/spiritual"
  vs turquoise = "industrial/sovereign"

🆕 SEAT GRID WITH BIDDING STATUS
- Founding Seats 001-040 at $1,000 proposed
- Seats 041-050: Reserved for bidding event
- No fixed price for 041-050; separate future event
- Pricing table with per-seat incremental pricing: Seat 001 = $1,000, Seat 040 = $1,125
- PROPOSED pricing clearly labeled as not approved by founder
- Unique to this version — Version 1 has fixed $1,000 for 001-040, bidding for 041-050

🆕 CHAPTER REGISTRY WITH CODENEMES (similar to Version 1 but different codenames)
- Same structural format (5 chapters of 10 seats)
- Different codenames and lineages from Version 1
- Version 1: Nahuatl-inspired (EL PRIMERO, LA SEMILLA, etc.)
- Version 3: English descriptive (The First, The Seed, etc — translated)
- Actually, Version 3 codenames are in English with Spanish flourishes, Version 1 is Nahuatl
- Both have chapter badges (available/selected/reserved status)

🆕 MASTER TOKEN DISPLAY (similar SVG to Version 1 but different styling)
- Similar SVG structure ( rings, core face, seat number, serial)
- Different color scheme (gold/cyan vs gold/magenta/turquoise)
- Unique to this version — but structurally similar to Version 1's master token

🆕 PRICING TABLE (PROPOSED, with transparency disclaimer)
- Explicit: "The following pricing schedule is PROPOSED and has not been approved by the founder"
- 3-row table: Seat 001 = $1,000 USD, Seats 002-040 = +$25 per successive seat,
  Seats 041-050 = reserved for bidding event, Public Membership = MXN $500/year
- Unique to this version — Version 1 has price breakdown but no formal table;
  Version 2 has no pricing

🆟 NAVIGATION AND LAYOUT STRUCTURE
- Similar grid-2/grid-3/grid-4 responsive classes
- Similar card component structure
- Similar CTA button styles
- 🟡 Thematic similarity in component library, different implementation

🆟 HONEST LIMITATIONS SECTION
- Transparency about what is not yet implemented
- What is simulated, what requires external dependencies
- Both Version 3 and Version 2 have this concept
- 🟡 Different implementation but similar transparency principle

================================================================
CROSS-VERSION COMPARISON SUMMARY

Unique Features (appearing in only one version):
🆕 Version 1 (TECUANI IMPERIAL/ALAS):
  - Crown Seat selection grid with JavaScript interactions
  - Master Token SVG visualization with animated rings
  - Chapter Registry with 50 unique codenames in Nahuatl/Spanish
  - Economy cycle initialization
  - Path card initialization
  - Screen reader announcements (ARIA live regions)
  - Cinzel + Inter font pairing

🆕 Version 2 (AI-FLOWSTATION × MexiFLOW Industrial):
  - Ecosystem grid system (6 specialized systems)
  - Governance flow diagram (5-step workflow with human authority pills)
  - Status grid classification (4 categories with color-coded badges)
  - Mobile-first responsive design with clamp-based typography
  - Reduced-motion support
  - Prominent "AI assists. The operator commands." statement
  - Partners grid (4 partnership types with disclaimer)
  - Safety boundary notices (industrial control disclaimer)
  - Space Grotesk + IBM Plex Sans + JetBrains Mono font pairing

🆕 Version 3 (Founding 50 Golden Command):
  - Cyan/gold color scheme (distinct from magenta/turquoise and mint/gold)
  - Bidding status for seats 041-050 (no fixed price)
  - PROPOSED pricing table with founder transparency disclaimer
  - Different codename set for 50 seats (English descriptive vs Nahuatl)

Shared Features (appearing in multiple versions, implemented differently):
- Seat grid with 50 seats ($1,000 proposed, bidding for 041-050) — Version 1 & 3
- Chapter registry with 5 chapters — Version 1 & 3
- Navigation system — Version 1 & 2
- Pricing/proposed funding model — Version 1 & 3 (different structures)
- Responsive grid layout — Version 1, 2, 3 (different implementations)
- CTA/button components — Version 1, 2, 3 (different styles)
- Honest limitations/transparency — Version 2 & 3 (similar principle)

No feature appears in all three versions with identical implementation.
The "50 seats" concept is the strongest common theme, but each version
implements it differently with different codenames, pricing, and visual design.

================================================================
IMPORTANT: A feature appearing in only one old version is especially important
for understanding the evolution of the website lineage. The Master Token
visualization (Version 1) and the Ecosystem Grid (Version 2) are the most
significant unique features, as they represent distinct interaction patterns
not replicated in other versions.