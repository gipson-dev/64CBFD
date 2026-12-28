# Game actor script lookup - 2026-12-28

[lookupActorScript](../../conker/src/game_A28B0.c#L2118) (func_1507BB28)
now emits all 59 words and twelve bindings without the inserted instruction
from [Note 1907](1907-actor-script-lookup-guarded-match-20261031.md).
Five guards remain at +0x78 and +0x84 through +0x90, down from fourteen.
They schedule the second D_80086A88 address and select the temporary
register for the fallback script pointer. The function remains a leaf.

The primary loop increments its index before advancing the cursor. The
fallback loop reads the ID by index and tests the script through a moving
pointer. Advancing the parallel cursor preserves IDO's register assignment.
An ID match takes precedence over a null script. This allows the global
terminator to return null for ID zero. A missing ID still enters the
original infinite loop. The return type remains a 32-bit address handle.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-actor-script-lookup.py`
in the configured Linux environment. The test assembles the original
routine, compiles the current source, checks all five guard preimages and
replacements, and compares independently linked instructions to the US slot.

- 3,312 guest cases passed across three address layouts, including full
  word IDs, aliasing and bounded checks of the missing-ID loop.
- The ROM has 25 direct calls. Four representative caller windows passed
  256 cases. Twelve cases used the linked global table, including IDs
  1, 250 and 0. Full gameplay was outside these checks.
- SDK32 passed 382,976 cases per profile at -O0, -O2 and -O3. Seven
  controls were detected at -O2. The alias check found 817 distinct names.
- All 209 other raw functions retained their bytes and bindings. Existing
  pointer diagnostics and duplicate Make recipes remain.
- The independent object and ELF matched the previous build byte for
  byte. Production retained all 1,475 object hashes, 20,292 symbols,
  map, binary and progress CSV. All 5,919 functions match without drift.
  The inventory retains 132 assembly entries. The complete 67,108,864-byte
  US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
