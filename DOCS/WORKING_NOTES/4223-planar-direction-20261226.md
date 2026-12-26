# Planar direction normalization

Game `normalizePlanarDirection` (`func_1510F820`) now emits all 43 words and three relocations directly. Reusing the local zero for the comparison and second fallback component restores the retail operand order for `c.eq.s` at offset 0x64. This removes the final guard described in [Note 1731](1731-planar-direction-and-low-bit-accessor-match-20261025.md).

The seven-argument interface is unchanged. The helper provides two components. The routine stores both raw outputs before reading the scale and chooses the first axis when the scaled length is zero. The fifth argument remains unused. The duplicate divide at word 34 remains in the compiled slot.

## Verification

- `scripts/verify-planar-direction.py` compares the current raw IDO object with production and independently binds the raw object against the linked symbols. Retail, linked and independently bound code agree. The existing execution fixtures covered 3,570 cases across 14 alias layouts, 36 triangle cases with the original helper, 40 cases across all five original caller windows and 134 fault-prefix pairs. These cover local call paths. Whole callers and gameplay were not tested end to end.
- Each SDK32 profile (-O0, -O2, -O3) passed 1,296 component cases, a null unused-output case, 128 adjacent accessor checks and nine negative controls. The native harness supplies the helper's components.
- Production retained all 1,475 object hashes, the ELF, map, binary and progress rows. All 5,919 linked C functions match. The inventory retains 132 assembly slots. The independently reproduced 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Direct matches total 4,574 of 5,919 (77.28%). Game has 3,974 of 5,246 (75.75%). The 1,345 remaining guarded functions use 93,633 rows.
