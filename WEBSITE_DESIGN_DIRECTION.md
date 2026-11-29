# WEB-001 — Website Design Direction

**Mission:** Public Website Recovery & Upgrade
**Status:** Design recommendation for review; no website implementation included
**Date:** 2026-11-29

## 1. Creative thesis

**“Sovereign engineering instrument, not AI SaaS.”**

The public experience should feel like a precise Mexican engineering command instrument: obsidian surfaces, disciplined technical typography, engraved geometry, explicit evidence labels, and controlled neon accents. It should be expressive at the level of identity and restrained at the level of reading and task completion.

The visual system must support three related but different voices:

- **AI-FlowStation:** engineered, modular, operator-directed; magenta is the primary action accent and turquoise supports technical/evidence states.
- **MexiFLOW Industrial:** operational, rugged, legible; turquoise leads, with ivory and restrained safety red/gold.
- **Tecuani Imperial:** ceremonial, founder-led, communal; imperial gold leads, with magenta and turquoise used as accents rather than financial-style “value” indicators.

Do not combine all three into one noisy page treatment. The AI-FlowStation site establishes the shared system; dedicated pages or properties shift emphasis without changing basic usability.

## 2. Design principles

1. **Clarity before spectacle.** The initiative’s role and next action must be understandable without interpreting artwork.
2. **Evidence is a visual feature.** Source paths, dates, limitations, and status labels are first-class design elements—not fine print.
3. **One signature motif per viewport.** A command glyph, process rail, or founder emblem can lead; do not stack glowing rings, particles, grids, and multiple gradients together.
4. **Solid surfaces over generic AI atmosphere.** Avoid purple/blue mesh gradients, glowing brain/network stock imagery, glassmorphism, and floating SaaS dashboards.
5. **Geometry with a purpose.** Use stepped-fret/circuit-inspired structure to show flow, boundaries, and authorization—not as arbitrary decoration.
6. **Motion confirms state.** No animation is required to understand content, status, or availability.
7. **Mobile is a primary composition.** It is not a collapsed desktop dashboard.

## 3. Core design tokens

### 3.1 Color

| Token | Value | Use | Contrast on Obsidian* |
|---|---:|---|---:|
| `--color-obsidian` | `#0A0A0C` | Page background; dark text on bright buttons | — |
| `--color-surface-1` | `#111116` | Header, cards, evidence panels | Test final pairs |
| `--color-surface-2` | `#18181F` | Raised/selected surfaces, not entire page | Test final pairs |
| `--color-ivory` | `#F3EFE6` | Primary text and important headings | 17.24:1 |
| `--color-muted` | `#B7B1A8` | Body-secondary and metadata; avoid going dimmer for essential copy | 9.29:1 |
| `--color-magenta` | `#FF2D9B` | AI-FlowStation primary CTA, active path, small brand accents | 5.75:1 |
| `--color-gold` | `#C9A34A` | Founder/Tecuani accents, ceremonial rules and details | 8.31:1 |
| `--color-turquoise` | `#28C7C0` | Inline links, focus, technical/evidence accents | 9.44:1 |
| `--color-red` | `#E06363` | Errors, destructive/safety notices; never general decoration | 5.78:1 |
| `--color-control-border` | `#6A6470` | Boundaries of controls where a visible 3:1 boundary is needed | 3.46:1 |

\*Calculated WCAG relative-luminance ratios against `#0A0A0C`; these are design checks, not a substitute for testing every actual foreground/background/state pair.

**Button pairing:** Obsidian text on magenta, gold, or turquoise yields respectively 5.75:1, 8.31:1, and 9.44:1. Do not place ivory text on gold or turquoise. Do not place small white text on magenta.

**Color allocation:**

- Approximately 80–85% obsidian/surfaces, 10–15% ivory/muted content, and no more than about 5% saturated accents in a normal viewport.
- Magenta marks action/AI-FlowStation identity, not every heading.
- Gold marks founder/ceremonial material, not generic pricing or financial gain.
- Turquoise marks focus, links, and technical evidence. It must not silently mean “verified” unless the accompanying text says why.
- Red is reserved for warnings/errors and accompanied by plain-language labels.

### 3.2 Typography

