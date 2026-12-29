# Game flare draw - 2026-12-28

[drawListFlareSprites](../../conker/src/game/generated_1AB530.c#L184)
(func_1517E4A8) now emits all 361 words and 29 relocation sites directly
with the existing IDO profile. This removes the 162 guards from
[Note 2597](2597-game-list-draw-guarded-byte-match-20261120.md).

The optional intensity update and the record brightness update each
compute a signed difference and a frame step. The first write may alias
the record, so the second pass still reads the record after that write.
Reusing the scalar locals across the two passes and the sprite loop
recovers the register allocation. Declaring the counter between the center
coordinates places its spill and reload at sp+0xB0 in the 184-byte frame.
The seven neighboring functions and their bindings are unchanged.

## Verification

The [verifier](../../scripts/verify-flare-draw.py) checks the complete
compiler body, fitted object, linked code and US image. All 1,104 guest
cases matched including private memory, with 347 words visited and 953
helper calls. The caller passed 1,024 cases with the draw target modeled.
The draw tests execute the retail initialization and drawing wrapper.

The native fixture uses the current Gfx pointer interface for the setup
provider. The production body passed 1,104 cases at each of O0, O2 and
O3 with UBSan and strict aliasing. Three negative controls changed the
cutoff, packet alpha and brightness numerator. These are bounded tests
of command output and helper calls. No live rendering was observed.

Independent fitting and linking reproduced the previous object and ELF.
Production verified 1,475 objects, 20,292 symbols, 849 native names, 132
retained assembly entries and 5,919 linked matches. The complete
67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
