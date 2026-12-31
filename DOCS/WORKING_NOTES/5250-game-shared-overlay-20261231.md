# Shared frame overlays - 2026-12-31

[drawSharedFrameOverlays](../../conker/src/game_45B80.c#L529) is the
native name for func_150198FC. The three explicit block boundaries keep
capture setup, page capture and publication of the new phase separate
for IDO. The viewport and trailing overlay calls now match directly.
The compact body matches 131 of 175 words, up from 96. The remaining
44 guards cover capture scheduling and register selection in words
54 through 120. Seven newly different words (87?93) are included.

## Verification

- The 40-byte frame and all 15 neighboring definitions stayed intact.
  The compact object has 53 relocation sites and the fitted one has 55.
  The fitted object matches the original production hash.
- [Overlay verifier](../../scripts/verify-shared-overlay.py) checks the
  frame driver call, raw and fitted words, relocation ledger and linked
  slot. The existing guest model exercised 3,240 cases across all 175
  words, including changes by callbacks. The linked and retail streams
  agreed at 124 memory access boundaries. The replay also checked 32
  repeated state transitions.
- The verifier supplies the current Gfx pointer prototypes to the
  historical native harness. SDK32 UBSan runs passed 1,384 cases each
  at -O0 and -O2. All eight negative controls were detected. Helpers
  are modeled. No hardware, live rendering or gameplay test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,776 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,420 modifying
guards and 2,704 checks. No assembly classification changed.
