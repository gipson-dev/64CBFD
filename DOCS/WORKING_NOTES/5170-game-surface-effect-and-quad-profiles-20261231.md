# Game surface effect and animated quad - 2026-12-31

Both C bodies stay unchanged. Make selects one function from each
secondary compilation and keeps the surrounding functions intact.

| Native name | Retail function | IDO option | Primary to selected words | Frame bytes | Relocation sites | Old to new guards |
| --- | --- | --- | --- | --- | --- | --- |
| createSurfaceLaunchEffect | func_151BE850 | -Wo,-rege,5 | 181 to 180 | 200 | 14 | 134 to 121 |
| placeAnimatedQuad | func_15171D4C | -Wo,-no_const_in_reg | 109 to 110 | 48 | 7 | 68 to 59 |

The constructor no longer needs an omission and the quad no longer
needs an insertion. Both still require replacements, including delay
scheduling. Tools commit 1ed249a3 checks each expected and replacement
word and relocation before binding, then compares linked differences
with the ledger. All ten paired schedule, chain and angular tests passed.

## Execution checks

- Constructor, generated_1E73B0.c line 1987. Each of the selected,
  fitted and retail streams covered all 180 words over 1,232 cases.
  Raw comparisons cover public results and floating-point packets.
  Interrupted private state can differ. Fitted and retail checks include
  400 full caller cases at 0x15013D38, 64 caller windows, 383 cut pairs
  and 320 sparse pairs. The isolated native harness used the archived
  declarations for memcpy after verifying the live body was identical.
  It passed 2,224 cases each at -O0, -O2, -O3 and -O2 with LTO.
  Eight mutations and a wrong result type were rejected.
- Quad, generated_19F150.c line 48. Selected, fitted, linked and retail
  streams covered all 110 words in 1,234 cases each. Retail, fitted and
  linked checks included 256 caller window executions and 321 interrupted
  accesses. The verified matching body passed 1,095 native cases each
  at -O0, -O2 and -O3, with seven negative controls.

## Production verification

Both private owner objects matched. The production rebuild preserved all
1,475 object hashes, ELF, map, binary and progress CSV. The final dry run
was identical. All 5,919 linked functions match with zero drift.
The 69,641 rows comprise 66,937 modifying and 2,704 check-only rows.
Debugger remains guard-free. Assembly inventory, native names and
Debugger floating-point checks passed. Existing recipe and compiler
warnings remain. No hardware or gameplay run was performed.

The 67,108,864-byte US ROM passed verification with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
