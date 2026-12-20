# Note 3435 - Multiplayer roster

## Behavior and reachability

The menu dispatcher func_151DE8F0 calls func_151E0B70 at ROM 0x20C594 and branches to its epilogue. This call uses no arguments or result. The dispatcher itself remains unfinished.

When the fade reaches full opacity, Start toggles additional players in controller order. Page 7 admits only a second player. Each join or departure shifts character IDs with the controller slots. Negative chapter keys select default characters and the base availability mask. The menu merges unlock flags, skips unavailable characters across the 22 choices, updates previews, and clears all four preview pointers on fade completion. The alternate CBFD-Recompiled source helped identify the loops. Retail stores individual bytes in both the roster and the player index table.

## Verification

All 425 instructions at ROM 0x20E020 through 0x20E6C3 match directly from C with the original 88-byte frame. Reading the chapter key directly preserved the register allocation for the unlock masks. No new guards were needed. The preview union exposes four indexed pointers and retains the named fields used by the existing reset code. A plain array changed the output of func_151E81EC and was rejected. The final object preserves all other text and relocations.

Tools commit a79f6e1a adds 2,048 linked MIPS cases covering fades, controller limits, joins and departures, character masks, input priority and preview cleanup. Native 32-bit GCC -O0 and -O2 each passed the same number of roster, menu state and call count comparisons. All 49 regression tests passed. Simulated helper calls do not establish actual controller hardware behavior, rendering or audio.

Predicted, isolated Make and production ELF SHA-256 is `262f248816a9e325264c78179dfe5c3706713ce20b3a323ce852c80ba02bc6ef`. No symbols moved. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,387 / 5,513 (97.71%). Game 4,714 / 4,840 (97.40%). All 126 remaining differences are in Game.
