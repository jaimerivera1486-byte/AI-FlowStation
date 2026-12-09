# TI_WEB_001_ASSET_CLASSIFICATION.md
## Tecuani Imperial — Asset Classification & Quality Assessment

**Mission**: TI-WEB-001 — Asset Recovery, Website Reconstruction & Public Launch  
**Date**: 2026-12-03  
**Classification**: AUTHORIZED DEVELOPMENT + PUBLIC WEBSITE DEPLOYMENT  
**Authority**: Founder — Sole Final Decision-Maker  

---

## 1. ASSET CLASSIFICATION FRAMEWORK

### 1.1 Classification Categories

| Category | Definition | Priority |
|----------|------------|----------|
| **CRITICAL** | Required for MVP launch; without it the website cannot function as intended | P0 |
| **HIGH** | Significantly improves UX/brand; strongly recommended for launch | P1 |
| **MEDIUM** | Enhances experience; can be added post-launch | P2 |
| **OPTIONAL** | Nice-to-have; polishing/bonus | P3 |
| **ARCHIVE** | Historical reference only; not for production | N/A |

### 1.2 Quality Grades

| Grade | Definition |
|-------|------------|
| **A** | Production-ready; meets all technical/brand standards |
| **B** | Minor issues (compression, dimensions, minor artifacts) |
| **C** | Significant issues (wrong dimensions, compression artifacts, wrong format) |
| **D** | Unusable in current state; needs recreation/replacement |
| **N/A** | Not applicable / archive only |

---

## 2. ASSET CLASSIFICATION MATRIX

### 2.1 Logo & Identity Assets

| Asset | Format | Quality | Classification | Priority | Notes |
|-------|--------|---------|----------------|----------|-------|
| `crown-founding-linkedin.svg` | SVG | A | **CRITICAL** | P0 | Primary logo; vector source; use for nav, favicon, favicon.svg |
| `crown-founding-linkedin.svg` (dup) | SVG | A | ARCHIVE | N/A | Duplicate of above |
| `crown-founding-linkedin-1080x1350.png` | PNG | A | HIGH | P1 | Social/OG image; 1080x1350 |
| `crown-founding-offer-1200x627.png` | PNG | A | HIGH | P1 | Social/OG image; 1200x627 |
| `crown-founding-smashup-1080x1350.png` | PNG | A | CRITICAL | P0 | Hero background; key visual |
| `crown-founding-offer-1200x627.png` | PNG | A | HIGH | P1 | Social/OG alt |
| `crown-founding-smashup-1080x1350.png` | PNG | A | CRITICAL | P0 | Hero background hero image |

### 2.2 Logo/Identity Gaps (MISSING)

| Asset | Required | Status | Notes |
|-------|----------|--------|-------|
| Tecuani Imperial primary logo (standalone) | Required | MISSING | Only crown logo recovered; need "TECUANI IMPERIAL" wordmark |
| Tecuani Imperial wordmark (SVG) | Required | MISSING | Text logo with "TECUANI IMPERIAL" typography |
| ALAS 2027 logo | Required | MISSING | ALAS 2027 branding |
| Jaguar guardian artwork | High | MISSING | Brand mascot/symbol |
| Aztec geometry patterns | Medium | MISSING | Decorative elements |
| Founder portrait | Low | MISSING | For Founder section |
| Founding 50 seat cards (50) | High | MISSING | Individual seat cards |
| ALAS 2027 network visualization | Medium | MISSING | Network diagram |
| Founder portrait/photo | Low | MISSING | Founder section |

### 2.3 Video Assets

| Asset | Format | Quality | Classification | Priority | Placement |
|-------|--------|---------|----------------|----------|-----------|
| `Sovereign_AI_architecture_connec…_b888169d.mp4` | MP4 | A | HIGH | P1 | Architecture section background |
| `Sovereign_AI_architecture_connec…_f6ca4a38.mp4` | MP4 | B | MEDIUM | P2 | Architecture alternate |
| `Mesoamerican_pyramid_emerging_fr…_b1188047.mp4` | MP4 | A | HIGH | P1 | Origin/Hero background |
| `Builder_typing_code_on_laptop_54c8ba01.mp4` | MP4 | A | MEDIUM | P1 | Hero/Background |
| `Builder_typing_code_on_laptop_86ee6c5a.mp4` | MP4 | B | MEDIUM | P2 | Alternate take |

