# Radial burst matches directly

[emitRandomRadialBurst](../../conker/src/game/generated_176A00.c#L586) (func_1514AB5C) emits all 144 words and 22 relocations without the five former guards. Keep the two resource assignments together on one source line for IDO's store order. Masking the random draw explicitly before the quarter-turn lookup preserves the low byte for the second lookup. The twelve-argument API, number of draws and descriptor reuse are unchanged.

## Verification

With tools dafb0a15, run `python3 -B -m unittest -v tools.tests.test_game_radial_burst_direct` after building. Both tests passed. They check the linked retail slot at file offset 0x17800C and the raw object against the installed body and bindings, mapping the literal section to D_800A57B0. The pool checker rejected a one-byte change at offset 0x83.

A private replay used the current descriptor header and position.unk4 in the historical native provider. The bound compiler output matched retail and passed 436 modeled guest cases. The native runs passed the same vectors at -O0, -O2 with LTO and -O3 with LTO. All eight source mutations were detected. No gameplay test was performed.

The complete 36-function object matched. All 1,475 production object hashes, ELF, map, binary and progress CSV were unchanged. The full 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,181 guard rows cover 1,024 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The audit retains 132 assembly slots.
