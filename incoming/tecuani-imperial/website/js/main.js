/**
 * TECUANI IMPERIAL — Main Application Logic
 * ALAS 2027 · GENERACIÓN FUNDADORA
 */

// ============================================================================
// CROWN SEAT DATA
// ============================================================================

const CROWN_SEATS = [
  {
    number: 1,
    name: "PRIMUS",
    inspiration: "Primer asiento. El origen. Donde todo comienza.",
    revealed: true,
    status: "revealed"
  },
  {
    number: 2,
    name: "DUALIS",
    inspiration: "La dualidad. Operador y máquina. Humano e IA. Juntos.",
    revealed: true,
    status: "revealed"
  },
  {
    number: 3,
    name: "TRIADA",
    inspiration: "La trinidad creadora. Diseño, código, ejecución.",
    revealed: true,
    status: "revealed"
  },
  {
    number: 4,
    name: "CUATRO VIENTOS",
    inspiration: "Norte, Sur, Este, Oeste. La expansión en todas direcciones.",
    revealed: true,
    status: "revealed"
  },
  {
    number: 5,
    name: "QUINTESSENCIA",
    inspiration: "La quinta esencia. El elemento que une a los cuatro.",
    revealed: true,
    status: "revealed"
  },
  {
    number: 6,
    name: "SEXTANTE",
    inspiration: "El instrumento de navegación. Rumbo fijo en mar abierto.",
    revealed: true,
    status: "revealed"
  },
  {
    number: 7,
    name: "SEPTIMUS",
    inspiration: "El séptimo día. La finalización. El reposo activo.",
    revealed: true,
    status: "revealed"
  },
  {
    number: 8,
    name: "OCTAVA",
    inspiration: "La octava nota. El retorno armónico. La resonancia.",
    revealed: true,
    status: "revealed"
  },
  {
    number: 9,
    name: "NOVENO",
    inspiration: "El número de la completitud. El umbral del nuevo ciclo.",
    revealed: true,
    status: "revealed"
  },
  {
    number: 10,
    name: "DECIMUS",
    inspiration: "El décimo. La base decimal. La fundación numérica.",
    revealed: true,
    status: "revealed"
  },
  // Seats 11-50 (reserved)
  ...Array.from({ length: 40 }, (_, i) => ({
    number: i + 11,
    name: `ASIENTO ${i + 11}`,
    inspiration: "Identidad por revelar en fases posteriores.",
    revealed: false,
    status: "reserved"
  }))
];

// ============================================================================
// APPLICATION STATE
// ============================================================================

const state = {
  currentSection: 'gate',
  isNavOpen: false,
  cursorPosition: { x: 0, y: 0 },
  reducedMotion: false,
  scrollY: 0,
  sections: [
    'gate',
    'manifesto',
    'crown-archive',
    'creator-economy',
    'alas-network',
    'mexiflow',
    'press-chamber',
    'join'
  ]
};

// ============================================================================
// DOM ELEMENTS CACHE
// ============================================================================

const elements = {
  navSpine: null,
  navLinks: null,
  navToggle: null,
  sections: {},
  navLinksArray: [],
  crownPreview: null,
  crownGrid: null,
  crownReveal: null,
  gateReveal: null,
  cycleSteps: [],
  stepDetails: [],
  pathCards: [],
  joinCta: null,
  cursorGlow: null,
  ambientParticles: null,
  navSpine: null,
  skipLink: null
};

// ============================================================================
// INITIALIZATION
// ============================================================================

document.addEventListener('DOMContentLoaded', async () => {
  // Check reduced motion preference
  state.reducedMotion = window.matchMedia('(prefers-reduced-motion: reduce)').matches;

  // Cache DOM elements
  cacheElements();

  // Initialize components
  initializeNavigation();
  initializeCrownSeats();
  initializeEconomyCycle();
  initializePathCards();
  initializeScrollObserver();
  initializeCursorGlow();
  initializeKeyboardNavigation();
  initializeSkipLink();

  // Initial section visibility
  updateActiveSection('gate');

  // Start entrance animations
  if (!state.reducedMotion) {
    await entranceAnimation();
  }

  // Mark page as loaded
  document.body.classList.add('loaded');

  console.log('TECUANI IMPERIAL initialized — TI-001');
});