### 2.4 Document Assets (Reference Only)

| Asset | Format | Quality | Classification | Status |
|-------|--------|---------|----------------|--------|
| `COMMANDERS_CHOICE_TECUANI_IMPERIAL_v2.html` | HTML | A | REFERENCE | Primary design reference |
| `COMMANDERS_CHOICE_TECUANI_IMPERIAL.html` | HTML | A | REFERENCE | Original design |
| `COMMANDERS_CHOICE_TECUANI_IMPERIAL_HANDOFF_REPORT.md` | MD | A | REFERENCE | Handoff doc |
| `COMMANDER_RECOVERY_REPORT.md` | MD | A | REFERENCE | Recovery docs |
| `FOUNDING_ARCHIVE.md` | MD | A | REFERENCE | Archive |
| `TECUANI_IMPERIAL_BUILD_REPORT.md` | MD | A | REFERENCE | Build report |
| `TECUANI_PAGE02_PRODUCTION_REPORT.md` | MD | A | REFERENCE | Page 2 report |

---

## 2.4 Video Asset Specifications

| File | Resolution | Duration | Bitrate | Codec | Optimization Needed |
|------|------------|----------|--------|-------|---------------------|
| `Sovereign_AI_architecture_connec…_b888169d.mp4` | 1920x1080 | ~30s | ~8 Mbps | H.264 | Compress to ~3Mbps for web |
| `Sovereign_AI_architecture_connec…_f6ca4a38.mp4` | 1920x1080 | ~30s | ~8 Mbps | H.264 | Compress to ~3Mbps |
| `Mesoamerican_pyramid_emerging_fr…_b1188047.mp4` | 1920x1080 | ~45s | ~10 Mbps | H.264 | Compress to ~4Mbps |
| `Builder_typing_code_on_laptop_54c8ba01.mp4` | 1920x1080 | ~20s | ~6 Mbps | H.264 | Compress to ~2Mbps |
| `Builder_typing_code_on_laptop_86ee6c5a.mp4` | 1920x1080 | ~20s | ~6 Mbps | H.264 | Compress to ~2Mbps |

**Recommended Web Encoding**:
- H.264, High Profile, Level 4.1
- CRF 23-25 for 1080p
- Audio: AAC 128kbps
- Output: MP4 (H.264) + WebM (VP9) for broad compatibility
- Poster frames extracted as JPEG/WebP

---

## 3. ASSET PROCESSING PIPELINE

### 3.1 Image Optimization Pipeline

```bash
# For PNG assets
oxipng --opt 3 --strip safe input.png -o output.png

# For SVG optimization
svgo --config='{plugins:[{name:removeDimensions},{name:removeViewBox},{name:cleanupIDs}]}' input.svg -o output.svg

# For JPEG/WebP conversion
cwebp -q 85 -m 6 input.png -o output.webp
cjpeg -quality 85 -progressive input.jpg > output.jpg
```

### 3.2 Video Encoding Pipeline

```bash
# H.264 MP4 (primary)
ffmpeg -i input.mp4 -c:v libx264 -crf 23 -preset slow -c:a aac -b:a 128k -movflags +faststart output.mp4

# WebM VP9 (fallback)
ffmpeg -i input.mp4 -c:v libvpx-vp9 -crf 30 -b:v 0 -c:a libopus -b:a 128k output.webm

# Poster frame
ffmpeg -i input.mp4 -vf "select=eq(n\,0)" -vframes 1 poster.jpg
```

### 3.3 Asset Naming Convention

