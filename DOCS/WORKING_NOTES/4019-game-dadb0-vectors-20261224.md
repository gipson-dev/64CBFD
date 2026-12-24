# DADB0 vector scheduling and arithmetic - 2026-12-24

Retain the paired object. Run `python3 -B scripts/verify-dadb0-vectors.py` from the repository with Unicorn, the US build and the IDO 5.3 tools. Temporary compiles use relative paths under conker/build. No changes to the assembly, guard file or progress accounting.

The 96-byte assembly object equals the linked text at 150AD900 and the extracted image at DADB0. The verifier checks all three executable sections before comparing aligned calls against [the Game sites](3735-game-interior-calls.tsv) and [the Init additions](4018-assembly-interior-paths-20261224.md). The dot product has ten direct sites and length has eight. The guest cases invoke the two leaves directly.

## IDO results

Both profiles use the sqrtf intrinsic, register locals for the three length components and the R4300 multiply scheduling option. Body sizes exclude alignment. Word differences compare each symbol to its own retail body and include unmatched trailing instructions.

| Build | Aligned text | Dot bytes | Length bytes | Differing words by body | Peak stack use by body |
| --- | ---: | ---: | ---: | --- | --- |
| Retail | 96 | 48 | 44 | 0, 0 | 0, 0 |
| -O2 -g3 | 112 | 52 | 48 | 13, 12 | 0, 0 |
| -O1 | 96 | 48 | 48 | 11, 12 | 0, 16 |

At -O1 the second entry lands at the right address, but the length routine temporarily subtracts 16 from sp and restores it. Its final instruction occupies the retail alignment word. Checking only the final sp and total text size would miss both differences.

## Arithmetic checks

Each profile and retail passed 256 finite cases per function with exact single-precision result bits, restored sp and no memory writes. Inputs include cancellation, near-rounding cases, zero and reproducible random vectors. Reversing the sum order at -O1 changed 67 dot products and 25 lengths. Keep the original addition order in future probes. These checks do not cover all floating-point inputs, hardware timing or runtime caller execution.
