# Carried actor animation events

The event walker func_1506AD30 calls D_800863FC[command] at 0x1506AEC0 after publishing the event payload in D_800D1580. Both recovered callbacks take no arguments and return void. Each has one aligned pointer in the US image and no direct Game JAL.

## Command 122

Slot 122 at ROM offset 0x22B0A4 targets func_15072420. The low byte selects the spawn key. A missing key exits before changing the tables. Bit 23 skips cleanup of the existing actor. The callback clears the key flag and byte 2 of the 48-byte spawn descriptor, then converts the returned one-based slot to an actor pointer. A zero result stops initialization.

Bits 8 through 14 supply the carried parameter, bit 15 selects zero or four for byte 0x101 and bits 16 through 22 supply the command. The callback records the owner and player indices, copies the owner position, handles the conditional back-reference for owner ID 0x53 and sets flag 2 for actor ID 0x16 in level 0x3F.

All 147 words and 21 relocations match directly from C with a 56-byte frame.

## Command 100

Slot 100 at ROM offset 0x22B04C targets func_150727F0. It scans slots 0 through 24, clearing the pointer at 0x218 and updating byte 0x232 only for active actors owned by the current player. The loop deliberately excludes slot 25. IDO emits the retail first iteration and six groups of four. The 74-word leaf has 20 relocations. Ten guarded rows bind array offsets to the corresponding retail field and element symbols. No instruction scheduling changes were required. Total guard count is 95,546.

## Separate entry inside command 119

Slot 119 at 0x22B098 points to func_1506D2E8. Slot 16 at 0x22AEFC points to the separate return at 0x1506D4EC inside the same 524-byte span. Keep this span under review until the build can preserve both entry points. The inventory verifier checks all four pointers in the linked Game data and the independent return and delay slot in Game text. In-memory mutations of each pointer and the return were detected.

## Verification

Private tests under conker/build/asm-3923-private compared 640 cases on retail, raw and padded MIPS, half through the event walker. Lookup, cleanup and spawning helpers were modeled. Cases included absent keys and actors, suppressed cleanup, failed spawning, owner back-references, level-specific flags and slot 25 exclusion. Native 32-bit builds matched the 80,476-byte trace at -O0 and -O2 and detected mutations to the cleanup mask and scan bound. Gameplay was not tested.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,870 converted functions match. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 181 remain in assembly totaling 141,524 bytes. The frame review queue fell to 44 after converting one frame and flagging the command 119 span. Command 100 was a leaf.
