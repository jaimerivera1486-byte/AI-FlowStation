# RECONSTRUCTION_ARCHITECTURE.md
## Mission TI-001-U — Reconstruction Architecture & Technical Blueprint

**Classification**: ULTRA INTELLIGENCE — Reconstruction Blueprint
**Date**: 2026-11-30
**Ultra Agent**: ULTRA (Nemotron 3 Ultra)

---

## RECONSTRUCTION PHILOSOPHY

**Core Principle**: No single version is sufficient. The reconstructed website must fuse the strongest capabilities from all three versions into a coherent, superior whole.

**Guiding Principles**:
1. **Preserve the strongest** — Never discard a P0/P1 feature
2. **Fuse, don't choose** — Combine conflicting implementations rather than selecting one
3. **Mobile-first** — Version 2's responsive foundation is non-negotiable
3. **Accessibility first** — Version 2's a11y baseline is mandatory
4. **Identity preservation** — Version 1's Crown Seat + Token + Chapter Registry + Version 3's cyan/gold + pricing transparency
5. **Honest limitations** — Version 2/3's explicit disclaimers are mandatory

---

## ARCHITECTURAL DECISIONS

### 1. TECHNOLOGY STACK

| Layer | Decision | Rationale |
|-------|----------|-----------|
| **HTML** | Single-page application (SPA) with semantic HTML5 | All versions are static HTML; SPA enables smooth transitions |
| **CSS** | CSS Custom Properties + Embedded Critical CSS + External Stylesheet | Version 2's embedded tokens + Version 1's external CSS for caching |
| **JavaScript** | Vanilla ES6+ modules (no framework) | All versions vanilla; keep lightweight |
| **Fonts** | Google Fonts CDN + Local fallback | All versions use Google Fonts |
| **Icons** | Inline SVG (no icon font) | All versions use inline SVG |
| **Animations** | CSS animations + `prefers-reduced-motion` | CSS-only where possible |

### 2. FILE STRUCTURE

```
/reconstructed-website/
├── index.html                    # Single-page application entry point
├── css/
│   ├── design-tokens.css         # CSS custom properties (all versions merged)
│   ├── layout.css                # Grid, flex, spacing, responsive
│   ├── components.css            # Buttons, cards, badges, forms
│   ├── sections.css              # Section-specific styles
│   └── animations.css            # Animations, transitions, reduced-motion
├── js/
│   ├── app.js                    # Main entry point, initialization
│   ├── modules/
│   │   ├── navigation.js         # Navigation, hash routing, smooth scroll
│   │   ├── crown-seats.js        # Crown Seat grid, selection, preview, detail
│   │   ├── master-token.js       # Master Token SVG animation, updates
│   │   ├── chapter-registry.js   # Chapter registry rendering, codenames
│   │   ├── economy-cycle.js      # 6-step economy cycle accordion
│   │   ├── path-cards.js         # Path card interactions
│   │   ├── seat-grid.js          # Seat grid rendering, interaction
│   │   ├── master-token.js       # Master Token SVG animation, updates
│   │   ├── chapter-registry.js   # Chapter registry, codenames toggle
│   │   ├── economy-cycle.js      # Economy cycle accordion
│   │   ├── path-cards.js         # Path card interactions
│   │   ├── seat-grid.js          # Seat grid, selection, bidding
│   │   ├── accessibility.js      # ARIA live, skip link, focus, keyboard
│   │   ├── scroll-observer.js    # Scroll spy, entrance animations
│   │   └── vault-activation.js   # Vault activation sequence
│   └── utils/
│       ├── dom.js                # DOM helpers
│       ├── animation.js          # Animation utilities
│       └── aria.js               # ARIA helpers
├── assets/
│   ├── fonts/                    # Local font fallbacks (optional)
│   └── icons/                    # SVG icons (if any local)
└── favicon.ico
```

---

## DESIGN TOKEN SYSTEM (MERGED)

### Color Palette (Fused)

