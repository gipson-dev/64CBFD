# 3188. Game motion and impact callback match

2026-12-17 · N554 · `func_151B118C` · `conker/src/game/generated_1DD500.c`

## Motion slot 16

The 195-word dispatcher `func_1513CFE4` reads record byte 0x70. For selector 16 it calls this routine at VA `0x1513D058` through `D_80089CB8[16]` (VA `0x80089CF8`, ROM `0x22E7B8`). A zero return requests removal. A nonzero return preserves any pending removal.

The callback damps horizontal velocity, integrates vertical motion and advances the current and trailing positions. It interpolates the trail before testing the probe flag. A disabled probe or miss keeps the effect alive. A hit produces one of two randomized impacts, then returns zero. The extent is calculated before drawing the random bit. The probe can change the surface and vectors, so the exact time of each read matters.

The local union reuses the initial position and velocity storage after those values are consumed. The later scalar temporaries also share lifetimes. Volatile reads and writes preserve specific public access ordering. The final C draft uses the actual `D_800AA2F0` coefficient. Its binary32 bits are `0x3F34BC6B`. IDO emits `0x3F34BC6A` for the rounded literal `0.706f`. With the previous X set to 256 and zero elapsed time, the result changes from `0x432BFD50` to `0x432BFD4F`. A regression test covers this case.

## From the earlier drafts to a guarded match

[Note 2532](2532-game-motion-impact-callback-semantic-screen-20261118.md) records the original semantic recovery. The later 187-word draft with 122 positional differences passed final-state checks but reordered public reads. The adopted draft (`flip002`) has 185 compiler words and a 152-byte frame. Its public access sequence and its impact parameter read order match retail. The ROM confirms each provider address and the callback table entry.

- The raw stream differs at 166 positions including length. The 187-word linked result uses 116 expected-word guards, six involving relocations, and two inserted private reloads. There are 69 unchanged raw positions. No raw words are omitted.
- The instruction mapping preserves 183 raw instruction origins directly and accounts for two repurposed pipeline NOPs. The two stores and corresponding reloads carry vertical velocity and acceleration at frame offsets 0x50 and 0x4C. The Z displacement moves from 0x88 to 0x90 and the parameter pointer home from 0x4C to 0x58. The dataflow check traces 113 floating-point operations and transfers, five commutative operand reversals and four branches.
- Both object padders agree. All 12 relocations were verified across five link placements with 15 GNU links. All 116 stale instruction and 116 stale relocation controls were rejected. The other 15 functions and the 28-byte pool at `D_800AA300` are unchanged.

## Validation and limits

- Each draft and retail passed 360 guest cases with full instruction coverage, 360 wider-separation comparisons, and 720 connected cases covering both incoming removal states. The 15-word caller window executes 14 words for a nonzero selector. Only that selected path is exercised dynamically.
- Both native drafts passed 360 cases each at `-O0`, `-O2` and `-O3`. Eight C mutations and 44 checked instruction mutations were detected. Probe, RNG and impact service internals use contracts.
- Across 1,440 comparisons per stream in four rounding modes, the modeled public data, access values and order, call observations, final FP status and result agree. There were 466 paired public fault checks per stream. Raw intermediate FP status differs at zero-based public access 30 by the 0x1000 cause bit. The linked stream has no such discrepancy. No equivalence of raw private fault PCs, hardware exceptions or arbitrary floating-point inputs is claimed.
- The isolated and installed suites passed 441 tests each. The audit fingerprinted 11,468 unchanged helpers and fixtures. Independent original-instruction substitution, image prediction and both actual Make builds agree. The 610 changed bytes comprise 592 code bytes and 18 metadata bytes. All 1,454 other objects are identical. The ELF has no growth or address drift.
- The sampled PC-port output still contains a stub. Active build provenance remains unverified. No port source, Release build or saves were changed. This is a decompilation result without a gameplay or hardware test.

Production ELF SHA-256 `09e2dfca6198d867b8e32806941e1369b63ef9b72151294a42547d54b2fb6311`

Private verification archive SHA-256 `c6b8a4287fb51ae8271a08a8f42057cbb2cf30ead5f33da58226922f4521dceb`

## Progress

All 16 slots in this file now match. Total **5,152 / 5,527 (93.22%)** and Game **4,479 / 4,854 (92.27%)**. All 375 remaining differences are in Game. Another 99 matches reach the 5,251 threshold for 95%.

Next check `func_151BC794` in `generated_1E73B0.c`. The 191-word function is registered at `D_8008A23C[10]` (ROM `0x22ED24`). Its one direct call goes to the matching `func_15143E64`. Verify the indirect caller and return semantics before adoption.
