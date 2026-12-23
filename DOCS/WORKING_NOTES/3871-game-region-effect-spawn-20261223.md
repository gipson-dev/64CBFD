# Region effect spawn - 2026-12-23

func_151A6068 builds an actor request from a region source. The only direct Game call is at 0x151A6038 in func_151A5F70. No aligned address literal was found in the decompressed image. The caller passes flag bit zero as the activation argument and bit one as the mode value, preserving 2 for a set bit.

After a successful allocation the routine copies a 28-byte payload to +0x110. With activation enabled it requests an attached effect at the source position plus half the signed height on Y, then stores the returned pointer at +0x120. An arithmetic shift rounds odd negative heights down. Sound 0x1AA follows the source through func_1000EF40 whenever activation is enabled, even if either allocation fails.

## Compiler and test evidence

Keeping the child Header and Header2 local to the active branch restores the stack layout. Masking the phase to eight bits and adding the negative offset directly produces the retail register choices and floating add. IDO matches the 0xD8 frame, 186 words and 17 relocations with no new guards. The padded object matches all 15 functions.

Each of retail, relocated raw and padded code passed 1,280 MIPS cases starting at the region event handler. Tests ran the actual memcpy with controlled random values and intercepted actor, child and audio calls. They checked the full descriptor, copied payload, argument order, child pointer, source flag and event value. Cases included wrong commands, absent IDs, negative counts, disabled-state gates, both flags, signed heights and allocation failures.

Native 32-bit builds at -O0 and -O2 each passed 2,048 cases. Both detected replacing the signed shift with division and suppressing sound on allocation failure. Visible effects and audio playback remain outside these tests.

The production build recompiled generated_1D2B10. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,815 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 236 assembly functions occupy 200,992 bytes, including 97 frames for further caller and ABI review.