```css
:root {
  /* === VERSION 1: TECUANI IMPERIAL (Primary Identity) === */
  --obsidian: #0A0A0C;
  --obsidian-elevated: #111113;
  --obsidian-card: #161618;
  --border: #2a2a2c;
  --border-bright: #3a3a3c;
  --text: #f5f5f5;
  --text-dim: #a0a0a0;
  --text-muted: #707070;
  
  --imperial-gold: #C9A34A;
  --imperial-gold-bright: #e8c56d;
  --imperial-gold-dim: #a8873d;
  --imperial-gold-faint: #c9a34a33;
  --imperial-gold-faint-strong: #c9a34a55;
  
  --neon-magenta: #FF2D9B;
  --neon-magenta-dim: #ff2d9b33;
  --neon-magenta-glow: #ff2d9b66;
  
  --turquoise: #28C7C0;
  --turquoise-dim: #28c7c033;
  --turquoise-glow: #28c7c066;
  
  /* === VERSION 3: GOLDEN COMMAND (Cyan/Gold Identity) === */
  --gold: #d4a843;                    /* Golden Command primary */
  --gold-bright: #f0c85a;
  --gold-glow: #ffd700;
  --gold-dim: #b8923a;
  --gold-faint: #d4a84333;
  --gold-faint-strong: #d4a84355;
  
  --accent-cyan: #00d4aa;             /* Golden Command accent */
  --accent-cyan-dim: #00d4aa22;
  --accent-cyan-glow: #00d4aa44;
  
  /* === VERSION 2: MEXIFLOW INDUSTRIAL (Responsive/Accessibility Baseline) === */
  --mint: #83e0b3;
  --mint-dim: #83e0b333;
  --mint-glow: #83e0b344;
  --amber: #fcc419;
  --amber-dim: #fcc41922;
  --amber-glow: #fcc41944;
  --green: #22e86b;
  --green-dim: #22e86b22;
  --green-glow: #22e86b44;
  --rose: #fda4af;
  --rose-dim: #fda4af22;
  --rose-glow: #fda4af44;
  --orange: #fb923c;
  --orange-dim: #fb923c22;
  --orange-glow: #fb923c44;
  
  /* === SHARED SEMANTIC TOKENS === */
  --text-primary: #f5f5f5;
  --text-secondary: #a8b9b0;
  --text-dim: #7a8f88;
  --text-muted: #5a6f68;
  --text-inverse: #030708;
  
  --fs-border-subtle:  #1a2a26;
  --fs-border-default: #2a4038;
  --fs-border-strong:  #3a5a4e;
  
  /* Status Colors */
  --fs-status-dormant:    var(--text-dim);
  --fs-status-activating: var(--amber);
  --fs-status-active:     var(--green);
  --fs-status-sealed:     var(--rose);
  --fs-status-locked:     var(--text-dim);
  --fs-status-available:  var(--green);
  --fs-status-demo:       var(--amber);
  --fs-status-sealed-challenge: var(--rose);
  --fs-status-challenge:  var(--amethyst);
  
  /* Typography */
  --fs-font-mono:    'JetBrains Mono', 'Fira Code', 'SF Mono', monospace;
  --fs-font-ui:      'IBM Plex Sans', 'Inter', -apple-system, BlinkMacSystemFont, sans-serif;
  --fs-font-heading: 'Space Grotesk', 'IBM Plex Sans', sans-serif;
  --fs-font-display: 'Space Grotesk', 'IBM Plex Sans', sans-serif;
  --fs-font-cinzel:  'Cinzel', serif;           /* Version 1 display */
  
  --fs-text-xs:      11px;
  --fs-text-sm:      13px;
  --fs-text-base:    15px;
  --fs-text-lg:      17px;
  --fs-text-xl:      20px;
  --fs-text-2xl:     26px;
  --fs-text-3xl:     34px;
  --fs-text-4xl:     48px;
  --fs-text-5xl:     72px;
  
  /* Spacing */
  --fs-space-1:  4px;
  --fs-space-2:  8px;
  --fs-space-3:  12px;
  --fs-space-4:  16px;
  --fs-space-5:  24px;
  --fs-space-6:  32px;
  --fs-space-8:  48px;
  --fs-space-10: 64px;
  --fs-space-12: 96px;
  
  /* Border Radius */
  --fs-radius-sm:  4px;
  --fs-radius-md:  8px;
  --fs-radius-lg:  12px;
  --fs-radius-xl:  16px;
  --fs-radius-2xl: 24px;
  --fs-radius-full: 9999px;
  
  /* Shadows */
  --fs-shadow-sm:  0 1px 2px rgba(0,0,0,0.4);
  --fs-shadow-md:  0 4px 12px rgba(0,0,0,0.5);
  --fs-shadow-lg:  0 16px 48px rgba(0,0,0,0.6);
  --fs-shadow-glow-cyan:   0 0 24px #00e5b844;
  --fs-shadow-glow-amber:  0 0 24px #fcc41944;
  --fs-shadow-glow-green:  0 0 24px #22e86b44;
  --fs-shadow-glow-rose:   0 0 24px #fda4af44;
  --fs-shadow-glow-amethyst: 0 0 24px #c084fc44;
  --fs-shadow-glow-gold:   0 0 24px #c9a34a44;
  --fs-shadow-glow-cyan:   0 0 24px #00d4aa44;
  
  /* Transitions */
  --fs-transition-fast:  120ms cubic-bezier(0.4, 0, 0.2, 1);
  --fs-transition-base:  200ms cubic-bezier(0.4, 0, 0.2, 1);
  --fs-transition-slow:  350ms cubic-bezier(0.4, 0, 0.2, 1);
  --fs-transition-spring: 500ms cubic-bezier(0.34, 1.56, 0.64, 1);
  
  /* Z-Index */
  --fs-z-base:      1;
  --fs-z-raised:    10;
  --fs-z-dropdown:  50;
  --fs-z-modal:     100;
  --fs-z-vault:     200;
  --fs-z-toast:     300;
  --fs-z-tooltip:   400;
  
  /* Layout */
  --fs-header-height:    48px;
  --fs-rail-width:       64px;
  --fs-rail-width-expanded: 220px;
  --fs-status-height:    32px;
  --fs-panel-gap:        12px;
}
```

