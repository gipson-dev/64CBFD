# Direct IDO matches for packed points and screen projection - 2026-12-24

Removed twelve expected-word guards from generated_C1D70. Both functions already counted as linked exact. No conversion totals changed.

| Function | IDO words | Relocations | Guards removed |
| --- | ---: | ---: | ---: |
| func_150948C0 | 55 | 4 | 2 |
| func_1509563C | 73 | 11 | 10 |

A counted loop over sixteen slots restores the matrix address initialization before the loop counter reset. Empty slots keep their previous outputs. The projection routine reads both transformed coordinates, scales both and then applies translation before either store. This preserves the output order when X and Y share a pointer. The near and far limits remain exclusive. The guard requirements in Notes 1432 and 1441 are superseded for these two functions.

## Verification

- Run `python3 -B scripts/verify-transform-callers.py` with the WSL toolchain and Unicorn. The four-function suite now verifies 230 raw words, 28 relocations and 383 guest cases per image. The new cases cover all 256 range bytes and 28 projections using two views, separate or shared output addresses, and seven W values. The tests execute the original matrix paths.
- A separate native harness with fixture transforms passed 300 cases at each of GCC -O0, -O2 and -O3 with undefined-behavior traps.
- The privately padded object matched the previous production object. Focused Make rebuilt the owner and relinked. All 1,475 object hashes, map, progress CSV, extracted image and ELF stayed identical. The 541-slot inventory passed and all 5,919 C slots matched the linked ELF.
- Independent US reproduction passed for 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. These changes affect only N64 compiler output before padding.