// ============================================================================
// ELEMENT CACHING
// ============================================================================

function cacheElements() {
  elements.navSpine = document.querySelector('.nav-spine');
  elements.navLinks = document.querySelector('.nav-links');
  elements.navToggle = document.querySelector('.nav-toggle');
  elements.crownPreview = document.getElementById('crown-preview');
  elements.crownGrid = document.getElementById('crown-grid');
  elements.crownReveal = document.querySelector('.crown-preview');
  elements.gateReveal = document.querySelector('.gate-reveal');
  elements.cycleSteps = document.querySelectorAll('.cycle-step');
  elements.stepDetails = document.querySelectorAll('.step-detail');
  elements.pathCards = document.querySelectorAll('.path-card');
  elements.joinCta = document.querySelector('.join-cta .btn');
  elements.cursorGlow = document.querySelector('.cursor-glow');
  elements.ambientParticles = document.querySelector('.ambient-particles');
  elements.navSpine = document.querySelector('.nav-spine');
  elements.skipLink = document.querySelector('.skip-link');

  // Cache sections
  document.querySelectorAll('.section').forEach(section => {
    elements.sections[section.dataset.section] = section;
  });

  // Cache nav links
  elements.navLinksArray = Array.from(document.querySelectorAll('.nav-link[data-section]'));

  // Cache step triggers and details
  elements.cycleSteps.forEach(step => {
    const trigger = step.querySelector('.step-trigger');
    const detailId = trigger.getAttribute('aria-controls');
    const detail = document.getElementById(detailId);
    if (detail) {
      step.detail = detail;
      step.trigger = trigger;
    }
  });

  // Cache path card buttons
  elements.pathCards.forEach(card => {
    const cta = card.querySelector('.path-cta');
    if (cta) card.cta = cta;
  });
}

// ============================================================================
// NAVIGATION
// ============================================================================

function initializeNavigation() {
  // Nav link clicks
  elements.navLinksArray.forEach(link => {
    link.addEventListener('click', (e) => {
      e.preventDefault();
      const section = link.dataset.section;
      if (section) {
        navigateToSection(section);
      }
    });
  });

  // Section nav buttons (prev/next)
  document.querySelectorAll('.nav-btn[data-section]').forEach(btn => {
    btn.addEventListener('click', (e) => {
      e.preventDefault();
      const section = btn.dataset.section;
      if (section) navigateToSection(section);
    });
  });

  // Gate action buttons
  document.querySelectorAll('.gate-actions .btn[data-section]').forEach(btn => {
    btn.addEventListener('click', (e) => {
      e.preventDefault();
      navigateToSection(btn.dataset.section);
    });
  });

  // Section nav buttons (prev/next in sections)
  document.querySelectorAll('.section-nav .nav-btn[data-section]').forEach(btn => {
    btn.addEventListener('click', (e) => {
      e.preventDefault();
      navigateToSection(btn.dataset.section);
    });
  });

  // Mobile nav toggle
  elements.navToggle.addEventListener('click', toggleMobileNav);

  // Close mobile nav on link click
  elements.navLinks.addEventListener('click', (e) => {
    if (e.target.closest('.nav-link') && window.innerWidth <= 1024) {
      closeMobileNav();
    }
  });

  // Close mobile nav on outside click
  document.addEventListener('click', (e) => {
    if (state.isNavOpen &&
        !elements.navSpine.contains(e.target) &&
        !elements.navToggle.contains(e.target)) {
      closeMobileNav();
    }
  });

  // Handle hash changes
  window.addEventListener('hashchange', () => {
    const hash = window.location.hash.slice(1);
    if (hash && state.sections.includes(hash)) {
      navigateToSection(hash, false);
    }
  });

  // Update nav on scroll
  let scrollTimeout;
  window.addEventListener('scroll', () => {
    clearTimeout(scrollTimeout);
    scrollTimeout = setTimeout(updateActiveSectionOnScroll, 50);
  });
}