### Light Mode Override

```css
@media (prefers-color-scheme: light) {
  :root {
    --obsidian: #f8faf8;
    --obsidian-elevated: #ffffff;
    --obsidian-card: #f0f5f0;
    --obsidian-card: #f5f5f5;
    --border: #d8e8d8;
    --border-bright: #c8d8c8;
    --text-primary: #0a1810;
    --text-secondary: #3a5848;
    --text-dim: #5a7858;
    --text-muted: #4a6858;
    --text-inverse: #ffffff;
    --fs-border-subtle:  #d8e8d8;
    --fs-border-default: #b8d8c8;
    --fs-border-strong:  #98b8a8;
    --fs-shadow-sm:  0 1px 2px rgba(0,0,0,0.08);
    --fs-shadow-md:  0 4px 12px rgba(0,0,0,0.12);
    --fs-shadow-lg:  0 16px 48px rgba(0,0,0,0.16);
  }
}
```

---

## COMPONENT ARCHITECTURE

### 1. VAULT ACTIVATION SYSTEM (`vault-activation.js`)

```javascript
// State machine for vault activation sequence
const VAULT_STATES = {
  DORMANT: 'dormant',
  ACTIVATING: 'activating', 
  UNLOCKING: 'unlocking',
  UNLOCKED: 'unlocked',
  ACTIVE: 'active'
};

class VaultActivation {
  constructor() {
    this.state = VAULT_STATES.DORMANT;
    this.elements = {};
  }
  
  async activate() {
    // 1. Update status: "Activating Vault..." (amber pulse)
    // 2. Lock icon: unlocking animation (amber pulse glow)
    // 3. Door status: "Unlocking..." → "Access Granted"
    // 4. Door animation: vaultUnlock keyframe (0.8s spring)
    // 5. Door: opens (rotateY -90deg, fade out)
    // 6. Reveal content with fadeIn + stagger
    // 7. Status: "Vault Active — Public Access Granted" (green)
  }
  
  generateQR() {
    // QR code for /vault/activate?code=PUBLIC_FREE_ACCESS
    // Static SVG with qrPulse animation (3s)
  }
}
```

### 2. CROWN SEAT SYSTEM (`crown-seats.js`)

```javascript
class CrownSeatSystem {
  constructor() {
    this.seats = CROWN_SEATS_DATA; // 50 seats with all metadata
    this.selectedSeat = null;
    this.elements = {};
  }
  
  // Rendering
  renderCrownGrid()     // 50 seats with bid status, price, status badges
  renderCrownPreview()  // First 10 seats for gate preview
  
  // Interaction
  showCrownDetail(seat) // Dynamic detail panel (consolidated from 3 panels)
  
  // State
  selectSeat(seat)      // Visual feedback, detail panel update
  clearSelection()
  
  // Accessibility
  announceToScreenReader(message) // ARIA live region
  keyboardNavigation()  // Arrow keys, Enter/Space
  
  // Vault Integration
  // Seat selection triggers vault activation check
}
```

