# Game billboard phase scheduling

[buildPositionBillboards](../../conker/src/game/generated_1A89B0.c#L246)
now emits 421 of 1,286 words directly, up from 418 in
[Note 5293](5293-game-billboard-alpha-20270101.md). The IDO-only labels
separate frame setup from the pointer loop and delay the phase index shift
until its path needs it. Words 520, 1025 and 1026 now match directly.

Tools commit 59435c05 maps the frame operations and shifted callback block
to the prior compiler order, including two branch displacements. The mapping
reconstructed the previous instruction stream and relocation table exactly.
Twenty-four relocation positions changed across 163 sites. Altered code
and a missing binding were rejected. The [verifier](../../scripts/verify-position-billboards.py)
checks the 865 remaining guards, caller and linked slot. The 216-byte
frame and 13 neighboring functions are unchanged.

Guest replay passed 2,048 cases and 4,096 callback cases. An additional
4,096 cases injected signed boundary values through the modeled random
helper. Both streams executed all three recovered positions. The stress
run reached 130 of 131 positions across the two regions in each image.
The branch at candidate word 954 targets 975, skipping the duplicate
load at 974. Retail skips the corresponding load at 977.
Native -O0 and -O2 each matched 7,027,034 bytes over 2,048 cases.
No visual or hardware test ran.

All 1,475 production objects, ELF, binary, map and progress matched dfe34c3db.
The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
