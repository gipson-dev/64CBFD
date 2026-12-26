# Packed RGB callback register recovery

[Note 1399](1399-packed-color-callback-byte-match-20261015.md) recorded seven guards for `func_1516E8CC` (`updatePackedColorRamp`). The record at offset 0x26 stores a byte index. Keeping that index as u8 and using the promoted integer cursor to address the threshold table gives IDO the original A1 lifetime at offsets 0xC0, 0xCC, 0xD0, 0xD8 and 0xDC. The compiler flags and callback signature are unchanged.

All 246 compiler words and ten relative relocations now match the start of the retail slot. Two guards at 0x3D0 and 0x3D4 preserve the unreachable second JR RA and its delay slot. The linked slot is 248 words. This remains a guarded match with no additional compiler-only credit.

Run `python3 -B scripts/verify-game-packed-ramp.py`. It checks the fresh object against the fitted prefix, resolves all references and compares the ELF and US reference. The existing callback oracle passed 3,072 guest cases including aliases, fired access fault checks and 256 connected updater cases through dispatch table index zero at ROM 0x231660. SDK32 passed 512 cases at each of -O0, -O2 and -O3. Incorrect fade speed and omitted height writes failed at each level. Native coverage uses bounded ramp starts 1 and 9. No gameplay or hardware FCSR claim is made.

All 29 neighbors, the complete object and all 1,475 production object hashes were unchanged. Focused Make preserved ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. The independent 67,108,864-byte US ROM check passed with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

92,126 guard rows remain across 1,226 functions, including 1,165 Game, 59 Init and two Debugger routines.