### 3. MASTER TOKEN SYSTEM (`master-token.js`)

```javascript
class MasterToken {
  constructor() {
    this.currentSeat = null;
    this.svgElements = {};
  }
  
  // Animation
  animateUnlock()     // 3-ring unlock sequence
  animateLock()       // Lock animation
  animateIdle()       // Subtle idle rotation
  
  // Dynamic Updates
  updateSeat(seat)    // Updates seat number, serial, inscription
  updateSerial()      // Updates serial number
  updateInscription() // Updates inscription ring text
  
  // SVG Manipulation
  updateRingAnimation(ring, state) // locked/unlocking/unlocked/idle
  updateGlowFilter(color)          // Port glow to cyan/gold
  updateCenterAccent(color)        // Center dot color
  
  // Version 3 Color Mapping
  getTokenColors() {
    return {
      gold: '#d4a843',
      goldBright: '#f0c85a',
      cyan: '#00d4aa',
      cyanGlow: '#00d4aa44'
    };
  }
}
```

### 4. CHAPTER REGISTRY (`chapter-registry.js`)

```javascript
class ChapterRegistry {
  constructor() {
    this.chapters = CHAPTER_DATA; // 5 chapters × 10 seats
    this.codenameMode = 'nahuatl'; // or 'english'
  }
  
  render()              // Renders all 5 chapters with badges
  toggleCodenames()     // Toggle Nahuatl ↔ English
  renderChapter(chapter) // Individual chapter rendering
  getSeatCodename(seatNumber) // Lookup
  
  // Version 1: Nahuatl codenames (Los Primeros, Los Guardianes...)
  // Version 3: English codenames (The First, The Seed...)
  // Toggle: User preference stored in localStorage
}
```

### 5. ECONOMY CYCLE (`economy-cycle.js`)

```javascript
class EconomyCycle {
  constructor() {
    this.steps = [
      { id: 'crear', label: 'CREAR', icon: '...', detail: '...' },
      { id: 'personalizar', label: 'PERSONALIZAR', ... },
      { id: 'contribuir', label: 'CONTRIBUIR', ... },
      { id: 'validar', label: 'VALIDAR', ... },
      { id: 'entregar', label: 'ENTREGAR', ... },
      { id: 'participar', label: 'PARTICIPAR EN EL VALOR', ... }
    ];
  }
  
  initialize()          // ARIA accordion pattern
  toggleStep(stepId)    // ARIA accordion toggle
  handleKeydown(e)      // Enter/Space to toggle
  updateStepUI(stepId, state) // pending/active/completed
}
```

### 5. SEAT GRID (`seat-grid.js`)

```javascript
class SeatGrid {
  constructor() {
    this.seats = CROWN_SEATS_DATA;
    this.selectedSeat = null;
  }
  
  renderGrid()           // 50 seats with bid badges, prices
  renderPreview()        // First 10 for gate preview
  selectSeat(seat)       // Visual feedback, detail panel
  handleKeydown(e)       // Arrow keys, Enter/Space
  handleClick(seat)      // Click selection
  updateBidStatus(seatId, status) // Real-time bid updates
}
```

### 6. MASTER TOKEN (`master-token.js`)

```javascript
class MasterToken {
  constructor() {
    this.svg = null;
    this.currentSeat = null;
    this.colors = {
      v1: { gold: '#C9A34A', magenta: '#FF2D9B', turquoise: '#28C7C0' },
      v3: { gold: '#d4a843', cyan: '#00d4aa', goldBright: '#f0c85a' }
    };
  }
  
  // Animation
  animateUnlock()        // 3-ring unlock sequence
  animateLock()          // Lock animation
  animateIdle()          // Subtle idle rotation
  
  // Dynamic Updates (Version 1 dynamic)
  updateSeat(seat)       // Updates seat number, serial, inscription
  updateSerial()         // Updates serial number
  updateInscription()    // Updates inscription ring
  
  // SVG Manipulation
  updateRingAnimation(ring, state)
  updateGlowFilter(color)
  updateCenterAccent(color)
  
  // Version 3 Color Mapping
  getTokenColors() {
    return {
      gold: '#d4a843',
      goldBright: '#f0c85a',
      cyan: '#00d4aa',
      cyanGlow: '#00d4aa44'
    };
  }
  
  // SVG Filter (port from V1)
  createGlowFilter(color) {
    // feGaussianBlur + feMerge
  }
}
```

