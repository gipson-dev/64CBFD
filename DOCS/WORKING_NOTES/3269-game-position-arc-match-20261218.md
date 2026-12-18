# 3269 - Position-only arc update

## Callback behavior

At 0x151B3290, `func_151B3184` selects the callback using the signed byte at 0x34. Slot 2 at 0x8008FB00 selects `s32 func_151B3FDC(u8 *actor)` in generated_1E0560.c, ROM [0x1E148C, 0x1E1754).

The routine returns 1 when both horizontal deltas are within 0.0001. Below the squared-radius threshold it delegates to func_151B3A7C and forwards its full return value. At equality or above, it places ten points at twenty-degree intervals. It leaves the velocities and flags intact. Slot 3 handles velocity integration separately.

## Matching and verification

IDO produced a 280-byte frame and 178 words. 132 words match directly. The 46 guards reorder the delta-Y reload, branch and midpoint calculations, adjust two private stack locations, and move the pointer advance and angle load within the loop. Four rows carry relocation fields. No instruction was inserted or removed.

The constant pool now starts at D_800AA3B0. Two low-address addends in func_151B42A4 shifted by eight bytes. Both compact and padded comparisons confirmed identical resolved instructions in all 16 neighbors. All seven relocation sites agreed in five link layouts.

The MIPS replay covered every instruction across 128 cases, including translated endpoints, threshold equality and full-width fallback values. The native 32-bit tests used the same controlled helper results and compared all positions and velocities at -O0, -O2 and -O3. Six mutations were rejected.

The predicted ELF matched production, including two reordered symbol entries. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. SHA-256 `b5353eea4b5a7e5d8ced41e54982b51e4f2e08b3da27fbf840a1ce09c680b6dd`. The sibling port has generated references in recomp_scene. This change covers the N64 build only. No visual gameplay check was performed.
