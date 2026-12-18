# 3254 - Lens corner constructor

Recovered `func_151CAD28` in `generated_1F4650.c`. The dispatcher `func_151C9BA0` calls it at 0x151C9C88 and 0x151C9C9C with the alternate callback disabled. Each successful corner allocation receives 88 bytes at offset 0x70. The four orientations use flag values 6, 4, 0 and 2 under mask 6. Allocation failures leave subsequent attempts independent.

When `D_800BE616` is clear, the extra record carries the owner, center, tile pointer, column and row offset for `func_151CB110`. The 24 by 24 tile starts at record offset 0x30. Column and row subtract 12 before truncation. Only the row is multiplied by the framebuffer stride.

## Verification

- All 250 words match directly after binding 18 relocations. No guards were added. The 256-byte frame, 45 neighboring slots and existing lens callback match. The full assembly processor recipe retains 17 assembly routines. Five pairs of links agreed.
- The dispatcher and three helper bodies match retail. Across 128 modeled cases, all 250 words ran. Half the cases exercise the two retail call sites. The other half use a synthetic nonzero alternate argument. Tests compare initialized fields and copy arguments, leaving unspecified payload bytes outside the comparison.
- The native 32-bit harness passed at -O0, -O2 and -O3 and rejected six mutations. Mirror and production builds agreed with the independent prediction across 1,455 objects. The image retained 5,947 other slots and 189,088 protected bytes with no symbol reordering. Production ELF SHA-256 is `6e058cd31223d627c085de678bbe21e3d40e1a724d42dc4504d8617715456c68`.
- The sibling recompilation configuration already lists this function. No PC port changes, gameplay tests or hardware tests were made.

The recount gives 5,218 / 5,527 overall (94.41%) and 4,545 / 4,854 Game (93.63%). Another 33 matches reach 5,251.
