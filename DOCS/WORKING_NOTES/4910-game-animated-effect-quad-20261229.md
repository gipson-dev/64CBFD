# Game animated effect quad

[drawAnimatedEffectQuad](../../conker/src/game/generated_19F150.c#L147) (func_151720C4) emits 222 of 334 words directly, up from 207 in [Note 3346](3346-game-animated-quad-guarded-match-20261219.md).

Compute the frame index before reading the image descriptor word. The compiled instruction order is unchanged. All 44 changed instructions exchange t4 and t7. Fifteen now match directly and 29 need revised compiler expectations. The 208-byte frame, 34 relocation sites and six other functions in the compact object are unchanged.

The [regression](../../scripts/verify-animated-effect-quad.py) compares the two callback pointers, all 81 jump table entries, the 15 recovered instructions, the 112 remaining guards and the linked slot against the US image. On cache hits the previous cycle and render words must still come from incoming SP minus 76 and 80. The native path uses overlayRenderStackWord.

The private Note 3346 guest tests compared compiler output against retail on 2,048 cases with controlled helpers and 2,048 with the original render-state helper. Each set covered 1,374 draws across six combine modes and 674 early returns. Texture loading was simulated. The native 32-bit builds replayed the controlled cases at -O0 and -O2 and rejected all four mutations.

Reject the trial for func_15085430 that moved the Y assignment after copying the old position. It would retain a stale Y. The horizontal distance calculation in func_15122440 merits a separate check of arithmetic and store ordering.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