function navigateToSection(sectionId, updateHash = true) {
  const section = elements.sections[sectionId];
  if (!section) return;

  // Update URL hash
  if (updateHash) {
    history.pushState(null, '', `#${sectionId}`);
  }

  // Scroll to section
  section.scrollIntoView({ behavior: state.reducedMotion ? 'auto' : 'smooth' });

  // Update active section
  updateActiveSection(sectionId);
}

function updateActiveSection(sectionId) {
  state.currentSection = sectionId;

  // Update nav links
  elements.navLinksArray.forEach(link => {
    const isActive = link.dataset.section === sectionId;
    link.classList.toggle('active', isActive);
    link.setAttribute('aria-current', isActive ? 'page' : 'false');
  });

  // Update section visibility
  Object.entries(elements.sections).forEach(([id, section]) => {
    const isActive = id === sectionId;
    section.classList.toggle('visible', isActive);
    section.setAttribute('aria-hidden', !isActive);
  });

  // Update nav spine background based on section
  updateNavTheme(sectionId);

  // Close mobile nav
  closeMobileNav();
}

function updateActiveSectionOnScroll() {
  const scrollY = window.scrollY + window.innerHeight / 3;
  state.scrollY = window.scrollY;

  let currentSection = 'gate';
  Object.entries(elements.sections).forEach(([id, section]) => {
    const rect = section.getBoundingClientRect();
    if (rect.top <= window.innerHeight / 2 && rect.bottom >= window.innerHeight / 2) {
      currentSection = section.dataset.section;
    }
  });

  if (currentSection !== state.currentSection) {
    updateActiveSection(currentSection);
  }
}

function updateNavTheme(sectionId) {
  const themes = {
    gate: 'gate',
    manifesto: 'manifesto',
    'crown-archive': 'crown',
    'creator-economy': 'economy',
    'alas-network': 'alas',
    mexiflow: 'mexiflow',
    'press-chamber': 'press',
    join: 'join'
  };

  const theme = themes[sectionId] || 'default';
  elements.navSpine.dataset.theme = theme;
}

function toggleMobileNav() {
  state.isNavOpen = !state.isNavOpen;
  elements.navLinks.classList.toggle('open', state.isNavOpen);
  elements.navToggle.classList.toggle('active', state.isNavOpen);
  elements.navToggle.setAttribute('aria-expanded', state.isNavOpen);
  document.body.style.overflow = state.isNavOpen ? 'hidden' : '';
}

function closeMobileNav() {
  if (state.isNavOpen) {
    state.isNavOpen = false;
    elements.navLinks.classList.remove('open');
    elements.navToggle.classList.remove('active');
    elements.navToggle.setAttribute('aria-expanded', 'false');
    document.body.style.overflow = '';
  }
}

// ============================================================================
// CROWN SEATS
// ============================================================================

function initializeCrownSeats() {
  renderCrownPreview();
  renderCrownGrid();
}

function renderCrownPreview() {
  if (!elements.crownPreview) return;

  const revealedSeats = CROWN_SEATS.filter(seat => seat.revealed).slice(0, 10);

  elements.crownPreview.innerHTML = revealedSeats.map(seat => `
    <article class="crown-card" role="listitem" data-seat="${seat.number}">
      <div class="crown-status ${seat.status}" aria-label="Asiento ${seat.status === 'revealed' ? 'revelado' : 'en reserva'}"></div>
      <div class="crown-number">${seat.number.toString().padStart(2, '0')}</div>
      <h3 class="crown-name">${seat.name}</h3>
      <p class="crown-inspiration">${seat.inspiration}</p>
    </article>
  `).join('');
}

