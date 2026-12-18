# 3266 - Scene motion effects

## Scene setup slot 8

At 0x1500E55C, `func_1500E470` dispatches through D_80082D90 using the scene byte at offset 0xA. Slot 8 at 0x80082DB0 selects `void func_1500F40C(void)` in generated_3C740.c. The routine calls func_1500F378 twice and saves four results from func_1500F290 in D_800D98D0 for cleanup.

Each call to func_15189900 receives a copyable 80-byte descriptor and an enable flag of 1. The nine submissions reuse the same parameters but change position, velocity and heading. The heading calculation truncates to a signed halfword before subtracting 64. Unknown fields retain their byte offsets.

## Verification

IDO emitted a 120-byte frame and 362 of 366 instructions directly. Four expected-word guards at offsets 0x17C through 0x188 exchange two pairs of independent stack stores. Three zero words complete the slot at ROM [0x3C8BC, 0x3CE80). The compact constant pool matches all 208 bytes at ROM 0x23AD10. The Makefile binds the pool to D_80096250. All 128 relocations agreed in five link layouts. Both neighboring functions stayed unchanged.

Across 128 cases the MIPS replay covered every executable word and compared retail against compact, padded and linked code. It varied null returns and angle results. The 32-bit native harness checked the same calls and descriptor bytes at -O0, -O2 and -O3. Six deliberate changes failed as expected.

The production ELF matched the independent prediction. Two symbol entries changed order. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed fixed. SHA-256 `764c2bceb514706f57b5a52d5b581dd4470cd4723c3a6002ea9641700c4b5b27`. The sibling port contains generated references in recomp_scene. This change covers the N64 build only. No visual gameplay check was performed.
