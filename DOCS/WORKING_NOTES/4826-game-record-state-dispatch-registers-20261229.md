# Game record-state dispatch

[dispatchRecordState](../../conker/src/game/generated_CDE80.c#L641) (func_150A24C0) emits 55 of 69 words directly. Passing origin1 and field17 directly to func_15183290 and naming the mode read after the call let IDO reproduce the result update and minimum phase calculation. The service can change both the mode and the packed state. A return value of -1 skips the mode read. Mode 9 suppresses the write.

Compared with [Note 4812](4812-game-record-state-dispatch-20261229.md), eight corrections disappeared at words 46, 49, 51, 52, 53, 55, 62 and 63. Ten expected compiler words changed within the remaining 14 guards. All retail replacement words, the 64-byte frame and single relocation are unchanged.

## Verification

After a US build, run `python3 -B scripts/verify-record-state-dispatch.py` in WSL. The [verifier](../../scripts/verify-record-state-dispatch.py) now restricts differences to the specific register fields at the remaining offsets and checks linked bytes and the original caller.

Replayed tests 02 through 06 from [Note 2155](2155-game-record-state-service-dispatch-match-20261107.md) privately with the current raw and fitted objects. The replay used the retail service for the busy path and updated the native mutation patterns for the current expressions. The 4,339 guest cases per body, 216 caller cases, 12 connected cases and 198 access cuts passed. Each native UBSan profile (-O0, -O2, -O3) passed 4,210 cases. All eight mutations were rejected. Other service paths were modeled. Gameplay was not tested.

Independent fitting reproduced the entire 28-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