### 6. CHAPTER REGISTRY (`chapter-registry.js`)

```javascript
class ChapterRegistry {
  constructor() {
    this.chapters = CHAPTER_DATA; // 5 chapters × 10 seats
    this.codenameMode = 'nahuatl'; // or 'english'
  }
  
  render()              // All 5 chapters with badges
  toggleCodenames()     // Nahuatl ↔ English toggle
  renderChapter(chapter)
  getSeatCodename(seatNumber)
  
  // Version 1: Nahuatl (Los Primeros, Los Guardianes...)
  // Version 3: English (The First, The Seed...)
  // Toggle: User preference in localStorage
}
```

### 5. ECONOMY CYCLE (`economy-cycle.js`)

```javascript
class EconomyCycle {
  constructor() {
    this.steps = [
      { id: 'crear', label: 'CREAR', duration: 1500, detail: '...' },
      { id: 'personalizar', label: 'PERSONALIZAR', duration: 2000 },
      { id: 'decidir', label: 'DECIDIR', duration: 1000 },
      { id: 'ejecutar', label: 'EJECUTAR', duration: 2000 },
      { id: 'validar', label: 'VALIDAR', duration: 1500 },
      { id: 'reportar', label: 'REPORTAR', duration: 1000 }
    ];
  }
  
  initialize()           // ARIA accordion pattern
  toggleStep(stepId)     // ARIA accordion toggle
  handleKeydown(e)       // Enter/Space to toggle
  updateStepUI(stepId, state) // pending/active/completed
}
```

### 6. SEAT GRID (`seat-grid.js`)

```javascript
class SeatGrid {
  constructor() {
    this.seats = CROWN_SEATS_DATA;
    this.selectedSeat = null;
  }
  
  renderGrid()        // 50 seats with bid badges, prices
  renderPreview()     // First 10 for gate preview
  selectSeat(seat)    // Visual feedback, detail panel
  handleKeydown(e)    // Arrow keys, Enter/Space
  handleClick(seat)   // Click selection
  updateBidStatus(seatId, status)
}
```

### 6. ACCESSIBILITY (`accessibility.js`)

```javascript
const Accessibility = {
  // ARIA Live Region
  announce(message, priority = 'polite') {
    // Creates/updates ARIA live region
  },
  
  // Skip Link
  initSkipLink() {
    // .skip-link positioned off-screen, visible on focus
  },
  
  // Focus Management
  trapFocus(element) { ... },
  releaseFocus() { ... },
  
  // Focus Visible
  initFocusVisible() {
    // :focus-visible { outline: 2px solid var(--imperial-gold-bright); }
  },
  
  // Skip Link
  initSkipLink() { ... },
  
  // Reduced Motion
  initReducedMotion() {
    // @media (prefers-reduced-motion: reduce)
  },
  
  // Focus Visible
  initFocusVisible() { ... },
  
  // Skip Link
  initSkipLink() { ... },
  
  // Keyboard Navigation
  initKeyboardNav() { ... },
  
  // Focus Trap (for modals)
  trapFocus(element) { ... },
  releaseFocus() { ... },
  
  // Announce to Screen Reader
  announce(message, priority = 'polite') { ... }
}
```

### 7. SCROLL OBSERVER (`scroll-observer.js`)

```javascript
class ScrollObserver {
  constructor() {
    this.observer = new IntersectionObserver(this.handleIntersect.bind(this), {
      rootMargin: '-50% 0px -50% 0px',
      threshold: 0.1
    });
  }
  
  handleIntersect(entries) {
    // Section activation, nav highlighting
    // Scroll spy for nav highlighting
  }
  
  observe(element) { ... }
  unobserve(element) { ... }
}
```

### 8. VAULT ACTIVATION (`vault-activation.js`)

