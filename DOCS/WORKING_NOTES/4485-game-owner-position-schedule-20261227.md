# Owner position effect scheduling

[createOwnerPositionEffect](../../conker/src/game/generated_124920.c#L103) (func_150F802C) now emits 77 of 100 words directly. Clearing the last word of the private tail before copying Z leaves all three coordinate reads in order. Both writes finish before the allocation call. This recovers 26 previously guarded positions and changes four expected input words at +0x54, +0x58, +0x64 and +0x68. No new offsets need guards. The remaining 23 guards preserve the instruction and relocation multiset.

## Verification

Run `python3 -B scripts/verify-150c01dc-impact.py` after building. The check now covers both effect builders. It compares the raw and padded instructions with their bindings, checks each remaining guard and compares the bound code with US Game text.

The [Note 2701](2701-game-owner-position-preset-match-20261125.md) fixtures ran in a private directory with the new raw and generated objects. The native fixture used the current struct17 definition and struct127 forward declaration from structs.h. The function body was unchanged by the fixture. The symbolic checks covered success and failure at four link layouts. The guest suite passed 496 cases per stream and visited all 100 words. The bounded caller test covered 532 cases per stream, including 512 child calls. SDK32 native execution passed 2,048 cases at each of -O0, -O2 and -O3 and rejected all 12 mutations. These checks cover the complete 200-byte frame at call boundaries and return. Raw private fault order and live gameplay remain unverified.

The 17-function owner object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the previous build. Existing duplicate Make recipe warnings remain. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched byte for byte with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 87,949 remaining guard rows cover 1,019 Game, 57 Init and one Debugger function.
