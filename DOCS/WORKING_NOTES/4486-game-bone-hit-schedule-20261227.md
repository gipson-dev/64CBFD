# Bone hit and trail scheduling

[emitBoneGroundHitAndTrail](../../conker/src/game/generated_1D6E80.c#L558) (func_151AABC4) now emits 108 of 126 words directly. The first angle starts at zero before copying the position into the trail. Both operations remain after the first emitter, which may change the exposed position. The angle write targets a separate local. The 200-byte frame and all 18 relocation bindings are preserved.

The new guard set shares five offsets with the previous set. It retires 25 offsets and adds 13, reducing the total from 30 to 18. The raw and padded instructions have identical multisets including bindings. Run `python3 -B scripts/verify-150c01dc-impact.py` after building. It checks every differing position, the two sides of each guard and the bound retail bytes. The padder separately rejected a stale expected word at +0xF4 and a wrong HI16 symbol at +0x14C.

## Verification

The [Note 2508](2508-game-bone-selected-ground-hit-and-trail-recovery-20261117.md) fixtures ran against the current candidate in a private directory. The installation check compared the candidate with the live file because the original fixture predates other changes to this source. Symbolic checks covered four paths and all 126 words. Each guest stream passed 858 cases. Six complete callers passed 168 cases each per stream. Native SDK32 tests passed 848 cases at each of -O0, -O2 and -O3 and rejected six mutations. Helpers were modeled. No gameplay test was performed.

The 41-function owner object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the previous build. Existing duplicate Make recipe warnings remain. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched byte for byte with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 87,937 remaining guard rows cover 1,019 Game, 57 Init and one Debugger function.