```javascript
class VaultActivation {
  constructor() {
    this.state = 'dormant'; // dormant, activating, unlocking, unlocked, active
  }
  
  async activate() {
    // 1. Status: "Activating Vault..." (amber)
    // 2. Lock icon: unlocking animation (amber pulse)
    // 3. Door status: "Unlocking..." → "Access Granted"
    // 4. Door animation: vaultUnlock keyframe (0.8s spring)
    // 5. Door: opens (rotateY -90deg, fade out)
    // 6. Content reveal: fadeIn + stagger
    // 7. Status: "Vault Active — Public Access Granted" (green)
  }
  
  generateQR() {
    // QR for /vault/activate?code=PUBLIC_FREE_ACCESS
  }
}
```

---

## RESPONSIVE BREAKPOINTS

```css
/* Mobile First */
@media (max-width: 480px) { /* 320px-480px */ }
@media (min-width: 481px) and (max-width: 768px) { /* Tablet */ }
@media (min-width: 769px) and (max-width: 1024px) { /* Small Desktop */ }
@media (min-width: 1025px) { /* Large Desktop */ }

/* Clamp Typography */
--fs-text-base: clamp(14px, 2vw, 16px);
--fs-text-lg: clamp(16px, 2.5vw, 20px);
--fs-text-xl: clamp(20px, 3vw, 26px);
--fs-text-2xl: clamp(26px, 4vw, 34px);
--fs-text-3xl: clamp(34px, 5vw, 48px);
--fs-text-4xl: clamp(48px, 6vw, 72px);
```

---

## ANIMATION SPECIFICATIONS

### Vault Unlock Sequence
```css
@keyframes vaultUnlock {
  0%   { transform: rotate(0deg) scale(1); opacity: 1; }
  25%  { transform: rotate(-5deg) scale(1.05); opacity: 0.8; }
  50%  { transform: rotate(5deg) scale(1.1); opacity: 0.6; }
  75%  { transform: rotate(-3deg) scale(1.05); opacity: 0.8; }
  100% { transform: rotate(0deg) scale(1); opacity: 1; }
}
.vault-door.unlocking { animation: vaultUnlock 0.8s cubic-bezier(0.34, 1.56, 0.64, 1); }
.vault-door.open { transform: rotateY(-90deg); opacity: 0; pointer-events: none; }
```

### Seat Activation
```css
@keyframes seatActivate {
  0%   { opacity: 0.3; transform: scale(0.95); filter: grayscale(1); }
  100% { opacity: 1; transform: scale(1); filter: grayscale(0); }
}
.seat-card:not(.sealed):hover { animation: seatActivate 0.6s cubic-bezier(0.34, 1.56, 0.64, 1); }
```

### Master Token Rings
```css
@keyframes ringRotate {
  0% { transform: rotate(0deg); }
  100% { transform: rotate(360deg); }
}
.ring-outer { animation: ringRotate 20s linear infinite; animation-delay: 0s; }
.ring-middle { animation: ringRotate 25s linear infinite reverse; animation-delay: 0.5s; }
.ring-inner { animation: ringRotate 30s linear infinite; animation-delay: 1s; }
```

### QR Pulse
```css
@keyframes qrPulse {
  0%, 100% { box-shadow: 0 0 0 0 var(--fs-cyan); }
  50% { box-shadow: 0 0 0 8px var(--fs-cyan-dim); }
}
.qr-code { animation: qrPulse 3s ease-in-out infinite; }
```

### Seat Activation
```css
@keyframes seatActivate {
  0% { opacity: 0.3; transform: scale(0.95); filter: grayscale(1); }
  100% { opacity: 1; transform: scale(1); filter: grayscale(0); }
}
.seat-card:not(.sealed):hover { animation: seatActivate 0.6s cubic-bezier(0.34, 1.56, 0.64, 1); }
```

### Master Token Rings
```css
@keyframes ringRotate {
  0% { transform: rotate(0deg); }
  100% { transform: rotate(360deg); }
}
.ring-outer { animation: ringRotate 20s linear infinite; animation-delay: 0s; }
.ring-middle { animation: ringRotate 25s linear infinite reverse; animation-delay: 0.5s; }
.ring-inner { animation: ringRotate 30s linear infinite; animation-delay: 1s; }
```

---

## ACCESSIBILITY CHECKLIST (WCAG 2.1 AA)

