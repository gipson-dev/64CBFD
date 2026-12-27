# Game local vector transform

[transformLocalVectorToWorld](../../conker/src/game/generated_142560.c#L1258) (`func_15117DA4`) now matches all 102 words and all 14 relocations directly from IDO. This removes the 15 guards from [Note 2703](2703-game-local-vector-transform-match-20261125.md).

The routine rotates a local vector around two actor angles, then adds the signed position components. The new translation step reloads the rotated X component through a volatile access and updates the three coordinates in place. The Z temporary and early volatile Z read are gone. The special lookup for type 0x8006 in category 0x35 remains intact.

## Verification

Run `python3 -B scripts/verify-local-vector-transform.py` after building. It rejects any guard for this function and checks the direct object against production and the linked ELF against the 408 retail bytes at ROM offset 0x145254.

- All 102 words executed across 372 guest cases. All 160 fault prefixes agreed between the retail and direct streams.
- The 652-word parent matches the ROM. The caller harness covered 127 words across the three call windows, with 768 cases and 448 child invocations per stream. The remaining parent control flow and provider implementations were outside this test.
- Native 32-bit tests passed 372 cases at each of -O0, -O2 and -O3 with seven effective negative controls. The harness receives the current source. Its historical installation flag compares against the older source hash from Note 2703. No gameplay or hardware checks ran.

Focused Make preserved the complete 84-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,527 guard rows remain across 991 Game, 57 Init and one Debugger function.
