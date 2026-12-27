# Game transformed quad scheduling

[buildTransformedQuadVertices](../../conker/src/game/generated_FA360.c#L175) (func_150CD59C) now has 48 guarded words, down from 56. The zero used by the transform is local to the path after buffer acquisition. IDO now initializes the same floating-point register on both successful paths before the shared width load. Raw words 40 and 43 through 49 now match retail (zero-based). The other four functions in the file retained their complete raw code and relocation tables.

Of the 151 instructions, 103 now match directly. The remaining guards span words 75 through 140. They account for the early loop counter initialization, reuse of the owner register after the motion adjustment, and scheduling the counter update in the branch delay slot. The frame remains 216 bytes.

## Verification

- Run `python3 -B scripts/verify-transformed-quad.py` under WSL after building. The verifier checks a new IDO compilation against the guard ledger, fitted object, linked ELF and retail slot. With the frozen n385 baseline, add `--symbolic` to compare all eight combinations of buffer availability, freshness and negative motion.
- Local replay passed 1,884 guest cases across the raw, original and fitted streams, 799 access boundaries and 512 cases through the 26-word callback window at slot 17. All 151 root instructions ran. Trigonometric helpers were bounded. No hardware exception or gameplay claim is made.
- The native SDK32 harness passed 998 vectors at -O0, -O2 with LTO and -O3 with LTO, totaling 5,988 entries. All 21 negative controls failed as expected.
- The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,323 guard rows remain across 941 Game, 56 Init and one Debugger function.
