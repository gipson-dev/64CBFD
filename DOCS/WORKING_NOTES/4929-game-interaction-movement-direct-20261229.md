# Game interaction movement direct

[selectInteractionMovementClip](../../conker/src/game/translation_units/interaction_movement.c#L36) (func_15064B94) now matches all 946 words directly. This completes the work from [Note 4914](4914-game-interaction-movement-20261229.md). The function selects the clip, playback rate and blend for the active interaction. The signature and the caller at 0x1504C2E0 are unchanged.

## Compiler recovery

A separate translation unit lets IDO emit six contiguous factors at D_80099868 through D_8009987C without using the neighboring dispatch tables. Native builds still read the named variables. Calculating the rate before the blend in three paths restores the register assignments and instruction order. Make checks pool contents, all six relocation pairs and the function extent. Eighteen private mutations of the factors and addends were rejected.

Run python3 -B scripts/verify-interaction-movement.py after the US build to compare the raw recompile and fitted object against the ROM, verify the caller and running branch, and reject any guard for this function.

## Verification

- Compared retail and compiler code through the caller in 1,060 cases exercising all six factors. Native O0, O2 and O3 passed 720 cases each. Helpers were modeled. These focused checks do not claim hardware or gameplay coverage.
- The 56-byte frame, 114 relocation sites and all 18 fitted neighbors are preserved. The default IDO warning for func_15065A5C is unchanged. Make selects its separate -Olimit 5000 object.
- Only generated_90840.c.o changed among 1,475 production objects. Three symbol order swaps predict the 64 differing ELF bytes exactly. Binary, map and progress CSV are unchanged.
- All 5,919 converted functions match. The 67,108,864-byte US ROM has SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The ledger contains 75,865 rows, including 73,014 modifying rows and 2,851 checks.
- Evidence is under conker/build/asm-4929-private. The N64 compilation change needs no host-port changes.
