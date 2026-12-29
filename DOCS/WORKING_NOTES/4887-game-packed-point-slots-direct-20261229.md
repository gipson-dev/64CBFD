# Game packed point slots direct match

[buildPackedPointSlots](../../conker/src/game/generated_C1D70.c#L109) (func_1509499C) now compiles directly to all 71 retail words. The local end initially holds the packed byte. Once first has captured the low nibble, end takes the high nibble plus one as the exclusive slot limit. This reproduces the register lifetimes without changing the three loops. The 22 guards from [Note 4808](4808-game-packed-point-slot-registers-20261229.md) are gone.

Both owner compiler profiles preserved the other 18 functions and relocation maps. The [verifier](../../scripts/verify-packed-point-slots.py) now rejects every guard on this function. It compares compiler output with the fitted object, ELF and retail bytes. The [native mutation test](https://github.com/gipson-dev/64CBFD-Tools/blob/373cf981954f88767698b889699dbd32a350aa6d/tests/test_game_point_slot_provider.py) exercises the exclusive bound in both historical and current source forms.

Run python3 -B scripts/verify-packed-point-slots.py --behavior after building the US image. The harness passed 6,144 guest cases across all 256 ranges, 4,608 simulated access faults and 2,048 connected transform cases. Native 32-bit runs passed 2,560 cases each at -O0 and -O2 and rejected four mutations. Faults are simulated.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
