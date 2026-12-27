# Game startup motion direct match

[startMotionPresetAndSound](../../conker/src/game_3BA70.c#L125) (func_1500E8C0) now matches all 120 words and 24 relocation sites directly from IDO. The 48 scheduling guards from [Note 2873](2873-game-startup-motion-preset-matching-20261204.md) are gone.

Both channel calls precede the local descriptor block. The zero at offset 0x2C is initialized independently and the two zero velocity components are set alongside velocity Z after position setup. The descriptor is private until the provider receives it. The sound position still depends on the scene read after that call. The frame remains 144 bytes.

## Verification

- Run `python3 -B scripts/verify-startup-motion.py`. The live check compares unguarded IDO code and bindings to the production object, then compares the bound instructions against the ELF and retail ROM. All 240 guest cases passed and covered every instruction. The harness checks the complete 80-byte descriptor, calls, saved registers and memory effects.
- The same source passed 1,920 SDK32 calls across -O0, -O2, -O3 and -O2 with LTO, including direct and indirect calls. All six negative controls were detected. Services are modeled. Gameplay was not tested.
- `python3 -B scripts/verify-level-startup.py` passed 768 linked caller cases and 768 native dispatch cases per profile.
- The six-function fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,737 guard rows remain across 946 Game, 56 Init and one Debugger function.