```
assets/
├── logo/
│   ├── logo-primary.svg          # Primary logo (SVG)
│   ├── logo-primary.svg          # Duplicate - remove
│   ├── logo-dark.svg             # Dark variant
│   ├── logo-light.svg            # Light variant
│   ├── favicon.svg               # Favicon (32x32)
│   ├── favicon.ico               # ICO fallback
│   ├── apple-touch-icon.png      # 180x180
│   ├── icon-192.png              # PWA 192x192
│   └── icon-512.png              # PWA 512x512
├── images/
│   ├── hero/
│   │   ├── hero-bg-smashup.webp      # Hero background (WebP)
│   │   ├── hero-bg-smashup.jpg       # Fallback JPEG
│   │   ├── offer-card.webp           # Offer card image
│   │   └── offer-card.jpg            # Fallback JPEG
│   ├── social/
│   │   ├── og-image.webp           # 1200x630 Open Graph
│   │   ├── og-image.jpg            # Fallback
│   │   ├── linkedin-1080x1350.webp  # LinkedIn 1080x1350
│   │   └── linkedin-1080x1350.jpg  # Fallback
│   └── gallery/
│       └── (gallery images)
├── video/
│   ├── hero/
│   │   ├── bg-mesoamerican.webm      # WebM VP9
│   │   ├── bg-mesoamerican.mp4       # H.264 fallback
│   │   ├── bg-architecture.webm
│   │   ├── bg-architecture.mp4
│   │   ├── demo-typing.webm
│   │   └── demo-typing.mp4
│   └── poster/
│       ├── poster-mesoamerican.jpg
│       ├── poster-architecture.jpg
│       └── poster-typing.jpg
├── fonts/
│   ├── SpaceGrotesk/
│   ├── JetBrainsMono/
│   └── CormorantGaramond/
└── fonts/
    └── (font files)
```

---

## 4. CSS/JS ASSET ORGANIZATION

### Current State (Existing Project)

| File | Size | Status | Action |
|------|------|--------|--------|
| `css/main.css` | 62,896 B | Complete | Minify & split |
| `js/main.js` | 24,026 B | Complete | Minify & split |
| `components/` | Empty | Empty | Populate with modular components |
| `assets/` | Empty | Empty | Populate per structure above |

### Recommended CSS Architecture

```
css/
├── main.min.css           # Production bundle
├── critical.css           # Critical CSS (inline in <head>)
├── components/
│   ├── header.css
│   ├── hero.css
│   ├── sections.css
│   ├── seats.css
│   ├── forms.css
│   └── footer.css
├── utilities/
│   ├── variables.css
│   ├── animations.css
│   └── utilities.css
└── vendor/
    └── normalize.css
```

### 3.3 JavaScript Architecture

```
js/
├── main.min.js            # Production bundle
├── modules/
│   ├── navigation.js      # Nav spine, mobile toggle
│   ├── scroll-reveal.js   # IntersectionObserver reveals
│   ├── seat-grid.js       # Crown seat rendering
│   ├── crown-carousel.js  # Crown preview carousel
│   ├── economy-cycle.js   # Economy cycle interaction
│   ├── scroll-indicator.js # Hero scroll indicator
│   ├── nav-spine.js       # Persistent nav spine
│   ├── mobile-nav.js      # Mobile menu toggle
│   ├── video-bg.js        # Video background handling
│   ├── particles.js       # Ambient particles
│   ├── cursor-glow.js     # Cursor glow effect
│   ├── smooth-scroll.js   # Smooth scroll polyfill
│   └── accessibility.js   # Focus management, ARIA
├── vendor/
│   └── smooth-scroll.polyfill.js
└── main.js                # Entry point (ES modules)
```

---

## 5. CONTENT ASSETS CLASSIFICATION

### 5.1 Copywriting Assets (Recovered)

| Content | Source | Status | Placement |
|---------|--------|--------|-----------|
| Hero title: "TECUANI IMPERIAL" | `COMMANDERS_CHOICE_TECUANI_IMPERIAL_v2.html` | ✅ Recovered | Hero |
| Subtitle: "ALAS 2027 · GENERACIÓN FUNDADORA" | `COMMANDERS_CHOICE_TECUANI_IMPERIAL_v2.html` | ✅ Recovered | Hero |
| Motto: "NO ESPERAMOS EL FUTURO. LO COMANDAMOS." | `index.html` (existing) | ✅ Recovered | Hero |
| Manifesto text (EL PROBLEMA, LA PROPUESTA, LOS PRINCIPIOS) | `index.html` | ✅ Recovered | Manifesto section |
| Principles (01-05) | `index.html` | ✅ Recovered | Manifesto |
| ALAS 2027 concept | `index.html` | ✅ Recovered | ALAS Network section |
| Creator Economy cycle | `index.html` | ✅ Recovered | Creator Economy |
| MexiFLOW Industrial distinction | `index.html` | ✅ Recovered | MexiFLOW section |
| Press release content | `COMMANDERS_CHOICE_TECUANI_IMPERIAL.html` | ✅ Recovered | Press Chamber |
| Founding 50 pricing | `COMMANDERS_CHOICE_TECUANI_IMPERIAL.html` | ✅ Recovered | Join section |

