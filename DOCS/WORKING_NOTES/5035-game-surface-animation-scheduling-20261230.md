# Game surface animation scheduling

[func_151DA368](../../conker/src/game_2062D0.c#L675) receives the surface
effect pointer directly. Slot 14 of D_80089CB8 still supplies the one
pointer argument through the indirect call at 0x1513D058. See
[Note 3841](3841-game-surface-animation-update-20261223.md) for the
phase update and particle emission behavior.

The explicit jump to the time update keeps the height store ahead of
the random draw and restores its empty delay slot. A local horizontal
offset recovers the two floating-point registers used for the X sum.
IDO emits 208 words with a 216-byte frame and 27 bindings. Five guards
remain at words 119, 120, 121, 122 and 124. They place the Z sum and
store before the three velocity clears.

## Verification

Run [verify-surface-animation.py](../../scripts/verify-surface-animation.py)
under WSL after building the US image. It checks fresh compiler output,
the precise five-word permutation, linked bytes and dispatch table entry.
The private replay from Note 3841 passed 3,840 cases each for retail,
raw and fitted code. Native 32-bit checks passed 4,096 cases each at
-O0, -O2 and -O3. All profiles rejected four mutations. Random draws
and the particle factory were mocked. No gameplay test ran.

A separate native emitter test had depended on the outdated declaration
of its next function. Tools commit 7fb1cbcb bounds extraction at the end
of func_150D2924. All three emitter regression tests passed.

All 61 neighboring functions retained their code and relocations. The
private object and ELF matched baseline. Focused Make preserved 1,475
object hashes, the ELF, map, binary and progress CSV. All 5,919 converted
functions matched with zero address drift. The 67,108,864-byte US ROM
retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
