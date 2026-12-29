# Game route record seed

[setupRouteRecords](../../conker/src/game/generated_B3020.c#L617) (func_150870D0) now writes the four route bytes in ascending field order in C. IDO schedules the seed load from sp+0x4B between the first two stores and keeps the seed store last. Words 126 and 127 now match directly. At words 125 and 128 only the source registers s7 and fp differ.

This reduces the [previous 17 replacements](4846-game-route-record-setup-20261229.md) to 15. IDO matches 145 of 160 words before fitting. The frame remains 96 bytes and the routine retains all 26 bindings. The [route verifier](../../scripts/verify-route-record-setup.py) checks the two direct words and the exact register differences before replaying the remaining guards.

## Verification

- The private 73-function object and linked ELF matched production. The production rebuild preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
- The guest checks cover 530 cases using three actual helpers and a modeled allocator. The fitted routine matched all 466 simulated access interruptions. The caller checks cover 41 windows at the direct call at 0x1509E1B8.
- Native 32-bit checks passed 1,286 cases each at O0, O2 and O3. All five negative controls detected their mutations.
- All 5,919 converted functions remain linked matches. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. This change concerns IDO scheduling only. Host gameplay and hardware were not tested.
