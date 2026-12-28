# Game dual impact position snapshot

[submitDualImpactEffects](../../conker/src/game/generated_EC420.c#L503) (func_150C01DC) now emits 177 of 185 instructions directly, up from 163 in [Note 4488](4488-game-impact-position-schedule-20261227.md). Both requests use the position captured before the first helper call. Starting the descriptor lifetimes after all three coordinates are captured recovers 14 instructions, including the resource and scale bindings. All 24 raw relocations now match.

The eight guards at +0x28C through +0x2A8 remain. IDO stores the flags and five bytes before the two shared scales. Retail writes both scales first. This changes intermediate stack contents without changing the final packet. The other nine functions in the file retained their raw code and relocations.

## Verification

- Run `python3 -B scripts/verify-150c01dc-impact.py` under WSL after building. It checks the exact store permutation, remaining expected and replacement words, bindings and all 740 bytes against US Game text.
- The Note 2648 fixtures ran with the current source body and new objects. The historical source hash no longer applies. All 128 guest cases per stream agreed on final state and visited all 185 instructions collectively. The padded and retail streams agreed at all 306 access cuts. The raw stream differed at 42 cuts. Both indirect caller windows passed across 64 cases per stream.
- Native SDK32 tests passed 8,192 cases per profile at -O0, -O2 and -O3 with UBSan. All eight negative controls were detected. The two helper calls were modeled. No live gameplay claim is made.
- The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,138 guard rows remain across 939 Game, 56 Init and one Debugger function.
