# Game route neighbor register reuse

[selectPreferredRouteNeighbor](../../conker/src/game/generated_B3020.c#L1589) selects the first preferred neighbor or falls back to the last eligible neighbor. After the cursor captures the original node, the scan can reuse the node pointer. Moving initialization past the bounds check and returning the saved result also changes IDO scheduling.

Compared with [Note 1549](1549-route-neighbor-preference-byte-match-20261018.md), 15 word positions now match directly and five need new guards. The 91-word function retains its eight-byte frame and both address pairs. It still counts as one guarded function. The README totals distinguish 845 guarded functions from 72,718 modifying and 2,851 check-only rows.

## Verification

- Run `python3 scripts/verify-route-neighbor-preference.py` from the repository root in the US build environment to check the raw compiler output, ledger, 4,688 symbolic paths, linked slot and seven calls with their delay slots.
- The raw, fitted and retail routines agreed in 7,826 guest cases, 112 caller windows and 593 fault trace prefixes. Dead register values can differ on faults. Native O0, O2 and UBSan each passed 71,786 cases and all seven negative controls were detected.
- Six compiler profiles preserved neighboring routines and literal pools. Sixteen rebased links passed. The production object matched the private build and the other 1,474 objects were unchanged.
- The independent link and production ELF agreed. All 5,919 converted functions matched with zero address drift. The full 67,108,864-byte US image retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
