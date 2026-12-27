# Dual height effects recover the original stack frame

[emitLocalizedAndBandEffects](../../conker/src/game/generated_203E20.c#L80) (func_151D69B4) builds two effects on the same height result. The first emitter may update the position and float globals consumed by the second. Both sets of reads stay on the correct side of the first call.

[Note 2954](2954-game-dual-height-effect-constructor-match-20261209.md) recorded a 232-byte frame and a saved copy of the height address. Converting that pointer through the unsigned O32 word for the band call lets IDO compute the address again. Both calls still receive the same pointer. The routine now uses the shared HeightResult71820 definition.

IDO emits 146 words with a 224-byte frame, matching the retail size and frame. The first 76 and last 12 words and their relocations match directly. The 58-word band setup from +0x130 through +0x214 has the same instructions, register dependencies, stack writes and final register values in a different order. Its 57 differing sites retain expected-word guards. The previous 96 guards included an omitted spill. No insertions or omissions remain here.

## Verification

[verify-dual-height-effects.py](../../scripts/verify-dual-height-effects.py) compares fresh raw IDO code and the fitted object, checks the caller at 0x1511A294 and the linked slot against the US image, and traces reaching register definitions within the reordered region. Raw and linked code each passed 512 MIPS cases with two stack phases, signed coordinate boundaries and changes between calls. SDK32 passed 1,024 cases per profile at -O0, -O2 and -O3. Each profile rejected stale position reuse and a changed alpha. The height builder and emitters were modeled. No gameplay or hardware test ran.

The private object and production rebuild matched the previous seven-function owner byte for byte. All 1,475 production objects, ELF, map, extracted image and progress CSV remained unchanged. The complete 67,108,864-byte US ROM passed direct comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The ledger has 88,700 rows across 1,044 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero address drift. The assembly inventory remains at 84 Game, 47 Init and one Debugger slot.
