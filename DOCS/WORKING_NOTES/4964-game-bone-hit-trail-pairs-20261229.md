# Game bone hit trail pairs

[emitBoneGroundHitAndTrail](../../conker/src/game/generated_1D6E80.c#L558) now emits 111 of 126 words directly. Keep the duration, mode and value pairs on shared lines. Under IDO with -O2 -g3, these line boundaries change scheduling while preserving C statement order. The compiler changed six words, 94 through 99. Offsets 0x178, 0x180 and 0x188 now match directly.

[The regression check](../../scripts/verify-150c01dc-impact.py) checks these offsets along with the previously recovered stores. The raw and fitted instruction multisets agree including relocation bindings. The 200-byte frame and 18 relocations are preserved.

## Checks

- Updated the [Note 4486](4486-game-bone-hit-schedule-20261227.md) fixture in memory to use the current function body and compare installation against the frozen current owner. All four symbolic paths passed and covered all 126 words.
- The retail, raw and two padded streams passed 858 cases each. Six callers ran 168 cases per stream with modeled helpers. Native tests passed 848 cases each at O0, O2 and O3 and rejected six mutations.
- Eight raw and eight fitted rebased links passed. The other 40 owner functions and all 1,475 production objects stayed byte-identical. Private and production ELF files agreed. The full 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
