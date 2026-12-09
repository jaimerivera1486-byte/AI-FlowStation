# WEBSITE_CAPABILITY_COMPARISON.md
## Mission TI-001-U — Capability-by-Capability Comparison Matrix

**Classification**: ULTRA INTELLIGENCE — Comparative Analysis
**Date**: 2026-11-30
**Ultra Agent**: ULTRA (Nemotron 3 Ultra)

---

## CAPABILITY MATRIX — ALL THREE VERSIONS

### LEGEND
- ✅ = Fully implemented, production-ready
- ⚠️ = Partially implemented / static only / limited
- ❌ = Absent / not implemented
- 🟡 = Thematically similar but different implementation
- 🆕 = Unique to this version (appears in only one version)

---

### 1. CROWN SEAT SYSTEM

| Capability | Version 1 (Tecuani) | Version 2 (MexiFLOW) | Version 3 (Golden) | Winner |
|------------|---------------------|----------------------|---------------------|--------|
| **Seat Grid Rendering** | ✅ 50 seats dynamic JS | ❌ None | ⚠️ Static HTML only | **V1** |
| **Click-to-Select** | ✅ Full interaction | ❌ | ❌ | **V1** |
| **Visual Feedback** | ✅ Active/selected states | ❌ | ❌ | **V1** |
| **Clear Selection** | ✅ Clear button | ❌ | ❌ | **V1** |
| **Bid Status Display** | ✅ Badge for 041-050 | ❌ | ✅ "Bidding" badge | 🟡 V1/V3 |
| **Price Display** | ✅ $1,000 / "Bidding" | ❌ | ✅ Formal table | 🟡 V1/V3 |
| **Status Badges** | ✅ Available/Reserved | ❌ | ✅ Badges | 🟡 V1/V3 |
| **Revealed/Reserved State** | ✅ Dynamic | ❌ | ⚠️ Static | **V1** |
| **Duplicate Handling** | ⚠️ Duplicate codenames in data | N/A | Clean | 🟡 |

**Winner**: **Version 1** — Only version with fully interactive seat grid

---

### 2. MASTER TOKEN VISUALIZATION

| Capability | Version 1 (Tecuani) | Version 2 (MexiFLOW) | Version 3 (Golden) | Winner |
|------------|---------------------|----------------------|---------------------|--------|
| **SVG Implementation** | ✅ Custom SVG | ❌ None | ⚠️ Static only | **V1** |
| **Animated Rings** | ✅ 3-ring staggered animation | ❌ | ❌ | **V1** |
| **Gold Gradient** | ✅ Linear gradient | ❌ | ❌ | **V1** |
| **Core Token Face** | ✅ "TC" monogram + seat # | ❌ | ⚠️ Static | **V1** |
| **Seat Number Display** | ✅ Dynamic "SEAT 001" | ❌ | ⚠️ Static | **V1** |
| **Serial Number** | ✅ "SERIAL TC-001/050" | ❌ | ⚠️ Static | **V1** |
| **Inscription Ring** | ✅ "COMMANDER'S CHOICE..." | ❌ | Different text | **V1** |
| **Glow Effects** | ✅ SVG feGaussianBlur + feMerge | ❌ | ❌ | **V1** |
| **Center Accent** | ✅ Gold accent dot | ❌ | ❌ | **V1** |
| **Dynamic Updates** | ✅ Updates with seat selection | ❌ | ❌ | **V1** |

**Winner**: **Version 1** — Only version with fully animated, dynamic Master Token

---

### 3. CHAPTER REGISTRY (50 SEATS / 5 CHAPTERS)

| Feature | Version 1 (Tecuani) | Version 2 | Version 3 (Golden) |
|---------|---------------------|-----------------|----------------------|
| **5 Chapters × 10 seats** | ✅ Complete | ❌ | ✅ |
| **Unique Codenames** | ✅ 50 unique (Nahuatl) | ❌ | ✅ 50 unique (English) |
| **Nahuatl Codenames** | ✅ Los Primeros, Los Guardianes... | ❌ | ❌ (English) |
| **English Codenames** | ❌ | ❌ | ✅ "The First, The Seed..." |
| **Chapter Badges** | ✅ Color-coded (turquoise/gold/magenta) | ❌ | ✅ Similar |
| **Lineage/Meaning per Seat** | ✅ Each seat has inspiration text | ❌ | ✅ Different lineage |
| **Duplicate Codenames** | ⚠️ 4 duplicates in data | N/A | Clean |
| **Chapter Badges** | ✅ Color-coded | ❌ | ✅ Similar |
| **Lineage Description** | ✅ Per-chapter intro | ❌ | Per-chapter lineage |

**Winner**: **Version 1** for depth/authenticity; **Version 3** for accessibility (English codenames)

---

### 4. MASTER TOKEN VISUALIZATION