function renderCrownGrid() {
  if (!elements.crownGrid) return;

  elements.crownGrid.innerHTML = CROWN_SEATS.map(seat => `
    <article class="crown-card ${seat.status}" role="listitem" data-seat="${seat.number}" tabindex="0">
      <div class="crown-status ${seat.status}" aria-label="Asiento ${seat.status === 'revealed' ? 'revelado' : seat.status === 'reserved' ? 'en reserva' : 'bloqueado'}"></div>
      <div class="crown-number">${seat.number.toString().padStart(2, '0')}</div>
      <h3 class="crown-name">${seat.revealed ? seat.name : `Asiento ${seat.number}`}</h3>
      <p class="crown-inspiration">${seat.revealed ? seat.inspiration : 'Identidad por revelar en fases posteriores.'}</p>
    </article>
  `).join('');

  // Add keyboard support for crown cards
  document.querySelectorAll('#crown-grid .crown-card').forEach(card => {
    card.addEventListener('keydown', (e) => {
      if (e.key === 'Enter' || e.key === ' ') {
        e.preventDefault();
        const seatNumber = parseInt(card.dataset.seat);
        showCrownDetail(seatNumber);
      }
    });
  });
}

function showCrownDetail(seatNumber) {
  const seat = CROWN_SEATS.find(s => s.number === seatNumber);
  if (!seat || !seat.revealed) return;

  // Could open a modal or expand the card
  // For now, just announce to screen readers
  announceToScreenReader(`Asiento ${seat.number}: ${seat.name}. ${seat.inspiration}`);
}

// ============================================================================
// ECONOMY CYCLE INTERACTION
// ============================================================================

function initializeEconomyCycle() {
  document.querySelectorAll('.step-trigger').forEach(trigger => {
    const detailId = trigger.getAttribute('aria-controls');
    const detail = document.getElementById(detailId);

    if (!detail) return;

    trigger.addEventListener('click', () => {
      const isExpanded = trigger.getAttribute('aria-expanded') === 'true';

      // Close all other steps
      document.querySelectorAll('.step-trigger').forEach(t => {
        if (t !== trigger) {
          t.setAttribute('aria-expanded', 'false');
          const d = document.getElementById(t.getAttribute('aria-controls'));
          if (d) d.hidden = true;
        }
      });

      // Toggle current
      const isNowExpanded = !isExpanded;
      trigger.setAttribute('aria-expanded', isNowExpanded);
      detail.hidden = !isNowExpanded;

      if (isNowExpanded) {
        detail.hidden = false;
        // Focus the detail for accessibility
        setTimeout(() => detail.focus(), 50);
      }
    });

    // Keyboard support
    trigger.addEventListener('keydown', (e) => {
      if (e.key === 'Enter' || e.key === ' ') {
        e.preventDefault();
        trigger.click();
      }
    });
  });

  // Close detail when clicking outside
  document.addEventListener('click', (e) => {
    if (!e.target.closest('.cycle-step')) {
      document.querySelectorAll('.step-trigger').forEach(trigger => {
        trigger.setAttribute('aria-expanded', 'false');
        const detail = document.getElementById(trigger.getAttribute('aria-controls'));
        if (detail) detail.hidden = true;
      });
    });
  });
}

// ============================================================================
// PATH CARDS
// ============================================================================

function initializePathCards() {
  document.querySelectorAll('.path-cta').forEach(cta => {
    cta.addEventListener('click', (e) => {
      e.preventDefault();
      const card = cta.closest('.path-card');
      const path = card.dataset.path;
      announceToScreenReader(`Interés registrado para ${path === 'crown' ? 'Asiento de Corona' : 'FlowStation Creator'}. El formulario estará disponible próximamente.`);
    });
  });
}

