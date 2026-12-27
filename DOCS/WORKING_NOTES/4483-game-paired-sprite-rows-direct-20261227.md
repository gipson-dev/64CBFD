# Paired sprite rows from C

[createPairedSpriteRows](../../conker/src/game/generated_1F4650.c#L2311) (func_151CCF08) now emits all 199 instructions in retail order. Reading the owner slot at +0x23D before the sprite offsets, scales and dimensions gives IDO the original load schedule. The six assignments only write independent fields of the local descriptor. No call or owner write intervenes.

This removes the 66 guards at word indices 58 through 123, including four relocation sites. The 312-byte frame, ten bindings and caller at 0x151C9E70 are unchanged. See [Note 3322](3322-game-two-sprite-rows-match-20261218.md) for the two rows and allocation behavior.

## Verification

Run `python3 -B scripts/verify-151ca6a0-markers.py` from the repository root. It now checks both builders against US Game text before padding. The private Note 3322 fixture exercised retail, raw and padded code with all 256 allocation masks for each of four signed kind values. Each stream reached 196 of 199 instructions. Columns 0 through 3 never take the negative conversion path. The native i386 builds at -O0 and -O2 each reproduced all 1,638,400 observed bytes. The helpers are modeled. Gameplay was not tested.

The 46-function owner object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the previous build. Existing duplicate Make recipe warnings remain. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched byte for byte with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 87,978 remaining guard rows cover 1,019 Game, 57 Init and one Debugger function.
