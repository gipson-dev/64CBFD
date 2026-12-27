# Class 40 owner reference events

[handleOwnerReferenceEvent](../../conker/src/game_161520.c#L288) (func_151347CC) now matches all 73 words and three call relocations directly. [Note 2150](2150-game-owner-reference-command-handler-match-20261107.md) established the callback ABI. The class 40 descriptor holds the callback at US offset 0x2307A4.

Command 0x2D treats the two incoming addresses and the live reference as unsigned 32-bit words. Reading the current owner directly in each comparison lets IDO emit bnel t9,v1 at +0x100. The previous temporary reversed the operands. Equal references take the first path and copy the second tag. The record still uses the full word at +0x1C for this descriptor even though generic struct102 names only a halfword there.

[Verification](../../scripts/verify-owner-reference-event.py) ran 8,192 MIPS cases through the original five-instruction dispatch window at 0x15169160. Every command ran against both tag outcomes, both state gates, distinct and equal pairs, and four current references. The test checks all 128 fixture bytes, the input packet, stack and cleanup calls. The SDK32 aligned word fixture passed 8,192 cases per profile at -O0, -O2 and -O3 and rejected three deliberate errors. Cleanup was intercepted. No full dispatcher, gameplay or hardware test ran.

The 65-function object was identical. The private and production links preserved the ELF. The 1,475-object audit found no unexpected changes. Existing Make recipe warnings and two unrelated IDO pointer warnings remain. All 5,919 linked C functions match without drift. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,836 guard rows cover 1,048 Game, 57 Init and one Debugger function. Assembly remains at 84 Game, 47 Init and one Debugger slot.