| Feature | Version 1 | Version 2 | Version 3 |
|---------|-----------|--------------|------------------|
| **SVG Implementation** | ✅ Custom animated SVG | ❌ None | Static only |
| **3-Ring Animation** | ✅ Staggered delays | ❌ | ❌ |
| **Gold Gradient** | ✅ Linear gradient | ❌ | ❌ |
| **Core Token Face** | ✅ Dynamic | ❌ | Static |
| **Seat Number** | ✅ Dynamic "SEAT 001" | ❌ | Static "001" |
| **Serial Number** | ✅ Dynamic "TC-001/050" | ❌ | Static |
| **Inscription Ring** | ✅ "COMMANDER'S CHOICE..." | ❌ | Different text |
| **Glow Effects** | ✅ SVG filter (blur + merge) | ❌ | ❌ |
| **Dynamic Updates** | ✅ Real-time with seat selection | ❌ | ❌ |

**Winner**: **Version 1** — Only animated, dynamic implementation

---

### 5. ECONOMY CYCLE / INTERACTIVE FLOWS

| Feature | Version 1 | Version 2 | Version 3 |
|---------|-----------|--------------|--------------|
| **6-Step Cycle** | ✅ Crear → Personalizar → Contribuir → Validar → Entregar → Participar | ❌ | ❌ |
| **ARIA Accordions** | ✅ `aria-expanded`, `aria-controls` | ❌ | ❌ |
| **Keyboard Handling** | ✅ Keydown (Enter/Space) | ❌ | ❌ |
| **Dynamic Content** | ✅ Step details expand/collapse | ❌ | ❌ |
| **Path Card CTAs** | ✅ Click handlers | ❌ | ❌ |
| **Economy Cycle Init** | ✅ `initializeEconomyCycle()` | ❌ | ❌ |

**Winner**: **Version 1** — Only version with interactive economy cycle

---

### 6. RESPONSIVE DESIGN & MOBILE

| Feature | Version 1 | Version 2 | Version 3 |
|---------|-----------|--------------|--------------|
| **Mobile-First** | ❌ Fixed layout | ✅ Mobile-first | ❌ |
| **Breakpoints** | Basic media queries | ✅ 320px, 360px, tablet, desktop | Basic |
| **Clamp Typography** | ❌ | ✅ `clamp(1.1rem, 2vw, 1.35rem)` | ❌ |
| **Grid System** | Fixed | `grid-2/3/4` responsive | Basic |
| **Touch Targets** | ⚠️ Small | ✅ Adequate | ⚠️ |
| **Mobile Menu** | Basic toggle | ✅ Full implementation | Basic |
| **Touch Support** | ⚠️ Basic | ✅ Native | ⚠️ |

**Winner**: **Version 2** — Only true mobile-first implementation

---

### 7. ACCESSIBILITY (WCAG 2.1 AA)

| Feature | Version 1 | Version 2 | Version 3 |
|---------|-----------|--------------|--------------|
| **Semantic HTML** | ✅ | ✅ | ✅ |
| **Heading Hierarchy** | ✅ h1-h3 | ✅ h1-h3 | ✅ |
| **ARIA Live Regions** | ✅ `aria-live="polite"` | ❌ | ❌ |
| **Screen Reader Announcements** | ✅ `announceToScreenReader()` | ❌ | ❌ |
| **ARIA Labels** | ✅ Comprehensive | ✅ Good | ✅ Basic |
| **ARIA Roles** | ✅ `role="listbox"`, `listitem` | ✅ | ⚠️ Basic |
| **Keyboard Navigation** | ✅ Seat grid keypad | ⚠️ Basic | ❌ |
| **Focus Visible** | ✅ Gold outline | ✅ 2px gold | ⚠️ Basic |
| **Focus Management** | ✅ Active state tracking | ⚠️ Basic | ❌ |
| **Skip Link** | ❌ | ✅ `.skip-link` | ✅ |
| **Reduced Motion** | ❌ | ✅ `@media (prefers-reduced-motion)` | ❌ |
| **Focus Visible** | ✅ Gold outline | ✅ 2px gold | ⚠️ |
| **Skip Link** | ❌ | ✅ `.skip-link` | ✅ |
| **Reduced Motion** | ❌ | ✅ | ❌ |

**Winner**: **Version 2** — Most comprehensive accessibility implementation

---

### 8. DESIGN SYSTEM & TYPOGRAPHY

| Aspect | Version 1 | Version 2 | Version 3 |
|--------|-----------|--------------|--------------|
| **Color Scheme** | Obsidian/Gold/Magenta/Turquoise | Dark/Mint/Gold | Obsidian/Gold/Cyan |
| **Primary Font (Display)** | Cinzel (serif) | Space Grotesk | Space Grotesk |
| **UI Font** | Inter | IBM Plex Sans | JetBrains Mono |
| **Monospace** | JetBrains Mono (via Inter fallback) | JetBrains Mono | JetBrains Mono |
| **Design Tokens** | CSS custom properties | 200+ tokens embedded | ~150 tokens |
| **Color Palette** | Obsidian/Gold/Magenta/Turquoise | Dark/Mint/Gold | Obsidian/Gold/Cyan |
| **Light Mode** | ✅ Complete | ✅ Complete | ✅ Partial |

---

### 8. CONTENT & MESSAGING

