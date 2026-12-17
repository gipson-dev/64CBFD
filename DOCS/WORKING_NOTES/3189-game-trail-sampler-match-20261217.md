# 3189. Trail sampler

2026-12-17 · N555 · `func_151BC794` · `conker/src/game/generated_1E73B0.c`

## Ring behavior

`func_15147740` reads byte 0x30 of the actor and dispatches through `D_8008A23C[10]` at `0x15147820` if the effect is still active. The table entry is at VA `0x8008A264`, ROM `0x22ED24`. The callback returns one even when the owner is inactive or its identity has changed. In those cases it sets flag 8. The [ring updater](2276-game-ring-entry-updater-match-20261111.md) can then expire a trail with fewer than two entries.

The sampler copies the owner's position and measures displacement from the previous sample with `func_15143E64`. It emits while the pending count is strictly greater than one. Each 20-byte entry receives a position, timer 12, fade 100 and phase. The stored phase wraps down by 32768 while above 16384. The accumulator remains unwrapped. A full ring advances its oldest index, so the count stays below capacity.

## Match and verification

- IDO emits 191 words with a 160-byte frame. Of those words 158 stay unchanged. The 33 guards schedule the address calculation, move the pending sample spill from 0x54 to 0x4C, and assign interpolation registers. The low relocation for `D_800AA84C` moves from word 63 to 64. No insertions or omissions.
- Both padders agree. Fifteen GNU links across five placements matched the original assembly. The generated-object padder rejected 33 stale word controls and 33 stale relocation controls.
- The connected MIPS model exercised the caller window, sampler and original distance helper. Retail, raw and padded streams agreed with the reference on all 384 active cases per stream. Another 384 per stream checked the expired bypass. The active cases included 113 with no sample, 63 with one and 208 with multiple samples. The largest batch emitted 17. All public values and access sequences agreed across streams.
- Each stream executed 190 of 191 words. The duplicate load at `0x151BC7F0` follows an unconditional branch and its delay slot. The other path loads in the delay slot at `0x151BC7D8` and resumes at `0x151BC7F4`. No branch targets the duplicate.
- Native 32-bit C passed the same 384 fixtures at each of `-O0`, `-O2` and `-O3`. Eight C mutations and 51 instruction mutations were detected. These tests cover bounded inputs and normal floating-point operation. They do not establish arbitrary exception behavior or gameplay acceptance.
- The isolated and installed suites each passed 444 tests. Shared checks verified 11,470 unchanged helpers and fixtures. Both Make builds agree with the independent assembly substitution and whole-image prediction. Of 575 changed bytes, 573 are code and 2 encode symbol size. All 1,454 other objects, 56 neighboring functions and 189,088 protected data bytes stayed fixed.
- The sampled PC-port output contains empty stubs for all three routines. The active build's provenance is unverified. No host code, Release build or saves changed.

Production ELF SHA-256 `6e4fa70a2bdd23e5c51891fbff5cf9d98fd1562f1495e0b432b9c79b78588a97`

Private archive SHA-256 `c6fdda511b7434afcb6e23a36518ae7bb3f59ec631265a6c82da4a59dc7b8158`

## Progress

Total **5,153 / 5,527 (93.23%)**, Game **4,480 / 4,854 (92.30%)**, zero address drift. Another 98 matches reach 95%. This file now has 52 of 57 matching slots.

Next investigate `func_151BD43C` at ROM table entry `0x22E608`. Its 197 words differ and all nine direct call sites lead to matching functions.
