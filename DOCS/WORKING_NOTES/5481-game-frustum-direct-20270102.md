# View frustum side planes - 2027-01-02

[buildViewFrustumSidePlanes](../../conker/src/game_476D0.c#L356)
(func_1501B22C) now compiles directly from C. Both axes share the angle
and cosine at sp+0x24 and sp+0x34. The pending vertical half-angle stays
at sp+0x28. Computing the negative horizontal cosine before the sine
stores and separating the last zero store with a folded IDO label keeps
the 64-byte frame and original schedule. Sharing the locals alone had
added an f20 save and restore. No compiler options changed.

The caller in generated_138520.c passes one signed view index after the
matrix product. All 59 instructions and 10 relocations matched with the
four guards removed. The other ten primary functions were unchanged.
The two original alignment words complete the 244-byte slot at 0x486DC.

[Direct regression](../../scripts/verify-frustum-direct.py) binds fresh
IDO output and compares both US and production slots. It reuses the
[Note 1368](1368-view-frustum-side-plane-guarded-match-20261014.md)
helper models and native harness. All 7,680 MIPS cases passed, covering
every instruction, helper arguments and public memory. The current
source passed 896 native cases per optimization at -O0, -O2 and -O3.
Removing the vertical sine negation failed as expected at each level.
These tests model the trig helpers and do not test gameplay.

Private linking reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The separate attachment routine func_1518A094 retained six differences
across 240 declaration and initialization variants at best. Inlining its
subtype reduced the frame to 72 bytes in the first probe. None of the
96 inline variants improved on the original. Keep its existing guards.
