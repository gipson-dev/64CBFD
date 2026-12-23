# Class 53 event handler

Recovered func_151604A0, the last assembly body in game_18D770.c. There is no direct Game JAL. The aligned pointer at US offset 0x230A48 is D_8008B4A8[53].unk1C at 0x8008BF88. The three column walkers func_15169070, func_15169260 and func_1516944C pass the owner, a 32-bit payload and an unsigned command byte.

## Dispatch

For five targeted commands, the event's first byte must match the owner's byte at 0x12. A mismatch exits without falling through to the registry.

| Command | Action on match |
| --- | --- |
| 0x17 | Clear byte 9 of the linked record |
| 0x18 | Set that byte to one |
| 0x1C | Submit a positional sound using three signed coordinates, volume 16000 and distances 500 and 1000 |
| 0x1F | Select update slot 11 and clear byte 9 |
| 0x22 | Request owner removal |

All other commands use the callback in D_8008B150 indexed by the owner's identity, when present. Among indices 0 through 23, the populated entries are 16, 17 and 21. The test uses those three entries and null slot 0. The inner switch retains a no-op case at zero so IDO indexes the second table by the original command. The outer switch excludes zero from the targeted path.

## Verification

All 47 compact switch destinations, rebased from the function start, matched the two retail tables at 0x800A6A18 and 0x800A6A48. IDO emitted the complete 88-word body with a 72-byte frame and eight relocations. Four expected-word guards bind the two compact table references to the separate retail symbols. Two swap the independent identity loads. No insertions or omissions. Total guards now number 95,482.

Private tests in conker/build/asm-3921-private compared 2,048 cases on retail, raw and padded MIPS. They cover every command byte, matching and mismatched identities, empty and populated callback slots, direct calls and all three retail column walkers. External helper calls and child callbacks were modeled. Native 32-bit builds reproduced the 28,608-byte trace at -O0 and -O2 and caught mutations to the identity gate and sound volume. No gameplay or audio playback was tested.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,867 converted functions match. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 assembly slots, 184 remain totaling 142,972 bytes with 47 frames for review.
