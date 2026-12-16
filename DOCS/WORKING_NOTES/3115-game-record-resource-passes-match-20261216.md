# 3115. Record resource passes in `func_15003668`

On 2026-12-16 the production build matched all 142 words of the Game slot from `0x15003668` up to `0x150038A0`. This adds one match, bringing Total to **5,079 / 5,527 (91.89%)** and Game to **4,406 / 4,854 (90.77%)**. Init remains 492 / 492 and Debugger 181 / 181. There are 448 differences, zero address drift and 172 matches left to reach 5,251.

## What the function does

The retail call at `0x15007E40` in `func_15007B3C` passes `D_800BE9F0` and discards the result. The callee never reads the argument. The recovered signature in [game_305D0.c](../../conker/src/game_305D0.c) is `void func_15003668(s32 unused)`. The caller is still a stub.

1. Run fixed passes 0 and 1 using entries 0 and 3 of `D_800B0E00`.
2. In pass 2, walk the signed count of 0xA0-byte records twice. The first loop collects the value at offset 0x1C for each record whose flag byte masked by 0x60 differs from 0x20.
3. The second loop records the starting counter at 0x58, processes the value and stores the difference at 0x56. Both fields are halfwords. Excluded entries get two zeros. Calls can change the record pointer and the loop bound.
4. Initialize two consecutive words at `D_800D3300`, select context 0, round the returned size up to eight bytes with unsigned arithmetic, publish the start and end, then select context 2.

The shared variables header declares `D_800D3300` as a pointer. Retail stores directly at the symbol and four bytes beyond it. This translation unit declares the array and the other globals locally. The shared header remains unchanged.

## Match and regression evidence

- The old stub differed in 139 words. IDO now emits 142 words with a 56-byte frame. Of these, 122 match directly. The 20 checked ledger entries change only saved-register fields in the two loops, mapping s1 to s3, s2 to s1 and s3 to s2. Four guards also check the existing HI16 and LO16 relocations for `D_800DBEF4`. No instructions were inserted or omitted.
- Ten GNU links at five placements checked 49 bindings to 20 symbols, including 19 calls to eight providers. All 40 deliberately incorrect word or relocation expectations were rejected. All eight other functions in the file and their 19 guard rows stayed fixed.
- [The regression test](../../tools/tests/test_game_record_passes.py) compares the retail and unadjusted guest traces and runs the recovered C natively. The 64 cases combine counts of −1, 0, 1 and 4 with four callback scenarios and four size values. They exercise the filter, counter wraparound, table replacement and changes to the loop bound. Guest execution covered 141 of 142 words. Index 94 was checked statically.
- Both the isolated and installed runs passed 173 tests and detected 18 deliberate mutations. The shared check reverified 11,384 files. Unchanged broader suites retained their previous evidence.
- Ordinary Make compiled only this file. All other 1,454 objects, 5,947 other named functions and 189,088 protected bytes across 720 owners stayed fixed. The complete ELF matched the private build and independent prediction with no exclusions. The 452 changed bytes comprise 450 code bytes and 2 symbol-table bytes. A second dry run planned zero compiler calls.

Production ELF SHA-256 is `fcff1f1ef973dfba97ccad469afbd3ffabcc0903c082c578c44850ccaa28bf7f`. The private evidence archive SHA-256 is `4b245488386a4b898adf27866fee839bef7d4d7e0f51a54473c7026756231463`.

## Port and next work

The sampled host output has empty definitions for this function, its caller and three sampled providers. Its relationship to the active host build is unverified. No port files, Release artifacts or saves changed. Gameplay remains untested.

The separate `func_1513D6FC` probe reached 254 words with the expected 192-byte frame and 88 matching words in a 257-word slot. It remains private and earns no credit. Next check `func_150031EC` in this file. Its slot differs in 177 of 178 words. The retail caller is `func_15007B3C` at `0x15007E14`.
