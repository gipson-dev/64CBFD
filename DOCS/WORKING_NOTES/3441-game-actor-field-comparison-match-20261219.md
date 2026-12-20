# Note 3441 - Actor field comparison

## Behavior and caller

func_1507900C and func_1507903C query actor zero. func_15079090 and func_150790C4 use D_800C3E78. Script bytes select one of 19 fields, a comparison and an unsigned threshold. The angle case folds the difference into the range 0 through 128. Unsupported comparison codes return false. Retail leaves the operand unset for field selectors above 18. Portable builds keep the zero fallback.

## Match and checks

The definition follows the other functions in game_A28B0.c to preserve the earlier nine-entry switch table. Two relocation guards bind the 19 destinations to jtbl_8009A14C_game. After binding, 359 of 363 words match directly. Four guards reorder independent instructions at word indices 130/132 and 321/323. The full slot at ROM 0xA5F10 through 0xA64BB matches. All 210 neighboring functions retained their code and relocations.

Retail, table-bound and guarded MIPS each passed 4,256 cases spanning all fields, six comparisons and an invalid comparison. Axis-aligned inputs exercised the retail angle helper. Native GCC at -O0, -O2 and -O2 with UBSan used a modeled axis helper and also checked 224 unsupported-field cases. Tools commit b0e7c0be adds a linked regression. All 55 tests passed. Off-axis behavior and live gameplay were not exercised.

The independent comparison accounted for two reordered symbol records. Predicted, isolated Make and production ELF SHA-256 is `d0567d89df768f788f11ee80a11d01b07146ea678a0f4bd8ac30d26c54211726`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

Total 5,393 / 5,513 (97.82%). Game 4,720 / 4,840 (97.52%). All 120 remaining differences are in Game.
