# Paired owner effects

[updateOwnerPairedEffects](../../conker/src/game/generated_1B8F40.c#L174)
(func_1518BD60) initializes the threshold and channel index in the
for loop. Both initializers run once. The two iterations still use
indices 0 and 1. IDO now matches offsets 0x54, 0x58 and 0x60 directly.
The guard at 0x5C now expects the low relocation for D_800A7440.
The compiler matches 159 of 214 words. No other raw function changed.

## Verification

- Adapted [the original tests](../../tools/tests/test_game_owner_paired_effect_match.py)
  to the new raw object, fitted object and current ELF. Tests 02 through
  05 passed, including 2,406 cases per body and 16 dispatch cases per body.
  The reference covered 210 words. The four divide traps were not exercised.
- Test 07 passed 350 cases per native profile at -O0, -O2 and -O3.
  All 20 negative controls were detected. The private wrong-threshold
  control adds 1.0f to the threshold to keep the variable in use under
  strict compiler warnings. These modeled tests do not cover live gameplay.
- The native symbol check supplies the SDK memcpy declaration and keeps
  the adjacent unsigned switch's unreachable case -1 as a warning for
  this file only. That case preserves the nine-entry retail table.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5410-private.
