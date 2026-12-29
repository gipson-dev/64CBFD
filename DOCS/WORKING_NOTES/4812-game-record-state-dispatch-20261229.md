# Game record-state dispatch

[dispatchRecordState](../../conker/src/game/generated_CDE80.c#L641) (func_150A24C0) reads the phase from field1C directly and captures the mode for argument five. It still rereads the mode and state after func_15183290, which may change either value. The phase floor now uses retail register assignments at offsets 0xE8, 0xEC and 0xF4.

The 69-word routine retains its 64-byte frame and single relocation. Three guards were removed, eleven compiler input words were updated and all remaining replacement words stayed fixed. There are 22 register differences left.

## Verification

After a US build, run `python3 -B scripts/verify-record-state-dispatch.py` in WSL. The [verifier](../../scripts/verify-record-state-dispatch.py) checks the raw compiler output, guard offsets and values, fitted bindings, linked body and retail caller at ROM offset 0xCEFF8.

Tests 02 through 06 from the [original suite](2155-game-record-state-service-dispatch-match-20261107.md) passed in a private replay using the new raw and fitted code, current linked service and updated native mutation patterns. Independent fitting and production comparisons replaced the historical placeholder-based owner and image tests.

- 4,339 guest cases per body covered 68 reachable words. The remaining word is unreachable.
- 216 caller cases, 12 connected busy-service cases and 198 access cuts passed. Other service behavior remains modeled.
- 4,210 native cases per profile passed at -O0, -O2 and -O3 with UBSan. All eight negative controls were rejected. No live gameplay test was performed.

Independent fitting reproduced the entire 28-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