- [ ] Semantic HTML5 (`<section>`, `<article>`, `<nav>`, `<main>`, `<header>`, `<footer>`)
- [ ] Heading hierarchy (h1 → h2 → h3)
- [ ] ARIA live regions for dynamic updates
- [ ] Screen reader announcements for state changes
- [ ] Keyboard navigation (Tab, Enter, Space, Arrow keys)
- [ ] Focus visible (`:focus-visible` with cyan outline)
- [ ] Skip link (first focusable element)
- [ ] Focus trap in modals
- [ ] ESC to close modals
- [ ] `prefers-reduced-motion` respected
- [ ] Color contrast ratios ≥ 4.5:1
- [ ] Focus visible on all interactive elements
- [ ] Skip link as first focusable element
- [ ] ARIA labels on all icon-only buttons
- [ ] `aria-live` regions for dynamic content
- [ ] `aria-expanded`, `aria-controls` on accordions
- [ ] `aria-label` on icon-only buttons
- [ ] Focus trap in modals
- [ ] ESC closes modals
- [ ] Focus returns to trigger on modal close

---

## PERFORMANCE BUDGET

| Metric | Target |
|--------|--------|
| Initial HTML | < 50 KB (gzipped) |
| CSS (critical) | < 20 KB (inline) |
| CSS (full) | < 80 KB (gzipped) |
| JavaScript | < 100 KB (gzipped, modules) |
| First Contentful Paint | < 1.5s |
| Largest Contentful Paint | < 2.5s |
| Time to Interactive | < 3.5s |
| Cumulative Layout Shift | < 0.1 |
| First Input Delay | < 100ms |

---

## SECURITY CONSIDERATIONS

- No inline event handlers (`onclick="..."`) — use `addEventListener`
- No `eval()` or `Function()` constructors
- No `innerHTML` with user data — use `textContent` or DOM APIs
- CSP-ready: no inline scripts/styles (move to external files)
- No external dependencies except Google Fonts
- No cookies/localStorage for tracking
- No third-party scripts

---

## BROWSER SUPPORT

| Browser | Minimum Version |
|---------|-----------------|
| Chrome | 90+ |
| Firefox | 88+ |
| Safari | 14+ |
| Edge | 90+ |

**Polyfills needed**: None (all features supported in target browsers)

---

## DEPLOYMENT ARCHITECTURE

```
┌─────────────────────────────────────────────────────────────┐
│                    CDN / Static Hosting                      │
│  (Netlify, Vercel, Cloudflare Pages, GitHub Pages)          │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                      index.html                              │
│  (Critical CSS inlined, JS modules preloaded)               │
└─────────────────────────────────────────────────────────────┘
          │                    │                    │
          ▼                    ▼                    ▼
    ┌───────────┐       ┌───────────┐       ┌───────────┐
    │ css/*.css │       │ js/*.js   │       │ assets/   │
    │ (cached)  │       │ (modules) │       │ (fonts)   │
    └───────────┘       └───────────┘       └───────────┘
```

---

## RECONSTRUCTION SEQUENCE

### Phase 1: Foundation (Week 1)
1. Create design token system (merged tokens)
2. Build base HTML structure with semantic HTML5
2. Implement design tokens as CSS custom properties
3. Build responsive layout system (grid, flex, clamp typography)
4. Implement skip link, focus visible, reduced motion

### Phase 2: Core Components (Week 2)
1. Navigation system (header, mobile menu, hash routing)
2. Section layout (8 sections, scroll spy, smooth scroll)
3. Vault activation sequence (dormant → activating → unlocked)
4. Seat grid rendering (static HTML → hydrated by JS)

### Phase 3: Interactive Features (Week 3)
1. Crown Seat system (grid, selection, preview, detail)
2. Master Token SVG (animation, dynamic updates)
4. Chapter Registry (Nahuatl/English toggle)
5. Economy Cycle (ARIA accordion)
6. Path Cards (Corona vs Creator)

### Phase 4: Advanced Features (Week 4)
1. Master Token SVG (animation, dynamic updates)
2. Chapter Registry (Nahuatl/English toggle)
3. Economy Cycle (ARIA accordion)
3. Evidence Inspection Panel (4 tabs)
4. Accessibility polish (skip link, focus visible, reduced motion)

### Phase 5: Vault Activation & Polish (Week 5)
1. Vault activation sequence (QR, unlock animation, reveal)
3. Tecuani Challenge Seat (sealed, rose-themed)
2. Evidence Inspection Panel (4 tabs)
4. Demo Play Mode (if included)
3. Cross-browser testing
4. Accessibility audit
4. Performance optimization

