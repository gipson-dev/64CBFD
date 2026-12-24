# Six-channel effect update - 2026-12-23

The update walker func_151670C0 visits D_8008B4A8[57].unk0 at 0x8008C03C in both rows. This is the only aligned pointer to func_1516489C. No direct Game JAL was found.

Flag 1 decrements the signed duration. A negative result skips the profile callback and requests a stop. Otherwise update index -1 bypasses the callback and a zero callback result requests a stop. Flag 4 allows an optional gain callback. Each channel advances its angle by rate times frame delta. Flag 2 clears the rate and angle at the next change of half-cycle. The sine contribution uses amplitude and gain. Cleanup waits until all six rates are zero.

The final read uses a const volatile view to reproduce the retail register allocation. All 402 words, 56 bindings and the existing preset jump table match with no additional guards.

## Verification

Retail, raw IDO and padded MIPS each passed 1,024 direct and 1,024 walker cases with modeled profile, gain and cleanup calls. Native 32-bit builds at -O0 and -O2 reproduced the same 1,024 traces and caught three mutations. A separate integrated run used the real preset dispatcher, constructor, update walker, profile, gain, angle wrap and sine routines. All eight presets across four views reached the cleanup call. The 32 lifecycles matched for all 5,964 frames per image with allocation, memcpy and cleanup modeled. No gameplay run was performed.

All 1,475 objects, ELF, map, decompressed image and 189,088 protected Game bytes remained identical. All 5,879 converted functions match. The independent 67,108,864-byte US ROM comparison passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 172 remaining assembly slots occupy 130,756 bytes with 36 frames awaiting review.
