# Actor reaction dispatch - 2026-12-23

The direct call from func_15194EA8 at 15194F30 and callback slot 18 of D_80086694 at 800866DC both select func_15194BF0. The indirect sites in func_1505B9C4 and func_1505C1E4 pass a context, actor and pointer to a stack byte. The reaction leaves that byte intact.

The high switch table at 800A82F0 covers IDs 88 through 180. The low table at 800A8464 covers 0 through 22. ID 59 uses a separate equality check. Type 22 invokes both helpers before falling through to the type 124 detach path. The latter reads the current one-based link, sets byte 0x232 to 10, clears pointer 0x218 and resets the source link. The 29 other handled IDs switch to state 6, then check the current player record before releasing a grenade. See [Note 3720](3720-game-grenade-release-20261222.md).

## Matching and verification

- IDO emits 99 of the 100 words and 12 relocation bindings. Four guards bind both switch tables to the original GameData. Five adjust branch distances and two reorder the independent actor reload and linked address calculation. Two restore the unlink store before the branch and insert the saved return address reload in its delay slot. The project now uses 93,549 guard rows.
- Every one of the 116 compact table entries was checked against the retail destination with the one-word layout shift accounted for. The raw MIPS test used the compiler tables. The padded and retail tests used the original tables.
- Each version passed 4,608 MIPS cases entering through the direct call sequence and both indirect dispatch sequences. Controlled helpers exercised link changes and replacement of player state. Checks covered all actor IDs, call order, argument values, stack return, the untouched caller byte and linked-record sentinels.
- Both -O0 and -O2 native builds passed 41,472 cases covering all actor IDs and link values 0 through 26. Both rejected mutations to the ID 59 case, fallthrough, linked byte and release gate.
- Production Make rebuilt one owner with Makefile and CSV timestamps ignored after scoped guard review. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,766 converted functions matched with no address drift.
- All 541 original slots verified. The 285 remaining assembly entries span 239,604 bytes with 147 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
