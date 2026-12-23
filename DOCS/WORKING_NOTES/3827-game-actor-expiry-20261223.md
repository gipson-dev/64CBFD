# Projectile expiration effects - 2026-12-23

func_151C455C calls slot zero of D_8008FBD0 when an effect expires with flag 2 and callback index zero. The US image has one aligned pointer at 0x8008FBD0 and no direct Game calls to func_151C2F48. The callback accepts the owner pointer and returns void.

The surface effect uses the point, surface and tag at offsets 0x30, 0x6C and 0x88 within the owner's 0x110 payload. The first random draw controls scale. The second gives an integer from 25 to 70. GCC originally evaluated these arguments in reverse order. An explicit statement now sequences them on both compilers.

The optional burst uses a strict probability comparison. The settings in game_3BA70.c pair shifts 0, 1 and 2 with multipliers 1, 0.5 and 0.25. The integer effect truncates the position. The subsequent composite packet copies the point again after that call.

## Matching and verification

- IDO emitted 213 words with 16 relocations and the retail 224-byte frame. Two guards relocate the scale spill from 0x50 to 0x4C. Six more move the floating zero initialization and two stores into retail order. The guarded object matches the original in full. There are now 93,680 manifest rows.
- Retail, raw and padded MIPS each passed 900 cases through the actual expiration routine. The harness controlled the random and effect helpers and checked call order, packet fields, point and channel reloads, strict probability boundaries and disabled callbacks.
- Both 32-bit native builds passed 450 cases at -O0 and -O2 and rejected mutations of the probability comparison, modulus, count and signed packet field.
- Production Make rebuilt the owner. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,776 converted functions matched with no address drift.
- All 541 original slots verified. The 275 remaining assembly entries span 228,824 bytes with 137 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