// ============================================================================
// SCROLL OBSERVER
// ============================================================================

function initializeScrollObserver() {
  if (state.reducedMotion) return;

  const observerOptions = {
    root: null,
    rootMargin: '0px 0px -20% 0px',
    threshold: 0.1
  };

  const observer = new IntersectionObserver((entries) => {
    entries.forEach(entry => {
      if (entry.isIntersecting) {
        entry.target.classList.add('visible');
      }
    });
  }, observerOptions);

  // Observe all sections
  document.querySelectorAll('.section').forEach(section => {
    observer.observe(section);
  });

  // Observe cards and elements for staggered animation
  const cardObserver = new IntersectionObserver((entries) => {
    entries.forEach((entry, index) => {
      if (entry.isIntersecting) {
        setTimeout(() => {
          entry.target.style.opacity = '1';
          entry.target.style.transform = 'translateY(0)';
        }, index * 100);
        cardObserver.unobserve(entry.target);
      }
    }, { rootMargin: '0px 0px -10% 0px' });

  document.querySelectorAll('.crown-card, .structure-card, .phase, .distinction-card, .path-card, .detail-card').forEach(el => {
    el.style.opacity = '0';
    el.style.transform = 'translateY(20px)';
    el.style.transition = 'opacity 0.6s cubic-bezier(0.4, 0, 0.2, 1), transform 0.6s cubic-bezier(0.4, 0, 0.2, 1)';
    cardObserver.observe(el);
  });
}

// ============================================================================
// CURSOR GLOW
// ============================================================================

function initializeCursorGlow() {
  if (state.reducedMotion) return;
  if ('ontouchstart' in window) return; // Disable on touch devices

  const glow = document.querySelector('.cursor-glow');
  if (!glow) return;

  let mouseX = 0;
  let mouseY = 0;
  let glowX = 0;
  let glowY = 0;
  let animationId = null;

  function animate() {
    glowX += (mouseX - glowX) * 0.15;
    glowY += (mouseY - glowY) * 0.15;

    glow.style.transform = `translate(${glowX - 150}px, ${glowY - 150}px)`;
    animationId = requestAnimationFrame(animate);
  }

  document.addEventListener('mousemove', (e) => {
    mouseX = e.clientX;
    mouseY = e.clientY;

    if (!animationId) {
      animate();
    }
  });

  document.addEventListener('mouseenter', () => {
    glow.classList.add('active');
  });

  document.addEventListener('mouseleave', () => {
    glow.classList.remove('active');
  });

  // Cleanup on unload
  window.addEventListener('beforeunload', () => {
    if (animationId) cancelAnimationFrame(animationId);
  });
}

// ============================================================================
// KEYBOARD NAVIGATION
// ============================================================================

function initializeKeyboardNavigation() {
  document.addEventListener('keydown', (e) => {
    // Escape closes mobile nav
    if (e.key === 'Escape' && state.isNavOpen) {
      closeMobileNav();
    }

    // Arrow keys for section navigation
    if (e.altKey && (e.key === 'ArrowDown' || e.key === 'ArrowUp')) {
      e.preventDefault();
      const currentIndex = state.sections.indexOf(state.currentSection);
      const nextIndex = e.key === 'ArrowDown'
        ? Math.min(currentIndex + 1, state.sections.length - 1)
        : Math.max(currentIndex - 1, 0);
      navigateToSection(state.sections[nextIndex]);
    }

    // Number keys 1-8 for sections
    if (e.key >= '1' && e.key <= '8' && !e.ctrlKey && !e.metaKey && !e.altKey) {
      const index = parseInt(e.key) - 1;
      if (index >= 0 && index < state.sections.length) {
        // Only if not in an input
        const active = document.activeElement;
        if (!['INPUT', 'TEXTAREA', 'SELECT'].includes(active.tagName)) {
          e.preventDefault();
          navigateToSection(state.sections[index]);
        }
      }
    }
  });
}

// ============================================================================
// SKIP LINK
// ============================================================================

function initializeSkipLink() {
  // Create skip link if not exists
  if (!document.querySelector('.skip-link')) {
    const skipLink = document.createElement('a');
    skipLink.href = '#main-content';
    skipLink.className = 'skip-link';
    skipLink.textContent = 'Saltar al contenido principal';
    document.body.insertBefore(skipLink, document.body.firstChild);
  }
}

// ============================================================================
// ENTRANCE ANIMATION
// ============================================================================

async function entranceAnimation() {
  const gateContent = document.querySelector('.gate-content');
  const gateHeader = document.querySelector('.gate-header');
  const gateReveal = document.querySelector('.gate-reveal');
  const gateActions = document.querySelector('.gate-actions');
  const gateFooter = document.querySelector('.gate-footer');
  const crownPreview = document.querySelector('.crown-preview');

  // Initial state
  const elements = [gateHeader, gateReveal, gateActions, gateFooter, crownPreview];
  elements.forEach(el => {
    if (el) {
      el.style.opacity = '0';
      el.style.transform = 'translateY(30px)';
      el.style.transition = 'opacity 0.8s cubic-bezier(0.4, 0, 0.2, 1), transform 0.8s cubic-bezier(0.4, 0, 0.2, 1)';
    }
  });

  // Staggered reveal
  const delays = [0, 200, 400, 600, 800];

  for (let i = 0; i < elements.length; i++) {
    const el = elements[i];
    if (el) {
      await sleep(delays[i]);
      el.style.opacity = '1';
      el.style.transform = 'translateY(0)';
    }
  }

  // Animate crown cards
  await sleep(200);
  const crownCards = document.querySelectorAll('.crown-preview .crown-card');
  crownCards.forEach((card, index) => {
    setTimeout(() => {
      card.style.opacity = '1';
      card.style.transform = 'translateY(0)';
    }, index * 100);
  });
}

function sleep(ms) {
  return new Promise(resolve => setTimeout(resolve, ms));
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

function announceToScreenReader(message) {
  const announcer = document.createElement('div');
  announcer.setAttribute('role', 'status');
  announcer.setAttribute('aria-live', 'polite');
  announcer.setAttribute('aria-atomic', 'true');
  announcer.className = 'sr-only';
  announcer.textContent = message;
  document.body.appendChild(announcer);

  setTimeout(() => {
    document.body.removeChild(announcer);
  }, 1000);
}

function sleep(ms) {
  return new Promise(resolve => setTimeout(resolve, ms));
}

// ============================================================================
// PERFORMANCE MONITORING
// ============================================================================

if ('performance' in window) {
  window.addEventListener('load', () => {
    setTimeout(() => {
      const perf = performance.getEntriesByType('navigation')[0];
      if (perf) {
        console.log(`Page load: ${perf.loadEventStart.toFixed(0)}ms`);
        console.log(`DOM ready: ${perf.domContentLoadedEventEnd.toFixed(0)}ms`);
      }
    }, 0);
  });
}

// ============================================================================
// ERROR HANDLING
// ============================================================================

window.addEventListener('error', (e) => {
  console.error('Global error:', e.error);
});

window.addEventListener('unhandledrejection', (e) => {
  console.error('Unhandled rejection:', e.reason);
});

// ============================================================================
// SERVICE WORKER REGISTRATION (Optional)
// ============================================================================

if ('serviceWorker' in navigator) {
  window.addEventListener('load', () => {
    // navigator.serviceWorker.register('/sw.js').catch(() => {});
  });
}

// ============================================================================
// EXPORT FOR TESTING
// ============================================================================

if (typeof module !== 'undefined' && module.exports) {
  module.exports = {
    CROWN_SEATS,
    state,
    navigateToSection,
    announceToScreenReader
  };
}