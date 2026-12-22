# Segment callback return value - 2026-12-22

The actor callback func_151C1180 at 0x151C1180 reads D_800E0930 and calls it with the position, displacement and output point. It branches on the returned v0 at 0x151C1224. The initializer func_150106B0 installs [func_150EB430](../../conker/src/game/generated_1188E0.c). The startup reset in game_3B920.c clears the slot.

The old header declared two arguments and a void return. The existing definition accepted three arguments but discarded the result of func_150EB484. Retail calls that query at 0x150EB46C and returns with v0 intact. The wrapper now explicitly returns the query result. Both the declaration and the callback slot use the same three float pointers and signed 32-bit result.

## Verification

The corrected wrapper retains all 21 original words without guards. The complete padded object and linked ELF match the baseline. The MIPS harness executed the retail initializer and called the installed address with 256 combinations of vectors and controlled query returns. The native 32-bit harness checked 512 calls across -O0 and -O2 and rejected four mutations to the return value or vector addition.

Of 1,475 inventoried objects, 1,474 were identical. The saved debugger_258ED0.c.o matched the pre-build SHA-256 464c17b5aaf5baed71cb687d54237d5b8683132d3d3b03a05aa769ddf72b019d. Only its .mdebug section changed, from 0x39F14 to 0x39F1C bytes. The only map change was that section size. The machine code, relocations, protected data, guard ledger and progress files are unchanged.

The production recount remains 5,528 / 5,528 linked matches. The [US verifier](../../scripts/verify-us-rom.py) reproduced all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Next target

The private func_151C1180 trial has the expected 232-byte frame. Its 249 instructions still differ from the 252-word slot around the zero-length test, trace setup and attachment register. It remains assembly in production. See [Note 3634](3634-game-surface-crossing-trace-20261222.md) for its actor callback table entry.
