ASSET AND DEPENDENCY MAP — COMPLETE MAPPING OF ALL WEBSITE RESOURCES
===================================================================

================================================================
VERSION 1: TECUANI IMPERIAL / ALAS CROWN SEATS
----------------------------------------------

Physical File Paths (/root/tecuani-imperial/):

1. index.html
   - Size: 56321 bytes (incoming) / 911 lines (git e6196cc version)
   - MD5: 1e7180f1b093973bb25125d8417640e3
   - Type: Main HTML entry point
   - Depends on: css/main.css, js/main.css, js/main.js
   - Status: ✓ Present and non-empty

2. css/main.css
   - Size: 62896 bytes
   - MD5: 2128a489a7c34a50a975ab35184550d0
   - Type: Critical CSS stylesheet
   - Contains: Design tokens (:root variables), layout, responsive rules,
     seat grid styling, token visualization, chapter badges, CTA styles
   - Depends on: None (standalone stylesheet)
   - Provided by: ✓ Present
   - Used by: index.html

3. js/main.js
   - Size: 24026 bytes (24026 bytes exact)
   - MD5: 8da35729067f70e29e7b9963d3872b03
   - Type: Critical JavaScript interactions
   - Contains: Crown Seat data (CROWN_SEATS array of 50 objects), state management,
     navigateToSection(), renderCrownGrid(), renderCrownPreview(), showCrownDetail(),
     initializeCrownSeats(), initializeEconomyCycle(), initializePathCards(),
     seat click handlers, keydown handlers, screen reader announcements
   - DOMContentLoaded event listener for initialization
   - Depends on: index.html DOM structure
   - Provided by: ✓ Present
   - Used by: index.html (for all interactive functionality)

4. Assets directory (/root/tecuani-imperial/assets/)
   - Expected: Images, fonts, icons
   - Actual: Empty directory (no files found)
   - Note: CSS references fonts from Google Fonts (external URLs):
     - fonts.googleapis.com: Cinzel, Inter
     - fonts.gstatic.com: font download
   - No local asset files

5. Components directory (/root/tecuani-imperial/components/)
   - Expected: React/Vue/components or similar
   - Actual: Empty directory (no files found)
   - Note: HTML is self-contained; no frontend framework components

Git-referenced Content (from commit e6196cc):

6. docs/commanders-choice.html
   - 2119 lines, MD5: 0d80a9434d25a673928d3b210e44d57a
   - Full TECUANI IMPERIAL / ALAS website with Crown Seats, Master Token,
   - Chapter Registry, Gallery, Founding Archive
   - Git branch: website/research-founding50, main, mission/001-foundation

7. docs/index.html (git e6196cc)
   - Contains first 911 lines identical to physical /root/tecuani-imperial/index.html
   - The remaining content is the Founding Archive and other sections
   - Same MD5 for first 911 lines as physical file

8. docs/FOUNDING_ARCHIVE.md
   - 335 lines (added in commit e6196cc)
   - Provenance classification system (VERIFIED, FOUNDER-ORIGINATED, PROPOSED)
   - Critical for understanding the foundational identity classifications
   - Unique to this git commit

Dependencies Summary — Version 1:
- index.html depends on: css/main.css, js/main.js
- css/main.css is standalone (no JS dependency)
- js/main.js depends on: DOMContentLoaded, specific HTML element IDs
- Google Fonts external dependencies:
  - https://fonts.googleapis.com/css2?family=Cinzel:wght@400;600;700;900&family=Inter:wght@300;400;500;600;700&display=swap
  - https://fonts.gstatic.com (font download)
- No local asset files; all critical content embedded in HTML

================================================================
VERSION 2: AI-FLOWSTATION × MEXIFLOW INDUSTRIAL
-------------------------------------------------

Physical File Paths (/root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/):

