# Game registered list walkers

Both [registered object walkers](../../conker/src/game_1944C0.c#L154) compile directly. Each emits all 74 words with eight relocations and a 64-byte frame. Removing 35 guards per walker retires 70 rows.

| Routine | Callback field | Frame-loop call site | Earlier match |
| --- | --- | --- | --- |
| walkRegisteredObjectUpdates (func_151670C0) | unk0 | 0x1501936C | [2290](2290-game-registered-update-walker-match-20261112.md) |
| walkSecondaryObjectCallbacks (func_151671E8) | unk4 | 0x150192EC | [2316](2316-game-secondary-callback-walker-guarded-match-20261112.md) |

The two rows each span 104 pointers (0x1A0 bytes on N64). The walkers inspect columns 0 through 100. Indexing the row type recovers the shift and add sequence. Indexing D_8008B4A8 by the same column lets IDO load the callback before the next pointer and save the next pointer in the call delay slot. The callback can change the live iterator slot. Both routines reload that slot after the call.

The [frame loop](../../conker/src/game_45B80.c#L411) ignores both return values. The primary declaration now agrees with the void definition. Its caller object remained byte-identical.

## Verification

- The [regression](../../scripts/verify-registered-list-walkers.py) checks unpatched IDO output, relocation bindings, installed objects, linked bytes and retail bytes.
- Each walker passed 96 MIPS cases with modeled callbacks. All 148 instruction addresses were visited. Checks cover callback order, saved registers, memory, nesting depth, link changes and iterator replacement.
- Native 32-bit builds at -O0 and -O2 with undefined behavior checks each exercised 4,040 walks across both callback fields, both rows, every active column, starting depths zero through four and two iterator behaviors. Gameplay and hardware were not tested.

Focused Make rebuilt both translation units. All 1,475 object hashes, ELF, map, binary and progress CSV stayed unchanged. Duplicate Make recipe warnings and pointer conversion warnings elsewhere in game_1944C0.c remain. All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,142 guard rows remain across 981 Game, 57 Init and one Debugger function. Direct matches total 4,265 Game, 435 Init and 180 Debugger.