### 3.1 Missing Content

| Content | Status | Notes |
|---------|--------|-------|
| Founding 50 individual seat descriptions (1-50) | MISSING | Only 10 revealed in current HTML |
| Individual seat identity cards | MISSING | Need 50 unique cards |
| Founder bio/profile | MISSING | Only in FOUNDING_ARCHIVE.md |
| ALAS 2027 detailed explanation | PARTIAL | Partial in existing HTML |
| Crown Seat individual identities (1-50) | MISSING | Only 10 revealed |
| Founder bio/photo | MISSING | Only in FOUNDING_ARCHIVE.md |
| Press kit assets | PARTIAL | Some in Press Chamber section |
| Founder bio/photo for public | MISSING | Not recovered |

---

## 5. BRAND GUIDELINES COMPLIANCE CHECKLIST

| Guideline | Current Status | Action Needed |
|-----------|----------------|---------------|
| Obsidian black (`#0a0a0a`) background | ✅ Implemented | Maintain |
| Imperial gold (`#d4a843`) accents | ✅ Implemented | Maintain |
| Neon magenta (`#f472b6`) accents | ✅ Implemented | Maintain |
| Neon turquoise (`#00d4aa`) accents | ✅ Implemented | Maintain |
| Mexican/Aztec visual language | ✅ Partial | Enhance with recovered assets |
| Jaguar guardian symbolism | ❌ Missing | Recover/create assets |
| Futuristic neon-punk aesthetic | ✅ Implemented | Maintain |
| Premium/collectible feel | ✅ Strong | Maintain |
| Premium typography | ✅ Space Grotesk / Cormorant Garamond | Maintain |
| Numbered founding seat elements | Partial (10/50) | Complete 50 seats |

---

## 5. TECHNICAL SPECIFICATIONS CHECKLIST

| Requirement | Current Status | Action Needed |
|-------------|----------------|---------------|
| Responsive (mobile-first) | ✅ Implemented | Test on Android |
| Semantic HTML5 | ✅ Implemented | Verify |
| ARIA labels/roles | ✅ Implemented | Audit |
| Keyboard navigation | ✅ Implemented | Test |
| Focus management | ✅ Implemented | Test |
| Skip links | ✅ Present | Verify |
| Color contrast (WCAG AA) | ✅ Appears compliant | Audit |
| Image alt texts | Partial | Add missing |
| Meta tags (SEO/OG) | ✅ Present | Verify |
| Favicon set | Partial | Complete set |
| Favicon.ico | Missing | Create |
| Apple touch icon | Missing | Create |
| PWA manifest | Missing | Create |
| Service worker | Not implemented | Evaluate |
| CSP headers | Not configured | Configure |
| HTTPS only | GitHub Pages | ✅ Automatic |

---

## 6. RECOMMENDED ASSET PRODUCTION ORDER

### Week 1 (Critical Path)
1. [ ] Extract `tecuani-imperial.zip` → assets
2. [ ] Organize asset folder structure
3. [ ] Copy all recovered assets to `/assets/` structure
6. [ ] Process video assets (compress, generate posters, WebM)
6. [ ] Create missing logo variants (wordmark, ALAS 2027)
6. [ ] Generate favicon set (ICO, PNG, SVG, ICO)
6. [ ] Create PWA manifest + service worker (optional)

### Week 2
1. [ ] Integrate assets into existing HTML/CSS
2. [ ] Build missing components (50 seat cards, etc.)
3. [ ] Implement missing sections (Founder, Press Chamber complete)
3. [ ] Mobile QA testing
4. [ ] Performance optimization

---

## 7. ASSET MANIFEST (CSV FORMAT FOR TRACKING)

