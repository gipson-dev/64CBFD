# Projectile range error - 2026-12-23

func_150ED298 now uses C in generated_11A680.c. Its sole known caller func_150ED748 stays in assembly. The three Game JALs at 0x150EE34C, 0x150EE728 and 0x150EEB60 pass an actor, pitch in degrees, target X/Y/Z and a range adjustment. There is no literal pointer in the US binary. The result in f0 feeds a correction in each caller window.

## Behavior

Without a joint table the routine uses the actor position and supplied pitch. Otherwise it transforms the forward unit vector with the fixed matrix at joint offset 0xC0, subtracts the translation, and derives pitch from vertical and horizontal components. Pitch above 180 degrees wraps by 360. Horizontal distance minus the adjustment has a 100-unit floor.

The seven retail floats at 0x800A1590 through 0x800A15A8 include the two 148.25 speed factors. The vertical acceleration is -2.5. The positive-discriminant path retains the later positive crossing and subtracts horizontal travel from the adjusted distance. No positive crossing leaves 5000. A nonpositive discriminant selects an angle correction scaled by 1000.

## Match and verification

The 184-byte frame and all 20 relocations agree. IDO emits 182 words with 115 identical at the same offsets before padding. The 29 checked rows use v1 for the joint pointer, move the private angle slot to SP+0x30, restore the vertical speed and discriminant spills, and account for the likely branch delay slot and flight-time registers. Two reloads bring the slot to 184 words. No helper or constant relocation changes.

Run python3 -B scripts/verify-150ed298-range.py --controls from the repo root with the US inputs, IDO, MIPS binutils, tools and Unicorn. The verifier enters the three actual JAL and delay-slot pairs with controlled arguments. Retail and unpatched C passed 864 cases using the original matrix, trigonometry, square root and angle helpers. Checks cover helper inputs and results, exact return bits, restored SP, argument slots, actor, matrix and stack canaries. Mutations of root selection, range floor, fallback scale and matrix offset diverged in 120, 192, 344 and 480 cases respectively. A separate private 32-bit harness replayed recorded helper results for 864 cases each at -O0, -O2 and -O3. All four controls failed at -O2. Full caller execution and gameplay remain untested.

Targeted Make recompiled one owner and preserved all 1,475 objects, ELF, map, binaries and 189,088 protected bytes. Only the language field changed in the progress files. All 5,891 converted functions matched, including 5,218 Game. There are 95,752 guard rows and 4,104 converted functions without rows. All 541 original slots verified. 160 remain in assembly (119,704 bytes), including 25 frames for further review. Independent US ROM reproduction passed at 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The next Make dry run was current. The sibling port was left untouched.
