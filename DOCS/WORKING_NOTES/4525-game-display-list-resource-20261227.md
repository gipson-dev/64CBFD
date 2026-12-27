# Game display-list resource constructor

[createDisplayListResource](../../conker/src/game/generated_215960.c#L1870) (`func_151ED90C`) now emits all 147 words and nine relocation sites directly. This retires all 39 guard rows from [Note 2889](2889-game-display-list-resource-constructor-guarded-match-20261205.md).

The constructor allocates every destination before copying the lists. Each loop explicitly extracts an unsigned byte into a 32-bit opcode local. The copy loop reads the opcode from the copied command and updates the destination in place. IDO now reproduces the original register lifetimes and branch operands throughout the 64-byte frame.

## Verification

Run `python3 -B scripts/verify-display-list-resource.py` after building. It compares unpatched IDO output and relocation bindings with production, then checks all 588 linked bytes against the ELF and US reference at 0x21ADBC. The historical model uses the direct object in both candidate slots. The native fixture uses the current textureCountdown field name at offset 0x15.

- Private and installed runs passed 1,272 model cases covering all 147 instructions, zero to four lists, parse and allocation failures, cleanup order, overlapping command buffers and live table changes.
- The 182 cases through the 18-word caller window cover both constructor calls and pointer publications. The original matrix identity helper ran. Other services were modeled. The complete caller, hardware and gameplay were not tested.
- Fault tests passed 426 access-cut comparisons, 230 sparse memory comparisons and 21 additional alignment and alias comparisons.
- Native SDK32 runs passed 1,272 cases at each of -O0, -O2, -O3 and LTO with strict aliasing and UBSan. All nine deliberate errors were detected.

Focused Make preserved the complete 27-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,601 guard rows remain across 994 Game, 57 Init and one Debugger function.
