# Two-layer view overlay - 2026-12-23

The only pointer to func_151D2830 is D_8008B4A8[60].draw at 0x8008C0E0. No direct Game JAL was found. The list renderer func_151674F8 passes the display-list cursor, node and signed 16-bit view. The creator func_151D26C0 and update callback func_151D275C share the entry's age, phase and alpha fields.

A mismatched view or zero alpha returns the incoming cursor. Otherwise the callback obtains resource 0xA48 through func_1510D0EC and loads a wrapping 64 by 64 IA8 texture. It emits two 320 by 240 rectangles. Green uses the entry alpha, vertical offset 1024 and steps of 1024. Red uses half alpha, zero vertical offset and steps of 512. Both use phase times eight as the horizontal offset. The active path appends 20 commands.

## Verification

IDO produced 159 instructions with the retail 32-byte frame and three bindings. The padder preserves the four trailing zero bytes outside the symbol. No guards are needed. This removes the final assembly inclusion from generated_1FFB70.c.

Retail, raw IDO and padded MIPS each passed 2,048 direct and 2,048 renderer cases. The renderer exercised both rows and whole-column rollback. The resource lookup and column selection helpers were modeled. The direct tests compared command streams, cursor movement and helper calls. Native 32-bit SDK builds at -O0 and -O2 matched the direct traces and detected changes to view selection, alpha scaling and texture step. No visual gameplay test was performed.

The production object and ELF matched the independent prediction changing only the function symbol size from 640 to 636 bytes. All 1,474 other objects, the map, decompressed images and 189,088 protected Game bytes stayed identical. The complete US ROM matched at 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. All 5,882 converted functions match. The original 541 slots include 169 remaining assembly routines totaling 128,516 bytes with 34 frames requiring further review.

## Next pair

func_150EA11C and func_151AA6D8 each occupy 884 bytes. Their US pointers are at 0x80089B40 and 0x80089B38 respectively. Sixteen linked words differ. Assembly instructions agree after normalizing data symbols and local labels. Check the dispatcher and preserve the separate data bindings and values when testing a shared C implementation.
