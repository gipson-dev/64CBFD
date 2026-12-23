# Paired attachment callback 64 - 2026-12-23

Recovered func_151BDD8C in generated_1E73B0.c. The only aligned reference in the decompressed US image is at 0x22F0A8, slot 64 of D_8008A4E8. The dispatcher func_15149264 supplies a struct260 pointer. The constructor func_151BD828 selects 64 and copies 24 bytes to +0x28, comprising the owner pointer, its identity byte with padding, and two pairs of effect pointers.

When the owner is inactive or its identity has changed, the callback sets the record timer to -1. With a usable matrix and a state low nibble other than 15, it transforms four points and updates each attached pair. Otherwise it clears the corresponding enable bits. For the first four owner slots it also sets the primary dimensions and secondary scale from input bit 0x8000.

## Verification

- Scoping the primary payload pointer to its final conditional block removed the last 24 register differences. IDO reproduced all 200 words, the 168-byte frame and 13 relocations. The guard count remains 93,716. The complete padded object, including users of the expanded 812-byte owner layout, matched the previous build.
- Retail, relocated raw and padded guest code each passed 2,560 cases, half through the original dispatcher. Tests covered all 16 attachment masks, expiration, missing matrices, suppressed state, four owner indices and both input states. Both floating-point and fixed-point inputs ran through the original transform with a scaled and translated matrix. The fixed-point runs reached guMtxL2F 768 times across the three images.
- Native 32-bit C passed 800 cases at each of -O0 and -O2 with a transform stub. Four deliberate mutations failed at each optimization level.
- Production Make rebuilt the owner. All 1,475 objects, ELF, map, binaries and 189,088 protected data bytes stayed identical. Independent US ROM verification passed 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or PC port test was run.
- All 541 original slots verified. The 270 remaining assembly entries span 224,188 bytes. All 5,781 converted functions match with zero address drift.
