# 3078. Affine matrix inverse in `func_150499A0`

2026-12-15 · Game · `generated_76E50.c` · N439

The recovered routine matches all 166 instructions directly from C. IDO emits a 48-byte frame with no relocation sites. The function symbol spans 664 bytes and the two zero alignment words bring the retail slot to 672 bytes, ROM `[0x76E50, 0x770F0)`. The build profile and 57,340 guard rows are unchanged.

## Interface and arithmetic

At `0x1503E490`, `func_1503E3C4` passes a matrix from the actor’s table at offset `0x1D4` and a separate output buffer at `sp + 0x54`. The caller already declares the function as returning void and taking two 4×4 float matrices. Its 141-word slot remains byte-exact.

1. Evaluate the six determinant terms of the upper-left 3×3 matrix in retail order. Reversing the first product’s operand order changed IDO’s register allocation, so the first term keeps its explicit grouping.
2. Multiply the cofactors by the reciprocal determinant and store the inverse linear transform column by column.
3. Multiply the translation row by the inverse linear transform and negate the result. Complete the last column with three zeros and one.

Retail does not test for a zero determinant. The tests confirm the zero divisor reaches the bounded instruction interpreter. They make no claim about hardware floating-point exceptions. The normal caller provides distinct buffers. In-place tests check agreement with the original load and store order without assuming that the result is a mathematical inverse for overlapping buffers.

## Evidence

- This file contains one function. Both padding paths yielded identical objects. The original assembly and both padded objects reproduced the entire slot in 15 GNU links at five placements.
- The focused suite passed 51 tests on each of the completed private and installed builds. The affine tests multiply 128 finite nonsingular matrices by their inverses in both orders. The native 32-bit fixture compares 256 separate-buffer and in-place calls against retail MIPS, including untouched input and output boundaries.
- Four instruction changes were detected. Three missing-input cases verified the sequence of writes before each guest fault. Both project-tools checks passed, and 11,348 unchanged helpers and fixtures were checked by hash. Unchanged broad suites were not rerun.
- Production Make compiled only the selected file. All 1,454 other linked objects, 5,947 other named functions and 189,088 protected bytes across 720 owners stayed fixed.
- The independent reference link, full-image prediction and installed ELF agree with no exclusions. Of 533 changed bytes, 531 belong to the function and 2 to its symbol size. The image did not grow. All eight deliberate image mutations, including a change in the final padding word, failed verification.

## Checkpoint

The production recount gives **5,040 / 5,527 (91.19%)** overall and **4,367 / 4,854 (89.97%)** in Game. Init remains at 492 / 492 and Debugger at 181 / 181. There are 487 differences and zero address drift. The 95% threshold is 5,251 matches, leaving 211.

| Evidence | SHA-256 |
| --- | --- |
| Production ELF | `836673a372d717f3dc65aa88bd81f960701221ad4d2e8e2b385729644ed306aa` |
| Private verification archive | `b4ccb5313f39f0a59c25471e8f191387af85be895fb35a58adaa44db0c6e1b61` |

The sampled PC-port generated source has empty bodies for the target and caller. Active host build provenance remains unverified. No host files, Release artifacts or saves changed.

Next inspect the 188-word slot for `func_15165C80` and the two calls in `func_15183D28`. This candidate has no matching credit yet.
