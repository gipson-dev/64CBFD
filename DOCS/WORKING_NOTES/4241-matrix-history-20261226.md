# Matrix history callback

The dispatcher at `15188C00` uses slot 1 of `D_8008D580` to call `updateDescriptorMatrixHistory` (`func_15188F84`). The callback keeps the original node pointer ABI. When the descriptor is missing it clears the filled count. Otherwise it shifts the other page's history and appends the live matrix. A depth of zero skips all copies.

The register-qualified argument and depth snapshot, local entry pointer, descriptor comparison order and explicit 64-byte offsets restore the retail register allocation and operand order. All 101 words, the 48-byte frame and 15 relocation sites match directly. This removes 18 substitutions and 83 identity checks from the [original guarded implementation](2668-game-descriptor-matrix-history-byte-match-20261124.md).

## Verification

- `python3 -B scripts/verify-matrix-history.py` compares fresh compiler output to the production object and binds the code against the ELF and retail bytes. The guest oracle passed 392 cases, 24 connected copy cases including overlapping ranges and four original callback windows. Its historical installation flag refers to the older guarded source hash.
- The native 32-bit harness exercised both banks and every depth for three hits and one miss at -O0, -O2 and -O3. All 6,144 runs passed. Four mutations exposed errors in clearing, source selection, copy length and count updates.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,992 of 5,246 direct matches (76.10%). Overall, 4,594 of 5,919 match directly (77.61%). The remaining 1,325 guarded functions use 93,142 rows.
