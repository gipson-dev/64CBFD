# Animation completion callback - 2026-12-23

The retail word at ROM 0x22AE74 is D_8008630C[42]. func_1505E0C4 installs the animation entry's callback at state offset zero. func_1507BDB0 calls it when the timeline crosses the last frame with callbacks enabled. No direct Game JAL targets func_15072B44.

The recovered void callback in game_981E0.c advances the 0x26F through 0x274 cycle and handles individual transitions. IDs 0x10C, 0x156 and 0x167 use state byte 0x197 to select a transition or call func_1507F640. ID 0xBE advances to 0xBF unconditionally. ID 0xC1 does so only with state flag 0x2000 clear.

IDO emits 151 words with a 48-byte frame. All 6 and 75 jump destinations matched retail after rebasing. The compiler schedules the second table index later, shifting the first dispatch block. 35 guards cover the schedule, branch distances and table bindings. No words were added or dropped. The padded owner matches the previous object byte for byte.

Retail, raw and padded MIPS traces agreed across 2,564 cases starting at the callback load at 0x1507BFCC. The test covered IDs 0 through 639 and 0xFFFF with both flags independently varied. It captured helper calls and arguments with stubbed callees. Native 32-bit -O0 and -O2 runs reproduced the 12,744-byte trace and caught mutations to the mask and transition 0x157. Gameplay was not tested.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,871 converted functions match. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 180 remain in assembly totaling 140,920 bytes.
