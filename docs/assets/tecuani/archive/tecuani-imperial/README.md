# TECUANI IMPERIAL — ALAS 2027 · GENERACIÓN FUNDADORA

Public website for the founding generation of a cooperative creator ecosystem connected to AI-FlowStation and MexiFLOW Industrial.

## Quick Start

```bash
# Option 1: Python HTTP server (recommended)
cd /root/tecuani-imperial
python3 -m http.server 8080

# Option 2: Node.js http-server
npx http-server -p 8080

# Option 3: PHP built-in server
php -S localhost:8080
```

Then open http://localhost:8080 in your browser.

## Project Structure

```
tecuani-imperial/
├── index.html          # Main HTML document (8 sections)
├── css/
│   └── main.css        # Complete visual identity system
├── js/
│   └── main.js         # Application logic (ES module)
├── assets/             # Images, fonts, icons (empty - uses inline SVG)
├── components/         # Reusable components (empty - inline in HTML)
└── README.md           # This file
```

## Features Implemented

### 8 Sections (Fully Navigable)
1. **PUERTA IMPERIAL** — Cinematic opening with crown seat reveal (first 10 of 50)
2. **MANIFIESTO** — Why the ecosystem exists, 5 principles
3. **ARCHIVO DE CORONAS** — All 50 seats (10 revealed, 40 reserved)
4. **ECONOMÍA CREADORA** — Interactive 6-step cycle (Crear → Personalizar → Contribuir → Validar → Entregar → Participar en el Valor)
5. **RED ALAS** — Network structure, 4 revelation phases
6. **MEXIFLOW** — Industrial access distinction (Corona vs Creator), governance flow
5. **CÁMARA DE PRENSA** — Official announcement, founder statement, press assets
6. **UNIRSE AL MOVIMIENTO** — Two paths comparison (Corona vs Creator), interest registration

### Visual Identity System
- **Colors**: Obsidian black, charcoal, imperial gold, electric turquoise, neon magenta, signal red
- **Typography**: Space Grotesk (UI), JetBrains Mono (technical), Cormorant Garamond (display)
- **Effects**: Cinematic light, grid drift, aurora glow, scanlines, particle float
- **Theme-aware**: Each section has distinct visual atmosphere

### Interaction System
- Persistent navigation spine (fixed top, collapses to drawer on mobile)
- Smooth scroll navigation with section highlighting
- Keyboard navigation (Alt+Arrow, 1-8 keys)
- Crown seat cards with hover/touch states
- Expandable economy cycle steps (click to expand)
- Path cards with hover states
- Cursor glow follower (desktop only)
- Ambient particle system
- Reduced motion support

### Accessibility
- Semantic HTML5 with ARIA labels
- Skip link for keyboard users
- Focus visible states
- ARIA live regions for announcements
- Keyboard navigation (Tab, Enter, Escape, Alt+Arrows, 1-8 keys)
- Reduced motion support
- High contrast mode support
- Skip link for keyboard navigation

### Responsive Design
- Mobile-first breakpoints: 640px, 768px, 1024px, 900px
- Touch-first interaction model
- Collapsible navigation drawer on mobile
- Flexible grid layouts
- Readable typography at all sizes

## Technical Stack
- **HTML5** — Semantic, accessible markup
- **CSS Custom Properties** — Complete design token system
- **Vanilla ES6+ JavaScript** — No framework dependencies
- **CSS Custom Properties** — Complete design token system
- **IntersectionObserver** — Scroll animations
- **IntersectionObserver** — Staggered card animations
- **requestAnimationFrame** — Cursor glow tracking

## Browser Support
- Chrome 90+
- Firefox 88+
- Safari 14+
- Edge 90+
- Mobile Safari (iOS 14+)
- Chrome for Android 90+

## Development

### Local Development
```bash
# Start server
python3 -m http.server 8080

# Or with live reload (if available)
npx live-server --port 8080
```

### Adding Content

