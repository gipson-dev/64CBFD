# Angular particle emitter - 2026-12-23

func_15153634 samples an inclusive particle count and copies the common fields of a 0x6C-byte emission request into a 0x70-byte particle descriptor. Each iteration draws yaw and pitch, samples speed, lifetime, value and extent, projects motion with four angle lookups, then samples a scalar and a byte. The extent draw supplies both axes. A failed allocation skips the four-byte copy to +0xA8 and the burst continues.

The eight direct Game calls are at 0x150B0508, 0x150C01C4, 0x150C04A0, 0x150C096C, 0x150D8894, 0x151A4CC4, 0x151BF328 and 0x151C4230. No aligned address literal was found in the decompressed image. Caller packet names differ across translation units. The declaration in generated_1D0840 uses a byte for context and passes an unsigned byte. The recovered callee forwards the full register to func_15130280. Caller files are unchanged.

## Compiler and test evidence

The original IDO profile produced all 224 words and 15 relocations directly. A 0x6C-byte output left the stack offsets four bytes low. The 0x70-byte layout used for similar requests restores the 0x100-byte frame. The reserved tail is inferred from layout, with no new writes. Valid inputs require nonzero divisors.

Retail, relocated raw C and padded code each passed 2,048 MIPS cases starting at the eight call instructions with seeded arguments. The tests executed the delay slots, retail angle helper and memcpy, with controlled random draws and intercepted spawns. They checked all descriptor bytes including unwritten regions, input preservation, mixed spawn outcomes and payload boundaries. They do not exercise entire callers or visual rendering.

Native 32-bit tests at -O0 and -O2 passed 1,024 cases each. Both rejected a reversed vertical motion sign and a shifted payload destination.

The production build recompiled generated_17CAF0. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,811 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 240 assembly functions occupy 204,024 bytes, including 100 frames for further caller and ABI review.
