# HUD warning icon scheduling ? 2026-12-31

[drawHudStatus](../../conker/src/game/generated_215960.c#L149)
(func_151E89A0) now emits 697 of 819 retail words directly, up from
690. The remaining 122 guards all modify words.

The IDO-only selectWarningTexture label separates warning texture
selection from the test for any active warnings. The narrow icon still
uses the next texture ID and half the regular width. The branch checks
now verify both original displacements before adjustment. The two
D_D10 relocations follow the moved address load. Native code keeps
the existing calculations.

## Verification

- The 344-byte frame, 78 relocation count, 26 neighboring functions
  and data sections were preserved. The fitted object matched the baseline.
- Tools commit bc906ce9 verifies the complete guard list, the bound
  renderer, its caller instruction and the retail ELF slot.
  The HUD suite compared 2,048 guest cases with 16,482 helper calls.
  Native builds at -O0 and -O2 each matched 1,024 cases and 4,417,684
  output bytes. No live gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Guard counts, native symbols, Debugger floating-point tests and
  assembly retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game retains 59,041 modifying guards and 2,673 checks. The project retains
65,685 modifying guards and 2,704 checks. Assembly classifications are unchanged.