| Role | Recommended family | Weight and treatment |
|---|---|---|
| Display headings, navigation, buttons, body | **Space Grotesk** | 400 body; 600 headings; 700 only for short display/CTA text |
| Code, evidence paths, status IDs, compact metadata | **JetBrains Mono** | 400/600; avoid long all-caps paragraphs |
| Founder motto, ceremonial pull quote, Tecuani display detail | **Cormorant Garamond** | 600; use sparingly, never for forms, dense body, or small labels |
| Fallback | `system-ui, sans-serif`; `ui-monospace, monospace`; `Georgia, serif` | Preserve legibility if font loading fails |

**Type scale:**

- Hero: `clamp(2.5rem, 6.5vw, 5.75rem)`, line-height 0.98–1.04, measure 9–12 words per line maximum.
- Page title: `clamp(2.25rem, 5vw, 4.5rem)`.
- Section heading: `clamp(1.75rem, 3.5vw, 3rem)`, line-height 1.1.
- Card heading: 1.125–1.375rem, line-height 1.25.
- Body: 1rem minimum; 1.125rem for lead copy; line-height 1.6–1.7; reading measure 60–68ch.
- Metadata: 0.8125–0.875rem; do not reproduce the existing 10–12px essential-label pattern.
- Form inputs: at least 16px on mobile to avoid browser auto-zoom.

Self-host subset WOFF2 files for only the selected weights, with `font-display: swap`. Preload only the primary display/body resource actually needed for the first render. Do not make the homepage depend on Google Fonts or a third-party script.

### 3.3 Space, shape, and grid

- Base spacing unit: 4px; common rhythm: 8, 12, 16, 24, 32, 48, 64, 96px.
- Content maximum: 1200px; reading maximum: 680px; desktop gutters 32px, tablet 24px, mobile 16–20px.
- Desktop: 12-column grid, 24px gutters. Hero: 7 columns copy / 5 columns signature artwork.
- Tablet: 6 columns. Mobile: single column with intentional two-column exceptions only for compact data.
- Section spacing: 96–128px desktop, 64–80px mobile. Card padding: 24–32px desktop, 20–24px mobile.
- Corners: mostly 2–8px. Reserve 12px for major panels. Avoid making every element a rounded pill.
- Borders: 1px solid; use a stepped corner/notch or double-rule detail sparingly for distinctive panels.
- Elevation: surface and border changes before shadows. No large blurred “floating card” shadows.

## 4. Signature visual language

### 4.1 AI-FlowStation command glyph

Create a simple original SVG mark from:

- A stepped path representing a workflow.
- Two separated nodes representing proposal and authorization.
- A deliberate gap or gate representing the human decision boundary.
- Optional magenta path and turquoise validation node on an obsidian/ivory base.

The mark must remain legible at 24px, work in one color, and have an accessible text name when meaningful. It is not the Tecuani jaguar and should not borrow the Crown Seat medallion as the AI-FlowStation logo.

### 4.2 Mexican cyberpunk / Aztec-inspired structure

Use original geometric studies informed by stepped-fret rhythm, stone engraving, and circuit routing. Keep patterns static, low-contrast, and confined to section edges, hero artwork, or dividers.

Do not:

- Claim that a new design is a historical Aztec symbol or institutional seal.
- Randomly combine sacred/iconographic motifs as decoration.
- Use feathered headdresses, temples, or jaguar artwork as a generic “Mexican” background on every page.
- Let decorative pattern contrast compete with body text.

Tecuani’s jaguar emblem belongs primarily to Tecuani Imperial and founder/ceremonial contexts. AI-FlowStation can reference it in the ecosystem/founder section with clear attribution, not as a universal product icon.

### 4.3 Evidence plates

Replace generic metric cards with **evidence plates**:

```text
[REPOSITORY-PRESENT]
Operator and governance artifacts
Source path / permanent repository link
Last reviewed: YYYY-MM-DD
Boundary: file presence does not establish production readiness
```

A plate can include a small mono index, one status label, two or three lines of copy, and one source link. No invented counts, uptime, user numbers, percentages, or performance statistics.

### 4.4 Command rail

Visualize the intended authority sequence as a horizontal rail on wide screens and an ordered vertical list on mobile:

`Operator intent → AI-assisted proposal → Validation → Governance decision → Authorized action`

The human decision gate receives the strongest outline, not an animated glow. Label the whole component **Intended operating model** unless the exact end-to-end implementation is independently evidenced.

## 5. Layout and component recommendations

