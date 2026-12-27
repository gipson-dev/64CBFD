# Actor link clearing matches directly from C

`func_15060D54` (`clearRemovedActorLinks`) now emits all 117 words and 14 relocation sites with no frame, guards or inserted instructions. This removes the 31 guards including three insertions from [Note 2821](2821-game-actor-slot-link-clearer-match-20261202.md). The compiler profile and void interface are unchanged.

One indexed loop scans occupied slots 0 through 24, leaving slot 25 alone. IDO handles slot zero separately and unrolls the other 24 iterations in groups of four. Unsigned subtraction preserves the wrapped 32-bit address difference. Both the dividend and the 812-byte stride are signed for division before adding one to obtain the link ID.

The owner object changed. Eight relocations now reference D_800CC2D0 instead of three aliases. The low halves encode the second actor at +812, the first link load and store at +101 and the scan limit at +20300. D_800CC335 drops out of the object's undefined symbols. No data section changed. Linking resolves these addresses to the original values.

Run `python3 -B scripts/verify-game-actor-link-clear.py` under WSL. It checks fresh IDO code and bindings against the production object, ELF and retail slot. The guest oracle checked ordered accesses and memory across 724 cases, 394 fault-prefix runs and eight cases through the real JAL and delay slot at 0x150611A8. It reached 97 words. The remaining 20 are unreachable division checks and traps for the fixed positive divisor. The entire caller was compared statically. Live gameplay was not tested.

Separate SDK32 tests checked every byte of all 26 records at -O0, -O2 and -O3 across 2,172 executions with strict aliasing and UBSan. All six negative controls at -O2 produced incorrect output as expected.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,644 guard rows remain across 1,163 functions, including 1,105 Game, 57 Init and one Debugger function.
