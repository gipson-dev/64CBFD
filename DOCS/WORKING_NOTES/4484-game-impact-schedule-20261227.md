# Dual impact callback scheduling

[submitDualImpactEffects](../../conker/src/game/generated_EC420.c#L503) (func_150C01DC) now emits 125 of 185 words directly. Initializing field34 after the packet header lets IDO schedule the count range, header constant and D_800A0168 high relocation at +0x15C, +0x160 and +0x164. These independent writes occur after the first helper and before the second. The callback retains the position snapshot and subsequent owner byte reloads described in [Note 2648](2648-game-dual-impact-preset-guarded-match-20261123.md).

## Verification

Run `python3 -B scripts/verify-150c01dc-impact.py` after building. It compares raw and padded instruction and relocation pairs, verifies the 60 remaining guards in both directions, and checks all 740 bound bytes against US Game text.

The Note 2648 fixtures ran in a separate directory with the new source and objects. All 128 guest cases per stream agreed on final state. The padded and retail streams also agreed at 306 access cuts. Raw ordering still differs in 144 private prefixes. Both indirect caller windows passed across 64 cases per stream. SDK32 native checks passed 8,192 cases per optimization level at -O0, -O2 and -O3 with UBSan, and all eight negative controls failed as expected. The helpers were modeled. No gameplay test was performed.

The 10-function owner object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the previous build. Existing duplicate Make recipe warnings remain. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched byte for byte with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 87,975 remaining guard rows cover 1,019 Game, 57 Init and one Debugger function.
