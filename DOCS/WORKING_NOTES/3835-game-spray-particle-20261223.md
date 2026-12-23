# Spray particle request - 2026-12-23

Recovered func_151D9014 in game_2062D0.c. The 19 direct US calls comprise 16 C callers and three retained assembly callers (func_15135DD0, func_151AC61C and func_151C577C). No aligned address literals were found. The 16-argument o32 interface passes the surface address in a single stack word. Some callers declare this as a typed pointer. The definition keeps the owner's s32 convention and forwards the word to the factory. Several wrappers return the resulting pointer directly.

The selector dispatches through 13 entries at D_8008FCD0. Styles 64 and 103 shrink both dimensions. Lifetime -99 selects a 300-tick request with separate timing parameters. The factory receives the 112-byte particle layout shared with func_151DC034. On success the routine copies 28 bytes to offset 0xA8, including two trailing padding bytes. The host path sequences the flag draws explicitly and uses the verified zero vector value for D_800A5480.

IDO emits all 248 words with the original 200-byte frame and 24 relocation bindings. Separate flag bits and explicit low-byte masks recovered the temporary register allocation. No new guards were needed. The padded object matches the complete original owner.

The guest harness exercised each real JAL and delay slot with synthetic arguments, all 13 selectors and eight input combinations. All 1,976 cases passed separately for retail, raw and padded code. It checked defined request and payload fields, RNG order, allocation failure, return value and stack restoration with mocked external calls. The native 32-bit harness passed 32 cases each at -O0 and -O2 with undefined-behavior traps. Both builds rejected mutations to lifetime, flags, payload offset and callback selection. These tests do not establish gameplay acceptance or 64-bit pointer portability.

Production Make compiled one owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,716 existing word guards. All 5,784 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 267 assembly functions occupy 220,420 bytes, including 129 frames for further caller and ABI review.
