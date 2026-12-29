# Game record tail release

[releaseRecordAndTrimTail](../../conker/src/game/generated_13D350.c#L1583) (func_15114B94) now emits all 76 words directly from C. The 40-byte frame and 13 relocations match retail. This removes the 38 guards remaining after [Note 4820](4820-game-record-tail-release-registers-20261229.md).

After the child release callback, the routine reads the current table and count. The original record index is no longer needed, so the loop reuses it for the last slot. When the table is empty the unsigned index wraps to UINT32_MAX, but the count check prevents any access through that index. Each iteration trims one released record and adjusts the reserved count or its boundary.

## Verification

After a US build, run `python3 -B scripts/verify-record-tail-release.py` in WSL. The [verifier](../../scripts/verify-record-tail-release.py) checks the frame, absence of guards, compiler and fitted bindings, linked and retail bytes, and the call and delay slot at 0x1508EEE4. All 1,080 cases passed on both retail and raw code with all 76 words visited. A separate replay passed the same 1,080 cases through the original call window in func_1508EE0C.

Private SDK32 UBSan tests with controls adapted to the typed fields and revised count expressions passed 1,080 cases and rejected 11 negative controls at each of -O0, -O2 and -O3. The helper model changes the table pointer and counts. Tests cover valid disjoint records and the call window only. No 64-bit host layout or live gameplay was tested.

Independent fitting reproduced the entire 34-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
