# Effect profile envelope - 2026-12-23

The only retail pointer to func_151658DC is D_8008B390[0] at 0x8008B390. The class 57 update routine func_1516489C calls it through the descriptor update index. No direct Game JAL was found.

The callback advances elapsed time by D_800BE9A4. The four vectors cover six amplitudes and six rates. During the rise, each component uses its first slope times elapsed time. The hold phase copies the four original vectors. During the fade the callback reads the second slopes in order 1, 0, 3, 2 to undo the constructor's pair swap. At expiry it returns zero without overwriting the last values.

Keeping the local fade time inside its branch recovered the retail return sequence. All 169 words and two relocation bindings match directly from C. This removes the final GLOBAL_ASM in generated_191C30.c.

## Verification

Retail, raw IDO and padded MIPS passed 1,024 cases covering phase boundaries and zero-length intervals. Native 32-bit builds at -O0 and -O2 reproduced the return, twelve outputs and elapsed time. Both detected changes to comparison strictness, channel pairing and expiration. A separate integrated run used the real preset dispatcher, constructor, update walker, profile, gain, angle wrap and sine routines. All eight presets across four views reached the cleanup call. The 32 lifecycles matched for all 5,964 frames per image with allocation, memcpy and cleanup modeled. No gameplay run was performed.

All 1,475 objects, ELF, map, decompressed image and 189,088 protected Game bytes remained identical. All 5,880 converted functions match. The independent 67,108,864-byte US ROM comparison passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 171 remaining assembly slots occupy 130,080 bytes with 36 frames awaiting review.
