# Game paired attachment direct match

[createPairedAttachmentEffect](../../conker/src/game/generated_124260.c#L69) (func_150F6DE4) now matches all 162 instructions directly from IDO. Declaring the child descriptor after the payload copy and assigning its width and height together restored the original scheduling. All 89 guards were removed. The 304-byte frame and the six neighboring functions' raw code and relocations are unchanged.

The caller at 0x1509D2D8 in func_1509D180 uses the returned parent in the next call with the owner and code 27. The constructor still copies 120 bytes with 106 left untouched and reuses the descriptor for the blue and red children.

## Verification

- Run `python3 -B -m unittest -v tools.tests.test_game_paired_attachment` under WSL from the repository root after building. All four tests passed. The test now requires zero guards, checks the complete owner compilation and eight relocations including the 1511.0f literal, and compares the linked function and six caller words to retail. The native trace fixture now uses the current tint argument types.
- The constructor passed 48 guest cases covering all 162 instructions and 128 native cases at -O2, including allocation failure and missing children. These are isolated tests, not gameplay verification.
- The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,175 guard rows remain across 940 Game, 56 Init and one Debugger function.
