WEBSITE VERSION REGISTER — TEUCANI IMPERIAL INTELLIGENCE PACKAGE
================================================================

VERSION 1: TECUANI IMPERIAL / ALAS CROWN SEATS (Founding/Investor Website)
-----------------------------------------------------------------------
Git commit: e6196cc7a2ee940540e6f6637f50611c08750dfe
"feat(alas): finalize Commander's Choice Tecuani Imperial founding collection"
Git branches: website/research-founding50, main, mission/001-foundation
Origin branches: origin/website/research-founding50

HTML Entry Points:
- /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/commanders-choice.html (git e6196cc)
- /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/index.html (git e6196cc)
- /root/tecuani-imperial/index.html (physical directory)
- /root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/index.html (incoming copy)

CSS Files:
- /root/tecuani-imperial/css/main.css — obsidian/imperial gold/neon magenta/turquoise color scheme
- Git docs/commanders-choice.html — same CSS embedded

JavaScript Files:
- /root/tecuani-imperial/js/main.js — 778 lines, Crown Seat interactions, state management,
  navigation, grid rendering, screen reader announcements, economy cycle, path cards

Version Hashes (MD5):
- index.html: 1e7180f1b093973bb25125d8417640e3
- main.css: 2128a489a7c34a50a975ab35184550d0
- main.js: 8da35729067f70e29e7b9963d3872b03

Color Scheme:
- --obsidian: #0A0A0C (background)
- --imperial-gold: #C9A34A (primary accent)
- --neon-magenta: #FF2D9B (secondary accent)
- --turquoise: #28C7C0 (tertiary accent)
- Light mode variant: --obsidian: #fafafa, --imperial-gold: #b8860b, --neon-magenta: #c00060

Fonts:
- 'Cinzel', serif (display/header)
- 'Inter', system-ui, sans-serif (UI body)

Unique Features:
- Crown Seat selection grid (seats 001-040 at $1,000 proposed, seats 041-050 reserved for bidding)
- Master Token visualization (SVG with gold gradients, seat number, serial number)
- Chapter Registry (5 chapters: Los Primeros 001-010, Los Guardianes 011-020, Los Arquitectos 021-030,
  Los Vigilantes 031-040, Los Legados 041-050)
- Each seat has unique codename, subtitle, and lineage
- Seat detail panel with price breakdown and token display
- Gallery view with filterable categories (emblem, token, seats)
- Economy cycle visualization
- Path card initialization
- Screen reader announcements (ARIA live regions)
- ARIA labels throughout (role="listbox", aria-label, aria-controlled, aria-expanded, etc.)
- Keyboard navigation (keypad navigation of seat grid)
- Focus management (tabindex, active state tracking)

Provenance: FOUNDER-ORIGINATED — ceremonial identity declared by founder for ALAS 2027 foundational
fundraiser. One-time post-launch fundraiser. No financial returns, equity, or investment instruments offered.

================================================================

VERSION 2: AI-FLOWSTATION × MEXIFLOW INDUSTRIAL (Public/Engineering Website)
----------------------------------------------------------------------------
Git commit: 3f8f2a761c5aadacf7e510ebeb249a01b8a881f1
"R-014 PUBLIC WEBSITE: Implement public homepage and ecosystem sections"
Git branches: website/public-launch, main
Origin branches: origin/website/public-launch

Also at commit: ff6c44f0a41992729edc9d179ced6e4b2ab615f4
"MISSION 025: MexiFLOW Industrial boot & showcase"

HTML Entry Points:
- /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/index.html (git 3f8f2a7)
- /root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/index.html (physical copy, byte-identical to /root/tecuani-imperial/)

CSS Files:
- Embedded within index.html (design tokens, 200+ CSS custom properties)
- No separate CSS file — all styles inline in HTML

JavaScript Files:
- None detected — no client-side JavaScript interactions
- Physical /root/tecuani-imperial/js/main.js exists but is a different version (TECUANI IMPERIAL version)