### Phase 6: Documentation & Delivery (Week 5)
1. Operator approval package
2. Functional validation report
3. Known limitations documentation
4. Deployment guide

---

## DEPLOYMENT CHECKLIST

- [ ] All CSS custom properties defined in `:root`
- [ ] Critical CSS inlined in `<head>`
- [ ] Non-critical CSS loaded with `media="print" onload="this.media='all'"`
- [ ] JS modules loaded with `type="module"` and `defer`
- [ ] Critical JS preloaded
- [ ] Google Fonts preconnected
- [ ] Favicon and manifest present
- [ ] CSP headers configured
- [ ] Gzip/Brotli compression enabled
- [ ] Cache headers set (immutable for assets)
- [ ] HTML minified
- [ ] CSS/JS minified
- [ ] Source maps generated (dev only)

---

## ARCHITECTURE DECISIONS LOG

| Decision | Rationale |
|----------|-----------|
| Single HTML file + external CSS/JS | Balances caching with simplicity |
| CSS Custom Properties for theming | All versions use CSS variables; enables live theme switching |
| Vanilla JS modules | No framework overhead; all versions vanilla |
| CSS-first animations | Performance, `prefers-reduced-motion` support |
| `IntersectionObserver` for scroll | Native, performant, no scroll listeners |
| `IntersectionObserver` for scroll spy | Native, performant |
| `IntersectionObserver` for entrance animations | Native, performant |
| `localStorage` for preferences | Persistent, no cookies |
| `sessionStorage` for session state | Auto-clears on tab close |
| `history.pushState` for routing | Clean URLs, browser history |
| `hashchange` fallback | Works without server config |

---

## RISK REGISTER

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| Google Fonts CDN failure | Medium | Medium | Font fallback stacks defined; consider self-hosting |
| Mobile performance on low-end | Medium | High | Test on low-end devices; optimize animations |
| Animation performance | Low | Medium | `will-change`, `transform` only, `prefers-reduced-motion` |
| Accessibility regressions | Low | High | Automated axe-core tests + manual testing |
| Browser compatibility | Low | Medium | Test on Chrome, Firefox, Safari, Edge |
| Vault activation UX confusion | Medium | Medium | Clear status text, progressive disclosure |
| Seat grid performance (50 items) | Low | Low | Virtualize if needed; 50 is small |
| Master Token SVG complexity | Low | Medium | Optimize SVG, use `will-change` |
| QR code generation | Low | Low | Pre-generated static SVG |
| Vault activation UX confusion | Medium | Medium | Clear status text, progressive disclosure |

---

## ARCHITECTURE DECISIONS LOG

| ID | Decision | Date | Status |
|------|----------|------|--------|
| ADR-001 | Single HTML file + external CSS/JS | 2026-11-30 | ✅ Accepted |
| ADR-002 | CSS Custom Properties for theming | 2026-11-30 | ✅ Accepted |
| ADR-003 | Vanilla JS modules (no framework) | 2026-11-30 | ✅ Accepted |
| ADR-004 | CSS-first animations | 2026-11-30 | ✅ Accepted |
| ADR-005 | `IntersectionObserver` for scroll spy | 2026-11-30 | ✅ Accepted |
| ADR-006 | `localStorage` for preferences | 2026-11-30 | ✅ Accepted |
| ADR-007 | `sessionStorage` for session state | 2026-11-30 | ✅ Accepted |
| ADR-008 | `history.pushState` + `hashchange` fallback | 2026-11-30 | ✅ Accepted |
| ADR-009 | Single HTML file + external CSS/JS | 2026-11-30 | ✅ Accepted |
| ADR-010 | Mobile-first breakpoints: 320, 360, 768, 1024 | 2026-11-30 | ✅ Accepted |

---

## RECONSTRUCTION ARCHITECTURE: ✅ COMPLETE

**Status**: ✅ ARCHITECTURE DEFINED  
**Next Phase**: WEBSITE_RECONSTRUCTION_REPORT.md (implementation evidence)

---

**Report Complete**: RECONSTRUCTION_ARCHITECTURE.md  
**Classification**: ULTRA INTELLIGENCE  
**Status**: ✅ COMPLETE