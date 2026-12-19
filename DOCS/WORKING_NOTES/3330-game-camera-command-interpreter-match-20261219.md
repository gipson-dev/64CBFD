# 3330 - Camera command interpreter

The previous zero-return stub in generated_156160.c now consumes camera commands until a yield. Command 1 copies parameters, 2 through 4 skip, 5 and 6 transfer the full 0x9A0-byte camera between live and saved state, 7 handles a transition and 8 through 10 apply overrides. The flag lookup follows both pointer levels before selecting the view. The two callers at 0x150210B4 and 0x15122E84 now use a void return and a camera pointer. Their objects stayed identical.

## How the match was obtained

The 772-word slot starts at 0x15128CB0 (ROM 0x156160). IDO with -Wo,-rege,5 scoped to this routine emits 768 words with a 216-byte frame. Only 108 words initially agreed at the same offsets. The 433 guard entries include four insertions for address scheduling and delay slots. They also reconcile temporary registers, spill offsets, instruction scheduling and commutative operands. The relocations explicitly bind D_800A35D0, D_800A35D4, jtbl_800A35D8 and D_800A3600. The neighboring routines retain their original compiler settings and guards.

All 35 calls, 55 branch locations and targets, ten jump entries and 93 relocations agree after padding. Ten links across five layouts passed. Four register mutations and two broken guard inputs were rejected. Slot SHA-256 `0bae60c50d07c7ac788e2aa02e31b3a0ece3f45aee1823d5b9f7d70c98362fb6`.

## Verification and limits

Guest comparisons passed 4,096 cases each for raw and adjusted code, reaching 766 words. Native 32-bit checks passed 2,048 fixtures at -O0 and -O2. These use controlled dependencies and leave in-game behavior unverified. All 27 focused camera and padder tests passed.

Isolated and production Make builds matched the independent ELF prediction `a3f4270aea47dcda80178585a7195f39e5cdb52f47c41c95332fa0157f7c80ed`. The other 5,947 named routines, 1,454 objects and 189,088 protected bytes were unchanged. Both calls to func_1512E8E0 are present. Of 24 destinations only func_150A11C4 in generated_CDE80.c remains unmatched (718 differences in 759 words).