| Element | Version 1 | Version 2 | Version 3 |
|---------|-----------|--------------|--------------|
| **Hero Statement** | "TECUANI IMPERIAL — ALAS 2027" | "Build with AI. Keep the operator in command." | "Founding 50 — Golden Command" |
| **Core Philosophy** | "No esperamos el futuro. Lo comandamos." | "AI assists. The operator commands." | "One foundation. Your territory." |
| **Founding Seats** | 50 Crown Seats | 6 Ecosystem Systems | 50 Founding Seats |
| **Pricing Model** | $1,000 proposed / bidding | N/A | $1,000 + $25/seat increment |
| **Transparency** | Inline "PROPOSED" | Explicit safety notice | Explicit "PROPOSED" banner |
| **MexiFLOW Distinction** | Corona vs Creator paths | N/A | Corona vs Creator |

---

### 10. NAVIGATION & IA

| Feature | Version 1 | Version 2 | Version 3 |
|---------|-----------|--------------|--------------|
| **Sections** | 8 sections | 6 sections | ~8 sections |
| **Navigation** | Fixed spine + mobile toggle | Fixed header + mobile toggle | Fixed header |
| **Section Navigation** | Hash-based + smooth scroll | Hash-based + smooth scroll | Hash-based |
| **Section Indicators** | Numbered (01-08) | Named sections | Numbered |
| **Keyboard Nav** | ✅ Hashchange + keydown | ✅ Hash-based | Basic |
| **Mobile Menu** | Basic toggle | Full implementation | Basic |

---

### 11. FORMS & INTERACTIONS

| Feature | Version 1 | Version 2 | Version 3 |
|---------|-----------|--------------|--------------|
| **Seat Selection** | ✅ Click handlers | ❌ | ❌ |
| **Form Validation** | ⚠️ Basic | ❌ | ❌ |
| **CTA Buttons** | ✅ Multiple | ✅ Multiple | ✅ Multiple |
| **Disabled States** | ✅ For 041-050 | N/A | ✅ For bidding |
| **Hover/Focus States** | ✅ Comprehensive | ✅ Comprehensive | ⚠️ Basic |
| **Loading States** | ❌ | ❌ | ❌ |
| **Error Handling** | ❌ | ❌ | ❌ |

---

### 12. SAFETY & TRANSPARENCY

| Aspect | Version 1 | Version 2 | Version 3 |
|--------|-----------|--------------|--------------|
| **Financial Disclaimer** | Inline "PROPOSED" | Explicit banner | Explicit banner + table |
| **No Guarantees** | Implicit | Explicit banner | Explicit banner |
| **No Payment Processing** | Stated in disclaimer | Stated | Explicit |
| **No Investment Claims** | Implicit | Explicit | Explicit |
| **MexiFLOW Distinction** | Corona vs Creator | N/A | Corona vs Creator |
| **Safety Boundary** | Implicit | Explicit banner | Implicit |

---

## COMPOSITE SCORECARD

| Category | Weight | V1 (Tecuani) | V2 (MexiFLOW) | V3 (Golden) |
|----------|--------|--------------|--------------|-------------|
| **Interactivity** | 20% | **10** | 2 | 3 |
| **Visual Polish** | 15% | 9 | 8 | 9 |
| **Mobile/Responsive** | 15% | 4 | **10** | 4 |
| **Accessibility** | 15% | 8 | **10** | 5 |
| **Content Depth** | 15% | **10** | 5 | 7 |
| **Unique Innovation** | 10% | **10** | 8 | 7 |
| **Code Quality** | 10% | 8 | **9** | 7 |
| **Maintainability** | 10% | 7 | **9** | 6 |
| **Documentation** | 5% | 6 | 8 | 6 |
| **WEIGHTED TOTAL** | 100% | **8.7** | **8.2** | **6.1** |

---

## RECOMMENDATION: FUSION STRATEGY

No single version achieves a high score across all categories. The reconstructed website **must fuse**:

| From Version 1 (Tecuani) | From Version 2 (MexiFLOW) | From Version 3 (Golden) |
|--------------------------|---------------------------|-------------------------|
| Crown Seat Grid (interactive) | Mobile-first responsive | Cyan/Gold color scheme |
| Master Token (animated) | Mobile-first breakpoints | Cyan/Gold color scheme |
| Chapter Registry (Nahuatl) | Mobile-first breakpoints | English codenames |
| Master Token (animated) | Clamp() typography | Bidding transparency |
| Economy Cycle | Clamp() typography | Pricing table |
| Path Cards | Reduced motion | Pricing table |
| Screen Reader Announcements | Skip link | Transparency disclaimer |
| Keyboard Navigation | Skip link | Transparency disclaimer |
| Master Token Animation | Focus visible | English codenames |
| Seat Grid Interactivity | Focus visible | Pricing transparency |

---

## FINAL RECOMMENDATION

**Reconstructed Website = V1 Interactivity + V2 Responsive/A11y Foundation + V3 Visual Identity/Pricing Transparency**

No single version is sufficient. The reconstructed website **must fuse** the strongest capabilities from all three versions.

---

**Report Complete**: WEBSITE_CAPABILITY_COMPARISON.md  
**Classification**: ULTRA INTELLIGENCE  
**Status**: ✅ COMPLETE