### Header

- Solid or near-solid obsidian; thin lower rule; height approximately 72px desktop and 64px mobile.
- AI-FlowStation wordmark only. Related initiatives appear in the Ecosystem menu/page, not in a `×` lockup.
- Current page uses `aria-current="page"` and a shape/underline in addition to color.
- Sticky only if it does not obscure anchors or consume excessive mobile height; use `scroll-margin-top`.

### Hero

- Asymmetric 7/5 composition on desktop; copy first and artwork second in DOM and mobile order.
- Eyebrow: compact mono initiative/status line, not a row of marketing badges.
- One H1, one concise lead, doctrine statement, two CTAs maximum.
- Signature command glyph or technical line composition; no fake product dashboard or live telemetry.
- Include a small visible research/development status statement rather than a made-up trust-logo strip.

### Initiative cards

Three cards must differ in role, not just icon color:

1. Technical foundation — AI-FlowStation.
2. Industrial flagship — MexiFLOW Industrial.
3. Founder/community — Tecuani Imperial.

Use labels `FOUNDATION`, `FLAGSHIP APPLICATION`, and `FOUNDER & COMMUNITY`. Each has its own destination and relationship sentence. Avoid equal-card treatment that suggests all three are software products.

### Research/status components

- Filter controls are optional; a short, well-ordered list is preferable to complex JavaScript.
- Status tags always include text.
- Evidence links use descriptive names such as `Read the governance verification record`, not repeated `Learn more`.
- Known limitations sit adjacent to claims, not in an isolated footer disclaimer.
- Use real screenshots only when available, captioned with prototype/demo status and recording date. Never fabricate live dashboards.

### MexiFLOW Industrial components

- Workflow/operations schematic with clearly labeled conceptual versus demonstrated parts.
- Safety boundary panel uses red or gold plus an explicit heading; it is not hidden in low-contrast fine print.
- Repository/local-demo instructions belong in a technical details block, not an embedded fake terminal.
- No machine-control buttons on the public informational website.

### Founder and Tecuani components

- Cormorant Garamond may introduce the founder motto as a large but short quotation-like display; do not attribute new copy as a direct quote without approval.
- Gold rules and engraved-medallion details create ceremony.
- Crown Seat numbers/codenames are archival content, not pricing tiles by default.
- A non-investment statement appears before any future contribution CTA and uses direct language.
- Availability, allocation, physical fulfillment, cryptographic attestation, and bidding UI require real source systems/approved terms; otherwise omit them.

### Forms

Initial launch recommendation: **no custom contact or registration form**. Use real GitHub destinations.

If a future form is approved:

- Real HTTPS endpoint, explicit `action`/integration, server-side validation, spam protection that does not create an accessibility wall, and monitored error handling.
- Label every input; instructions before the field; accessible error summary and field-level errors; preserve user input after failure.
- State what happens to data and link a complete privacy notice before submission.
- Success copy only after the server accepts the submission; promise email only if email delivery is verified.
- Never use LocalStorage as a substitute for registration or store personal data for a demo.
- Provide an honest non-JavaScript fallback or clearly state the requirement before data entry.

### Footer

- Three initiative links with distinct descriptions.
- Research/status, repository, participation, founder, and actual policy/contact links only.
- One concise doctrine/status line; no long legal-looking disclaimer compensating for unclear page content.
- Do not include social icons until the destinations exist and are maintained.

## 6. Visual hierarchy and copy presentation

1. **Page role:** H1 and lead.
2. **Primary action:** one bright CTA.
3. **Relationship/status:** concise initiative label and evidence/status statement.
4. **Supporting explanation:** short sections with descriptive H2s.
5. **Proof and limitations:** visible evidence plates and boundary panels.
6. **Secondary actions:** text/outline CTAs after the visitor has context.

Use headings that convey meaning (`Three initiatives. Distinct responsibilities.`) rather than labels alone (`Ecosystem`). Keep body paragraphs to roughly 40–90 words where practical and use lists for comparisons. Avoid long all-caps text, excessive letter spacing, and neon text shadows.

## 7. Mobile design approach

### Composition

