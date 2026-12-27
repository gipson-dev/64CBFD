# Direct matches for actor defaults, angle pairs and directed models

The three one-word differences in the first IDO screen were offsets into shared literal pools. Separate compilation gives each literal offset zero. The existing padder binds each pool to the original symbol without changing instructions. Native builds retain the mapped inputs. The Make rules check coefficient bytes, function extents and relocation offsets before linking.

| Function | Literal | Direct words | Bindings | Guards removed |
| --- | --- | ---: | ---: | ---: |
| initializeActorDefaults (func_1505F188) | -10000.0f at D_8009962C | 68 | 6 | 7 |
| computeModeAnglePair (func_15038468) | 57.295776f at D_80098648 | 110 | 10 | 13 |
| spawnDirectedModelAttachment (func_150B0094) | 0.7f at D_8009F7D8 | 139 | 9 | 17 |

Run `python3 -B scripts/verify-game-object-defaults.py` and `python3 -B scripts/verify-game-spring-and-reset.py` under WSL. The latter also rechecks both direct matches from Note 4399.

## Behavioral checks

- Actor defaults passed 778 guest cases per stream, including both original helpers, the full 812-byte clear and all 68 words. The six caller paths passed 16 full parent cases and 80 shorter cases per stream. Native builds passed 776 cases per profile and rejected the gravity mutation.
- The angle pair passed 1,212 guest cases across four rounding modes, 609 access fault groups, 432 full parent cases and 144 cases across three other caller windows. Native builds passed 924 cases per profile and rejected eight source mutations. The floating-point reference uses masked SSE and does not establish R4300 hardware trap behavior.
- The directed model passed 1,410 guest cases and 144 cases in a 35-word caller window. Native builds passed 834 cases per profile. The tests modeled five services and checked descriptor, copy and attachment behavior. The entire 3,451-word caller was outside the replay.

All three guest runs covered their complete instruction ranges. Native profiles were -O0, -O2 and -O3. No live gameplay was tested.

## Production checks

All three padded objects were byte-identical before installation. The combined independent link and production ELF matched the baseline byte for byte. All 1,475 production object hashes, the map, decompressed image and progress CSV remained unchanged. Existing duplicate Make recipes and unrelated pointer warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,507 remaining guards cover 1,098 Game, 57 Init and one Debugger function.
