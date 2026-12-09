DUPLICATE AND SIMILARITY REGISTER — HASH-BASED COMPARISON
=========================================================

IDENTICAL FILES (byte-for-byte match, same MD5 hash):

1. /root/tecuani-imperial/index.html ↔ /root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/index.html
   - MD5: 1e7180f1b093973bb25125d8417640e3
   - Size: 56321 bytes (index.html), 911 lines
   - Status: EXACT DUPLICATE — transfer package copy matches original exactly
   - Also matches: /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/index.html (git version 3f8f2a7,
     but this is the AI-FlowStation × MexiFLOW Industrial version — different content despite same path structure)

2. /root/tecuani-imperial/css/main.css ↔ /root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/css/main.css
   - MD5: 2128a489a7c34a50a975ab35184550d0
   - Size: 62896 bytes
   - Status: EXACT DUPLICATE — CSS stylesheet matches exactly

3. /root/tecuani-imperial/js/main.js ↔ /root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/js/main.js
   - MD5: 8da35729067f70e29e7b9963d3872b03
   - Size: 24026 bytes
   - Status: EXACT DUPLICATE — JavaScript matches exactly

GIT CONTENT DUPLICATES (same commit hash, different paths):

4. /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/commanders-choice.html across branches:
   - Git commit e6196cc: TECUANI IMPERIAL / ALAS version (2119 lines, MD5: 0d80a9434d25a673928d3b210e44d57a)
   - Git commit mission/001-foundation: Same TECUANI IMPERIAL content (e6196cc is ancestor)
   - Git commit website/research-founding50: Same TECUANI IMPERIAL content
   - These are all the SAME content across different branches that share commit e6196cc as ancestor

5. /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/index.html across branches:
   - Git commit 3f8f2a7: AI-FlowStation × MexiFLOW Industrial version (2301 lines, MD5: de71a8d0c0fa3f8a82f3228fdd7e3580)
   - Git commit website/public-launch: Same content (16845f6 is ancestor, 47d46a6 enables Pages)
   - Git commit ff6c44f: Same content (MISSION 025)
   - Git commit main: Merged content including 3f8f2a7
   - These are all descendants/shares of the same commit lineage

6. /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/founding-50.html
   - Present in: website/research-founding50 branch, main branch
   - Same content across both branches (gold/cyan Founding 50 variant)
   - Unique file — no duplicate across different commit hashes

SIMILAR BUT NOT IDENTICAL (thematically related, different content/design):

7. /root/tecuani-imperial/index.html vs /root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/index.html
   - Status: Identical (see #1 above)
   - These are true duplicates, not similar

8. CSS color schemes: TECUANI IMPERIAL vs AI-FlowStation × MexiFLOW Industrial
   - TECUANI IMPERIAL: --obsidian: #0A0A0C, --imperial-gold: #C9A34A, --neon-magenta: #FF2D9B, --turquoise: #28C7C0
   - AI-FlowStation × MexiFLOW Industrial: --bg: #0b1110, --mint: #83e0b3, --gold: #d6c18a
   - Different design systems, color palettes, and font families
   - TECUANI IMPERIAL: Cinzel + Inter fonts
   - AI-FlowStation × MexiFLOW Industrial: Space Grotesk + IBM Plex Sans + JetBrains Mono fonts
   - Thematics: TECUANI is "founder-originated sovereign identity" while MexiFLOW is "operator-controlled local-first AI engineering"

9. Founding 50 concepts: TECUANI IMPERIAL ALAS version vs Founding 50 Golden Command version
   - Both have 50-seat concept, chapter registries, master tokens
   - Different color schemes: ALAS = obsidian/imperial gold/neon magenta/turquoise; Golden Command = obsidian/gold/cyan
   - Different codenames and lineages
   - ALAS version: PROPOSED funding model ($1,000 per seat, one-time fundraiser)
   - Golden Command version: Also has pricing but labeled "PROPOSED" with transparency disclaimer
   - Different visual designs but thematically similar (both are "50 Crown Seats" presentations)

NO UNIQUE DUPLICATES MISSED:

- All JS files across versions are different (TECUANI IMPERIAL has 778 lines of interactions;
  AI-FlowStation version has no separate JS; Founding 50 has its own script)
- All CSS files are either embedded or version-specific
- HTML structures differ significantly between the three website versions
- No false positives in hash-based comparison

================================================================
HASH SUMMARY TABLE:

+---------------------------+--------------------------------------+--------+
| File Path                 | MD5 Hash                             | Status |
+---------------------------+--------------------------------------+--------+
| /root/tecuani-imperial/index.html    | 1e7180f1b093973bb25125d8417640e3  | dup    |
| /root/Flow/Stall-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/index.html | 1e7180f1b093973bb25125d8417640e3  | dup    |
| /root/tecuani-imperial/css/main.css | 2128a489a7c34a50a975ab35184550d0  | dup    |
| /root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/css/main.css | 2128a489a7c34a50a975ab35184550d0  | dup    |
| /root/tecuani-imperial/js/main.js   | 8da35729067f70e29e7b9963d3872b03  | dup    |
| /root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/js/main.js | 8da35729067f70e29e7b9963d3872b03  | dup    |
| /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/index.html (git 3f8f2a7) | de71a8d0c0fa3f8a82f3228fdd7e3580 | unique |
| /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/commanders-choice.html (git e6196cc) | 0d80a9434d25a673928d3b210e44d57a | unique |
| /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/founding-50.html | 1b2bb5378c053026a1c933d0b3faf358 | unique |
+---------------------------+--------------------------------------+--------+

================================================================
KEY FINDING: The physical website directories (/root/tecuani-imperial/ and
/incoming/tecuani-imperial/website/) are byte-for-byte identical copies,
confirmed by matching MD5 hashes for index.html, main.css, and main.js.
These are NOT different versions — they are exact duplicates, likely a
transfer package send for external processing.