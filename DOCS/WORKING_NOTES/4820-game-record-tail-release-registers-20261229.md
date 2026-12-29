# Game record tail release

[releaseRecordAndTrimTail](../../conker/src/game/generated_13D350.c#L1583) (func_15114B94) now compiles with the retail 40-byte stack frame. The earlier frame was 48 bytes. The compiler emits 38 of the 76 words directly. All 38 remaining register, stack-slot and control-flow differences were previously guarded. The 13 relocation sites are unchanged.

The local ReleaseRecord layout assumes the N64 32-bit pointer ABI. Each 0xA0-byte entry has a marker at 0x6E, release flags at 0x70 and a child pointer at 0x94. Re-reading the table after releasing the child lets the helper replace the table. The tail loop publishes the reduced count before decrementing its local copy. This retains the original unsigned comparison against the reserved range.

## Verification

After a US build, run `python3 -B scripts/verify-record-tail-release.py` in WSL. The [verifier](../../scripts/verify-record-tail-release.py) checks the frame, guard coverage, compiler and fitted bindings, linked and retail bytes, and the call and delay slot at 0x1508EEE4. All 1,080 cases passed on both retail and raw code with all 76 words visited. A separate replay passed the same 1,080 cases through the original call window in func_1508EE0C.

Private SDK32 UBSan tests with controls adapted to the typed fields passed 1,080 cases and rejected 11 negative controls at each of -O0, -O2 and -O3. The helper model changes the table pointer and counts. Tests cover valid disjoint records and the call window only. No 64-bit host layout or live gameplay was tested.

Independent fitting reproduced the entire 34-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