#### Crown Seats
Edit `CROWN_SEATS` array in `js/main.js`:
```javascript
{
  number: 11,
  name: "NOMBRE",
  inspiration: "Descripción de la inspiración",
  revealed: false,
  status: "reserved"
}
```

#### Sections
Add new sections by:
1. Adding HTML section in `index.html`
2. Adding section ID to `state.sections` in `js/main.js`
3. Adding navigation link in nav
4. Adding section styles in CSS

#### Visual Tokens
All colors, spacing, typography in `:root` CSS custom properties in `css/main.css`.

## Visual System Reference

### Color Palette
```css
--color-obsidian: #0a0a0a;        /* Primary background */
--color-charcoal: #1a1a1a;        /* Elevated surfaces */
--color-graphite: #242424;        /* Cards, inputs */
--color-gold: #c9a84c;            /* Primary accent */
--color-turquoise: #00d4aa;       /* Intelligence/active */
--color-magenta: #f03e9e;         /* Creative energy */
--color-signal-red: #ff3344;      /* Warnings/restricted */
--color-ivory: #f5f0e8;           /* Primary text */
```

### Typography Scale
```css
--text-xs: 0.7rem;      --text-base: 0.9375rem;  --text-3xl: 2.5rem;
--text-sm: 0.8125rem;   --text-lg: 1.125rem;     --text-4xl: 3.5rem;
--text-lg: 1.125rem;    --text-xl: 1.375rem;     --text-5xl: 5.5rem;
--text-xl: 1.375rem;    --text-2xl: 1.75rem;     --text-6xl: 8rem;
```

### Spacing Scale
```css
--space-1: 0.25rem;  --space-6: 1.5rem;  --space-16: 4rem;
--space-2: 0.5rem;   --space-8: 2rem;    --space-20: 5rem;
--space-3: 0.75rem;  --space-10: 2.5rem; --space-24: 6rem;
--space-4: 1rem;     --space-12: 3rem;   --space-32: 8rem;
```

## Known Limitations

| Feature | Status | Notes |
|---------|--------|-------|
| Crown seat detail modal | Prototype | Click handlers ready, modal not implemented |
| Interest registration forms | Prototype | Buttons disabled, "Próximamente" |
| Payment processing | Unavailable | Not implemented |
| Seat availability API | Prototype | Static data only |
| Press kit downloads | Prototype | Links placeholder |
| Real JudgeServer integration | Prototype | PEU adapter documented separately |

## Testing Checklist

- [ ] Homepage loads without errors
- [ ] Navigation works (click, keyboard, scroll)
- [ ] All 8 sections accessible
- [ ] Crown preview shows 10 seats
- [ ] Crown grid shows 50 seats (10 revealed)
- [ ] Economy cycle steps expand/collapse
- [ ] Path cards hover states work
- [ ] Mobile navigation drawer works
- [ ] Keyboard navigation (Tab, Escape, Alt+Arrows, 1-8)
- [ ] Reduced motion respected
- [ ] Mobile responsive (320px+)
- [ ] Desktop responsive (1920px+)
- [ ] Print styles work
- [ ] No console errors

## Performance

| Metric | Target |
|--------|--------|
| First Contentful Paint | < 1.5s |
| Largest Contentful Paint | < 2.5s |
| Time to Interactive | < 3s |
| Total Bundle Size | < 150KB (gzipped) |

## Deployment

```bash
# Build for production (minify CSS/JS if desired)
# Deploy static files to any static hosting:
# - Netlify, Vercel, Cloudflare Pages
# - GitHub Pages, GitLab Pages
# - AWS S3 + CloudFront
# - Any static file server
```

## License

Proprietary — TECUANI IMPERIAL 2027. All rights reserved.

---

**TECUANI IMPERIAL** — ALAS 2027 · GENERACIÓN FUNDADORA
*NO ESPERAMOS EL FUTURO. LO COMANDAMOS.*