1. index.html
   - Size: 56321 bytes
   - MD5: 1e7180f1b093973bb25125d8417640e3
   - Type: Main HTML entry point
   - Depends on: Embedded CSS (no separate CSS file)
   - Status: ✓ Present and non-empty
   - NOTE: Byte-identical to /root/tecuani-imperial/index.html (same MD5)
   - However: This is the TECUANI IMPERIAL version, NOT the MexiFLOW Industrial version

Git-referenced Content (from commit 3f8f2a7):

2. docs/index.html (git 3f8f2a7)
   - 2301 lines, MD5: de71a8d0c0fa3f8a82f3228fdd7e3580
   - AI-FlowStation × MexiFLOW Industrial public website
   - Git branch: website/public-launch, main, origin/website/public-launch
   - Contains embedded CSS (design tokens, 200+ custom properties)
   - No separate CSS file — all styles inline

3. docs/index.html (git 16845f6/4c45280 — initial version)
   - 74 lines very early prototype
   - Same CSS structure foundation as 3f8f2a7 but much simpler

4. dashboard/assets/flowstation-design.css
   - Present in git workspace but NOT in website/ directory
   - Part of dashboard component library, not the website
   - Meant for dashboard application, not public website

5. dashboard/assets/flowstation-core.js
   - Present in git workspace but NOT in website/ directory
   - Part of dashboard application, not public website

