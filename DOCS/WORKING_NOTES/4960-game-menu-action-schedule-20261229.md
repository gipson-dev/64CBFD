# Game menu action scheduling

[dispatchSelectedMenuAction](../../conker/src/game/generated_20AE20.c#L2312) selects the sequence before setting the menu state in the single-player branch. IDO schedules the table address and state store to match retail. The immutable sequence table is independent of the state byte. The function now needs 40 guards across 123 words.

## Verification

- Run `python3 scripts/verify-menu-action-dispatch.py` in the US build environment to check all guard rows, 48 relocations, the linked slot, and the direct and indirect caller windows.
- Private tests used the current menu and sequence tables checked against the linked data. They ran 5,120 cases each on raw, fitted, linked and retail code, visiting all 123 words in each. Tests included player masks, selector aliasing, signed sequences, 48 caller-window executions and 276 fault-prefix executions on retail and matched code.
- The 32-bit native harness used the current array declaration for player zero. O0, O2 and O3 passed 2,560 cases each. Ten negative controls were detected at O2.
- Sixteen GNU link rebases passed. Both compiler profiles preserved 58 neighboring bodies. The fitted object including its separately compiled settings function and all 1,474 other objects were unchanged. Independent and production ELF files agreed byte for byte.
- The recount found 5,919 matches with zero drift. The entire 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
