# Map trail emitter direct match - 2026-12-28

[emitMapTrailParticles](../../conker/src/game_131F30.c#L480) (func_151058B4) now emits all 197 retail words after relocation with no guards. This retires the ten frame and load adjustments from [Note 4606](4606-game-map-trail-emitter-20261227.md).

## Compiler recovery

Using the original float literals in the particle expression restores the 0xF0 frame and the order of the range loads. The base at D_800A23F4 is 0x40ECCCCC, one binary32 step below 7.4f. The scale is 0x4122147B. The Make rule checks both constants and alignment padding before binding the pool to the existing retail data. The verifier checks all 25 relocation sites and rejects mutations to either literal or the padding.

## Verification

- Both MIPS streams passed 140 cases with retail constants and 140 with the earlier synthetic base. All 196 reachable words ran. The division break at +0x1C4 remains unreachable. The caller passed 40 cases.
- SDK32 native checks passed 68 cases each at -O0, -O2 and -O3 with nine negative controls. Native C assumes the original read-only values. These checks do not establish gameplay or hardware behavior.
- The rebuilt object matched the private prediction. All 1,474 other objects retained their hashes. Six of 20,292 ELF symbols changed order. The symbol contents, remaining ELF data, map, linked binary and progress CSV were unchanged.
- All 5,919 linked functions match without address drift. The inventory retains 132 assembly entries. Independent reproduction matched the entire 67,108,864-byte US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

4,960 functions are guard-free. The remaining 82,482 rows cover 959 routines (903 Game, 55 Init and one Debugger).
