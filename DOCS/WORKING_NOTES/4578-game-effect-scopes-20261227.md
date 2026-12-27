# Game effect scope matches

Three local scope changes remove 77 guards. The IDO profiles, data accesses and helper order are unchanged.

| Function | Direct words | Relocations | Guards removed |
| --- | ---: | ---: | ---: |
| [emitTintedSurfaceFlash](../../conker/src/game/generated_F8590.c#L91) (func_150CB1F4) | 374 | 30 | 5 |
| [testOwnerSegmentAgainstActor](../../conker/src/game/generated_1F4650.c#L533) (func_151C87E0) | 111 | 5 | 25 |
| [integrateDampedEffectMotion](../../conker/src/game/generated_1B7870.c#L107) (func_1518A5F4) | 200 | 7 | 47 |

Flash construction begins after color conversion. The segment query keeps the reciprocal output local to the normalization call and passes the length to the sphere intersection. The motion updater separates drag and midpoint integration while retaining the previous velocity for both.

## Verification

- Run `python3 -B scripts/verify-effect-scopes.py` to check the three unguarded IDO slots, bindings and linked bytes against the US ROM. Flash tests cover both sides at five stages, including allocation failure. The SDK32 test rejected a changed turn at -O0, -O2 and -O3. Motion tests covered 70 direct cases, 28 table cases and 90 native cases each at -O0 and -O2.
- A separate temporary replay used the [Note 2793](2793-game-owner-segment-sphere-query-guarded-match-20261130.md) harness with the current source and verified retail slot instead of the archived guarded candidate. The segment query passed 16,902 guest cases. Words 44 and 105 were not visited. SDK32 passed 2,880 query calls and 196,608 event caller cases across -O0, -O2 and -O3. All nine query mutations were caught. The wrong-length control substituted radius because reciprocal is now out of scope. Helpers are modeled. Gameplay was not tested.
- All three fitted objects matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,572 guard rows remain across 942 Game, 56 Init and one Debugger function.