- DOM order follows reading priority: wordmark/menu → hero copy → CTAs → status → artwork → initiative cards.
- H1 wraps intentionally; do not use `<br>` to force a desktop-only break.
- CTAs stack full-width below 480px. A secondary text link may remain inline if it retains a 44px target.
- Artwork is `max-width: 100%`, uses intrinsic dimensions, and never determines text width.
- Initiative cards and evidence plates become one column. The command rail becomes an ordered list with a vertical rule.
- Tables become labeled record cards or use an explicitly labeled, keyboard-accessible horizontal scroll region. Do not shrink pricing/status tables to unreadable text.

### Interaction and accessibility

- Test at 320, 360, 390, 768, 1024, and 1440 CSS px, plus 200% zoom and landscape phone orientation.
- No horizontal page scrolling at 320px; no clipped focus rings or fixed elements covering content.
- Menu, modals, filters, and seat selectors are keyboard operable. Prefer removing nonessential modal behavior over repairing complex interaction.
- If a modal is retained, it needs an accessible name, initial focus, contained focus, Escape close, focus restoration, and a robust scroll strategy.
- Respect `prefers-reduced-motion`; also avoid smooth scrolling for users requesting reduced motion.
- Provide a visible `Skip to main content` link and a `main` landmark on every page.

### Performance

- Prefer inline critical SVG or optimized local SVG/WebP/AVIF assets with explicit dimensions.
- Set a launch budget: homepage compressed initial transfer ≤350KB, JavaScript ≤20KB compressed, no third-party scripts, and no render-blocking font/CSS frameworks.
- Use responsive images and lazy-load below-the-fold raster media; do not lazy-load the LCP image.
- Keep SVG filters and continuous animations out of large hero artwork on low-power phones.

## 8. Motion and interaction rules

- Hover/focus transitions: 120–180ms; only color, border, and small transform changes.
- No perpetual drift, star fields, spinning emblems, pulsing availability indicators, or scroll-jacking.
- One optional hero line reveal may run once, must not delay content, and must be disabled under reduced motion.
- Do not animate numbers or simulate live activity.
- Focus is immediate and clearly visible; it must not rely on a slow transition.

## 9. Brand do / do not examples

| Do | Do not |
|---|---|
| Solid obsidian hero with one engraved command glyph | Multicolor radial-gradient blobs and a generic glowing neural network |
| `AI assists. Operator commands.` as the primary doctrine | Multiple competing slogans before the project is explained |
| Source-linked evidence plates | “99% secure,” invented user counts, or unexplained `VERIFIED` badges |
| Magenta primary CTA with obsidian label | Neon gradients behind every paragraph and button |
| Gold confined to founder/Tecuani material | Gold pricing cards and bidding language on the AI-FlowStation homepage |
| Real repository/prototype screenshots with captions | Fake terminal output, fake live telemetry, or nonfunctional app chrome |
| Original stepped geometry used as a subtle structural motif | Unexplained cultural symbols or claims of historical provenance |
| Restrained typography and generous reading space | Dense 10px metadata, all-caps paragraphs, and dozens of glowing cards |

## 10. Design acceptance criteria

- [ ] The first viewport is recognizably AI-FlowStation and uses obsidian plus the approved accent system—not the current mint-green generic theme.
- [ ] The three initiatives remain distinguishable in grayscale and by text, not just color.
- [ ] Normal text meets WCAG AA 4.5:1; large text 3:1; meaningful control/focus boundaries 3:1 against adjacent colors.
- [ ] Every interactive state—default, hover, focus-visible, active, disabled, error—is defined and tested.
- [ ] Body text is at least 16px, essential metadata at least 13px, and mobile inputs at least 16px.
- [ ] There are no third-party UI trackers, stock AI visuals, fake metrics, or simulated live states.
- [ ] With reduced motion enabled, continuous and smooth-scroll animation is absent and all content remains available.
- [ ] Keyboard focus is visible; skip link, landmarks, heading order, names, and dialog/menu behavior pass manual testing.
- [ ] Pages pass 320px reflow and 200% zoom without two-dimensional scrolling except genuinely necessary labeled data regions.
- [ ] Mobile Lighthouse targets after implementation are ≥95 for Performance, Accessibility, Best Practices, and SEO; LCP ≤2.5s and CLS ≤0.1 under the agreed test profile. These are release targets, not claims about current performance.
- [ ] Homepage meets the agreed asset budgets or has a documented, reviewed exception.
- [ ] Founder/ceremonial visuals never imply Crown Seat investment value, operational availability, or physical fulfillment that has not been approved.
