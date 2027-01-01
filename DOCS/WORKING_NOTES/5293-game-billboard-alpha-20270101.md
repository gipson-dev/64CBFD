# Game billboard alpha scheduling

[buildPositionBillboards](../../conker/src/game/generated_1A89B0.c#L246)
now emits 418 of 1,286 words directly, up from 413 in
[Note 5276](5276-game-billboard-bounds-20261231.md). An IDO-only label
separates RGB writes from copying the first vertex alpha. Words 738, 739
and 754 through 756 no longer need guards.

Tools commit 1b745545 accounts for the shorter alpha register lifetime
and reconstructs the prior interleaving. It reproduced the old 873 and
new 868 rows and rejected altered code and relocation inputs. The
[installed verifier](../../scripts/verify-position-billboards.py) checked
the direct words, 216-byte frame, caller and linked slot. All 163 bindings
and 13 neighboring functions stayed unchanged.

The private guest harness compared 2,048 cases and observed every word
from 738 to 756 in both images. Another 4,096 cases exercised four callbacks.
The private native fixture used the declared 15-element destination array
and 32-bit Y argument for func_15170500. At -O0 and -O2, 2,048 cases
matched 7,027,034 bytes per profile. No visual or hardware test ran.

All 1,475 production objects, ELF, binary, map and progress matched 032dd1b46.
The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
