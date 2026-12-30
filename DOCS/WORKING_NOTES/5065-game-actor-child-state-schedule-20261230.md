# Game actor child state schedule

[finishActorChildState](../../conker/src/game/generated_AC030.c#L646) (func_1507FEA0) now emits 53 of 61 retail words directly, up from 48. IDO folds two jumps to their immediate successors. The first schedules the countdown load before the child state address calculation. The second keeps the count in the retail register. Eight register differences remain at zero-based words 26, 27, 29, 30, 47, 49, 53 and 54.

The null check still precedes pointer arithmetic. The signed tick comparison, wrapping counter arithmetic and reload after the reset callback are unchanged. The PC port uses separately recompiled code and needs no scheduling change.

## Verification

- [Actor child state verifier](../../scripts/verify-actor-child-state.py) checks both caller slots, all eight relocations, and the exact offsets and word pairs for all eight guards. The raw and retail runs each covered 3,460 guest cases. Native builds at -O0, -O2 and -O3 each passed 1,156 cases and rejected four mutations.
- The other 15 raw functions in the owner were unchanged. Private assembly and linking reproduced the original object and ELF. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
- All 5,919 converted functions still match. The US ROM matches all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Guard-free function counts are unchanged.
