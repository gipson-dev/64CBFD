# Game point emitter angles

[func_150FA520](../../conker/src/game/generated_126F60.c#L470) emits a trail,
a burst and a particle at one of three animation points. The three
[callers](../../conker/src/game_981E0.c#L2542) select indices 0 through 2.

## Packet initialization

Clear angle zero before copying the point into each local packet. Set
the remaining angles in index order. The packet values and helper calls
are unchanged. IDO now emits 296 of 328 words directly, up from 215.
The remaining differences are two instruction permutations in words
22?65 and 87?129 (16 and 14 guards) and the existing flip spill and
reload at words 265 and 268. The spill uses stack offset 0x28 in the
compiler output and 0x24 in retail. All 33 relocations stayed in place.

The new schedule removes 90 guard offsets and adds nine, a net
reduction of 81 modifying rows. The function still needs guards, so
the count of guard-free functions stays at 5,074.

## Verification

The [point emitter tests](../../tools/tests/test_game_point_emitter.py)
exercise all three point selections, inactive owners, four flip
combinations and both allocation outcomes. The guest checks passed on
the relocated raw candidate and the linked build, each with 27 direct
and 27 caller cases. The native harness now includes the shared angular
trail header and uses its unsigned channel argument. It passed 48 cases
each at -O0 and -O2. Helpers were simulated.

The other 16 functions and the literal pool stayed unchanged. Private
padding and linking reproduced the original object and ELF. Focused Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched with zero drift. The rebuilt
67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Rejected candidate

Swapping two reset statements in `func_1508DA1C` reduced the apparent
difference count from five to two but changed the pointers assigned
to the store registers. Keep the original order for the live-bound loops.
