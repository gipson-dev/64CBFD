# Owner packet initialization order

Splitting independent writes onto separate lines recovers 44 IDO scheduling words in generated_179F30.c. The source file compares equal to the prior revision after splitting on whitespace. The shared structures, helper calls, source order and compiler options are unchanged.

| Callback | Raw words matching | Guards before | Guards now | Relocations |
| --- | ---: | ---: | ---: | ---: |
| [attachPairedOwnerEffects](../../conker/src/game/generated_179F30.c#L625) (func_1514D64C) | 186 / 200 | 44 | 14 | 13 |
| [attachOwnerEffectWithVerticalVector](../../conker/src/game/generated_179F30.c#L1041) (func_1514E31C) | 105 / 123 | 32 | 18 | 7 |

The paired callback still uses a 304-byte frame before normalization. Two guards remove eight unused bytes and twelve restore floating-point register allocation for the second packet. The single callback has the retail frame. Its remaining differences span offsets 0x18C through 0x1D0, where IDO stores two zero components of the final vector after preparing the outgoing arguments. See [2735](2735-game-owner-packet-pair-callback-guarded-byte-match-20261127.md) and [2736](2736-game-owner-single-packet-callback-guarded-byte-match-20261127.md) for the original contracts.

## Verification

Run `python3 -B -m unittest -v tools.tests.test_game_owner_packets_live` with tools 9aa0c357 after building. The test checks each remaining guard against raw and installed code, compares relocations, verifies linked bytes against retail and runs both streams with modeled helpers and with the original packet wrapper and memcpy. The paired callback passed 2,560 cases and the single callback passed 1,280. The paired callback uses the corresponding private frame for each stream.

Separate temporary runs fed the current source to the historical SDK32 native harnesses in place of their frozen snapshots. At each of -O0, -O2 and -O3 the paired callback passed 229,376 cases and the single callback passed 28,672. The harnesses detected eight and ten negative controls respectively. Helpers are modeled in native runs. Gameplay was not tested.

The complete 78-function object and all 1,475 production object hashes matched. ELF, map, binary and progress CSV stayed identical. Existing pointer conversion and Make recipe warnings remain. The complete 67,108,864-byte US ROM passed byte comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,109 remaining guard rows cover 1,021 Game, 57 Init and one Debugger function. The compiler-only count stays at 4,840 of 5,919. All 5,919 linked C functions match with zero drift. The assembly audit retains 132 slots.