6. dashboard/assets/components/*.js (13 component files)
   - live-execution.js, authority-strip.js, command-rail.js, etc.
   - Dashboard application components, not website

7. dashboard/flow_operations.html, dashboard/flow-operations.html
   - Flow operations pages, not the public website

Git-referenced Content (from commit ff6c44f "MISSION 025"):

8. src/pipeline/mexiflow_dashboard.py
   - Python HTTP dashboard server with real-time API endpoints
   - Not a website file; backend Python server
   - API endpoints: /api/status, /api/pipeline, /api/rooms, /api/engine,
     /api/security, /api/resources, /api/audit, /api/identity

9. start_mexiflow.sh, stop_mexiflow.sh
   - Startup/shutdown scripts for MexiFLOW Industrial
   - Not website files

Dependencies Summary — Version 2:
- index.html is STANDALONE — NO external CSS file dependency
- All design tokens embedded as CSS custom properties (:root { --bg: #0b1110; ... })
- NO JavaScript files — no client-side scripting
- Google Fonts external dependencies (embedded in HTML):
  - https://fonts.googleapis.com/css2?family=Space+Grotesk:wght@400;600;700&family=IBM+Plex+Sans:wght@400;500;600&family=JetBrains+Mono:wght@400;500&display=swap
  - https://fonts.gstatic.com (font download)
- No local asset directory — all content inline
- No JavaScript dependencies (by design — operator-controlled, no client interactions required)

================================================================
VERSION 3: AI-FLOWSTATION FOUNDING 50 — GOLDEN COMMAND
--------------------------------------------------------

Physical File Paths:

1. docs/founding-50.html
   - Size: 1844 lines
   - Present in: website/research-founding50 branch, main branch
   - Unique file — no duplicate across different paths

Dependencies — Version 3:
- Self-contained HTML with embedded CSS (design tokens, ~150 lines)
- Google Fonts external dependencies:
  - https://fonts.googleapis.com/css2?family=JetBrains+Mono:wght@400;600;700&family=Space+Grotesk:wght@400;500;600;700&display=swap
  - https://fonts.gstatic.com (font download)
- No JavaScript dependencies noted in the file content
- No separate CSS or JS files

================================================================
ASSET EXTERNAL DEPENDENCIES (across all versions):

1. Google Fonts — ALL versions reference external font URLs
   - Version 1: https://fonts.googleapis.com/css2?family=Cinzel:wght@400;600;700;900&family=Inter:wght@300;400;500;600;700&display=swap
   - Version 2: https://fonts.googleapis.com/css2?family=Space+Grotesk:wght@400;600;700&family=IBM+Plex+Sans:wght@400;500;600&family=JetBrains+Mono:wght@400;500&display=swap
   - Version 3: https://fonts.googleapis.com/css2?family=JetBrains+Mono:wght@400;600;700&family=Space+Grotesk:wght@400;500;600;700&display=swap

2. Google Fonts CDN — All versions:
   - fonts.googleapis.com (CSS redirect)
   - fonts.gstatic.com (actual font font files)
   - Potential failure point if CDN is unavailable
   - All versions have fallback font stacks in CSS

3. No other external JavaScript libraries
   - No jQuery, no React, no Vue, no other frameworks
   - Vanilla JavaScript only (Version 1)
   - No JavaScript (Versions 2 and 3 by design)

================================================================
ASSET FAILURES AND BROKEN REFERENCES

1. Assets directory (/root/tecuani-imperial/assets/) is EMPTY
   - Expected: Images, fonts, icons
   - Actual: No files
   - Impact: LOW — all fonts referenced via external Google Fonts URLs
   - No broken asset references within the HTML itself

2. CSS external font references could fail
   - Google Fonts CDN dependency
   - Mitigation: Font fallback stacks in :root {}
   - Impact: MEDIUM — fonts would fall back to system fonts

3. No JavaScript runtime errors expected
   - Version 1: JS is present but self-contained
   - Version 2: No JS — no runtime risks
   - Version 3: No JS noted — no runtime risks

4. No missing image references (no <img> tags with src attributes in any version)
   - All visual content is either SVG embedded in CSS/HTML or CSS-generated
   - No external image file references

================================================================
RELATIVE PATH CORRECTNESS

1. /root/tecuani-imperial/index.html — references css/main.css and js/main.js
   - Paths are relative to /root/tecuani-imperial/ directory
   - css/main.css: "css/main.css" — CORRECT relative path
   - js/main.js: "js/main.js" — CORRECT relative path
   - Status: ✓ Paths are correct

2. /root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/index.html
   - Same structure as /root/tecuani-imperial/
   - Paths are correct relative to that directory
   - Status: ✓ Paths are correct

3. Git docs/ versions reference no external files — all embedded
   - Status: ✓ No relative path issues

================================================================
ASSET AND DEPENDENCY MAP — SUMMARY TABLE

+----------------------+-------------------------------+----------+------------------+
| Asset Path           | Type                          | Version  | Dependency Status|
+----------------------+-------------------------------+----------+------------------+
| /root/tecuani-imperial/index.html  | HTML entry point             | v1       | ✓ Present        |
| /root/tecuani-imperial/css/main.css| Critical CSS                 | v1       | ✓ Present        |
| /root/tecuani-imperial/js/main.js  | Critical JS interactions     | v1       | ✓ Present        |
| /root/tecuani-imperial/assets/     | Empty asset directory         | v1       | ✗ Empty (no impact)|
| /root/Flow.../website/index.html | HTML entry point (copy)     | v1 copy  | ✓ Present        |
| /root/Flow.../website/css/main.css | CSS stylesheet (copy)       | v1 copy  | ✓ Present        |
| /root/Flow.../website/js/main.js   | JS interactions (copy)       | v1 copy  | ✓ Present        |
| /root/FlowStation/docs/index.html | HTML (MexiFLOW Industrial)  | v2       | ✓ Present        |
| N/A                  | Embedded CSS (no separate file)| v2       | ✓ Standalone     |
| N/A                  | No JS (by design)             | v2       | ✓ No runtime risk|
| /root/FlowStation/docs/founding-50.html | HTML (Founding 50)       | v3       | ✓ Present        |
| N/A                  | Embedded CSS                 | v3       | ✓ Standalone     |
+----------------------+-------------------------------+----------+------------------+

================================================================
KEY FINDING: The incoming website (/root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/)
is a byte-for-byte copy of the original (/root/tecuani-imperial/).
Both contain Version 1 (TECUANI IMPERIAL) content, NOT Version 2
(AI-FlowStation × MexiFLOW Industrial). The MexiFLOW Industrial version
exists only in git branches (website/public-launch, main) and in the
/docs/ directory at /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/.