Version Hashes (MD5):
- index.html: de71a8d0c0fa3f8a82f3228fdd7e3580 (vs incoming: 1e7180f1b093973bb25125d8417640e3 —
  different content, same file path structure)

Color Scheme:
- --bg: #0b1110 (dark background)
- --panel: #121c19 (panels)
- --mint: #83e0b3 (primary accent)
- --gold: #d6c18a (secondary accent)
- --line: #263832 (dividers)

Fonts:
- 'Space Grotesk', 'IBM Plex Sans', sans-serif (headers)
- 'JetBrains Mono', 'Fira Code', monospace (monospace/code)

Unique Features:
- Ecosystem grid system (AI-FlowStation, FlowStation, FlowZtation, Sovereign PEU, FC_FLOW MESH,
  MexiFLOW Industrial — 6 specialized systems)
- Governance flow diagram (Operator → AI-assisted proposal → Validation → Governance approval →
  Authorized action with explicit human authority pillars)
- Status grid (Implemented/evidenced, In development, Planned/experimental, Experimental)
- Responsive/mobile-first design with breakpoints at 320px, 360px, tablet, desktop
- Accessibility features: reduced-motion support, accessible headings, keyboard navigation,
  visible focus indicators (2px solid var(--imperial-gold-bright) on :focus-visible)
- Design tokens: surfaces, metallics, semantic accents, typography, spacing
- CSS custom properties for theming (live/elegant/hypemode modes)
- Light mode support
- Transparent development status classification
- Partners grid (Individuals, Teams, Corporations, Community Foundation)
- Flow operations statement: "AI assists. The operator commands."
- Statement badge component
- Pill badge components for status labeling
- Notice banner component (safety boundary warnings)
- Grid layout system (grid-2, grid-3, grid-4 responsive)
- Clamp-based responsive typography
- Hero section with CTA buttons (primary/secondary)
- Navigation component with mobile toggle
- Section dividers (.divider)
- Transparent about not claiming certified/production-ready industrial control

================================================================

VERSION 3: AI-FLOWSTATION FOUNDING 50 — GOLDEN COMMAND (Alternative 50 Seats Version)
-------------------------------------------------------------------------------------
File: /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/founding-50.html
1844 lines

Color Scheme:
- --obsidian: #0a0a0a (background)
- --gold: #d4a843 (primary accent)
- --accent-cyan: #00d4aa (secondary accent)
- Light mode: --obsidian: #fafafa, --gold: #b8860b

Fonts:
- 'JetBrains Mono', 'Fira Code', monospace (monospace)
- 'Space Grotesk', system-ui, sans-serif (display)

Unique Features:
- Founding 50 seat selection with gold/cyan color scheme (alternative to magenta/turquoise)
- Seat grid: Founding Seats 001-040 at $1,000 proposed, Seats 041-050 reserved for bidding event
- Chapter Registry with codenames and lineages for all 50 seats (5 chapters of 10 seats)
- Master Token display with seat number and serial (TC-SeatNumber/050)
- Gallery view with filterable categories (emblem, token, seats)
- Pricing table (PROPOSED pricing: Seat 001 = $1,000, Seats 002-040 = +$25 per successive seat,
  Seats 041-050 = reserved for bidding event, Public Membership = MXN $500/year)
- Founding purpose transparency section
- CTA: "Join the Founding Generation"
- Founding archive provenance classification (VERIFIED, FOUNDER-ORIGINATED, PROPOSED)
- Master Token SVG visualization
- Chapter cards with lineage ulists
- Seat detail panel
- Status badges (available, selected, reserved)
- Founding 50 pricing table

Note: This appears to be a visually distinct alternative version of the "50 seats" concept,
using cyan accent instead of magenta, with gold color scheme. May represent an earlier or
alternative design direction for the Founding 50 presentation.