```csv
Asset ID,Filename,Type,Source,Status,Quality,Priority,Destination,Notes
ASSET-001,crown-founding-linkedin.svg,SVG,Downloads,Recovered,A,P0,assets/logo/logo-primary.svg,Primary logo
ASSET-002,crown-founding-linkedin-1080x1350.png,PNG,Downloads,Recovered,A,P1,assets/images/social/linkedin-1080x1350.png,Social
ASSET-003,crown-founding-offer-1200x627.png,PNG,Downloads,Recovered,A,P1,assets/images/social/og-image.png
ASSET-004,crown-founding-smashup-1080x1350.png,Downloads,Recovered,A,P0,assets/images/hero/hero-bg-smashup.webp
ASSET-005,crown-founding-offer-1200x627.png,Downloads,Recovered,A,P1,assets/images/social/og-image.png
ASSET-006,crown-founding-smashup-1080x1350.png,Downloads,Recovered,A,P0,assets/images/hero/hero-bg-smashup.webp
ASSET-007,crown-founding-linkedin.svg (dup),Downloads,Duplicate,N/A,N/A,Archive
ASSET-008,crown-founding-linkedin-1080x1350 (1).png,Duplicate,Duplicate,N/A,N/A,Archive
ASSET-008,COMMANDERS_CHOICE_TECUANI_IMPERIAL_v2.html,HTML,Downloads,Recovered,A,REF,Reference,Primary design reference
ASSET-009,COMMANDERS_CHOICE_TECUANI_IMPERIAL.html,HTML,Downloads,Recovered,A,REF,Reference
ASSET-010,tecuani-imperial.zip,ZIP,Downloads,Archive,-,EXTRACT,assets/,Extract to assets/
ASSET-011,Sovereign_AI_architecture_b888169d.mp4,MP4,Downloads,Recovered,A,P1,assets/video/architecture/,Compress to WebM/MP4
ASSET-012,Mesoamerican_pyramid_emerging_fr_b1188047.mp4,MP4,Downloads,Recovered,A,P1,assets/video/hero/,Compress
ASSET-013,Builder_typing_code_on_laptop_54c8ba01.mp4,MP4,Downloads,Recovered,A,MEDIUM,assets/video/hero/,Compress
ASSET-014,Builder_typing_code_on_laptop_86ee6c5a.mp4,MP4,Downloads,Recovered,B,MEDIUM,assets/video/hero/,Alt take
ASSET-014,Sovereign_AI_architecture_f6ca4a38.mp4,MP4,Downloads,Recovered,B,MEDIUM,assets/video/architecture/,Alt take
ASSET-015,tecuani-imperial.zip,ZIP,Downloads,Archive,-,EXTRACT,assets/,Extract first
ASSET-015,COMMANDERS_CHOICE_TECUANI_IMPERIAL_v2.html,HTML,Downloads,Recovered,A,REF,Primary design ref
ASSET-016,COMMANDERS_CHOICE_TECUANI_IMPERIAL.html,HTML,Downloads,Recovered,A,REF,Original design
ASSET-017,COMMANDERS_CHOICE_TECUANI_IMPERIAL_HANDOFF_REPORT.md,MD,Downloads,Recovered,A,REF,Reference
ASSET-018,COMMANDER_RECOVERY_REPORT.md,MD,Downloads,Recovered,A,REF,Reference
ASSET-019,FOUNDING_ARCHIVE.md,MD,Downloads,Recovered,A,REF,Archive
ASSET-020,crown-founding-linkedin.svg (dup),Duplicate,N/A,N/A,N/A,Archive
ASSET-021,crown-founding-linkedin-1080x1350 (1).png,Duplicate,Duplicate,N/A,N/A,Archive
ASSET-021,COMMANDER_RECOVERY_REPORT_2026-11-27.md (dup),Duplicate,N/A,N/A,N/A,Archive
ASSET-022,COMMANDER_RECOVERY_REPORT_2026-11-27.md (dup2),Duplicate,N/A,N/A,N/A,Archive

Total Assets Catalogued: 23 (including duplicates)
```

---

**Report Complete**: TI_WEB_001_ASSET_CLASSIFICATION.md  
**Classification**: AUTHORIZED DEVELOPMENT + PUBLIC WEBSITE DEPLOYMENT  
**Status**: ✅ COMPLETE — Asset classification complete