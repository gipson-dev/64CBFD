# Game packed layout record allocator - 2026-12-27

[allocatePackedLayoutRecord](../../conker/src/game/generated_1C2C60.c#L153) (func_15195984) emits all 64 words and five relocations directly with the existing IDO flags. The five secondary sentinels at +0x26 through +0x2E form a second array. Using two loops lets IDO unroll only the second. Unsigned halfwords for the two scale fields remove redundant reloads. A 12-bit value multiplied by eight reaches at most 32,760. Record size stays 0x3C. This removes the 46 guards from [Note 2076](2076-game-packed-layout-record-allocator-guarded-match-20261104.md).

## Verification

Run [verify-packed-layout-record.py](../../scripts/verify-packed-layout-record.py) in the project WSL environment.

- Only the allocator changed in the raw object. All 68 neighbors, every relocation and all text outside this slot matched. Updated the raw text and allocator hashes in the [shared manifest](../../conker/game_flamethrower_15198570_owner.json). The literal checker verified all six symbols and 24 literal bytes.
- Both linked call windows match at ROM 0x1C3038 and 0x1C3394. The guest oracle visited every word across 1,024 cases including 32 failed allocations. It also checked 124 interrupted accesses. The native harness exercised 4,096 cases each at -O0, -O2 and -O3 and rejected nine mutations. The allocator callback was modeled. No gameplay test ran.
- The private fitted object was byte-identical to the previous object. Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,345 to 83,299 rows across 978 guarded functions (922 Game, 55 Init and one Debugger). Functions without guards rise to 4,324 of 5,246 Game (82.42%) and 4,941 of 5,919 overall (83.48%).
