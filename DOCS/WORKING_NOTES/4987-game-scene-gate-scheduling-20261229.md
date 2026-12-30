# Game scene gate scheduling

[initializeRequestedScene](../../conker/src/game_34F20.c#L44)
(`func_15007B3C`) still calls func_151E81EC only for scene 29.
The explicit test lets IDO match 399 of 426 words directly and
preserves the 56-byte frame. The raw relocation map still has 232
sites. See [Note 4322](4322-game-scene-selection-guards-20261226.md)
for the saved selection reload.

## Verification

Run `python3 scripts/verify-game-scene-selection.py` with the US build.
The verifier resolves all 45 jump table entries from the compiler object
and compares them with the retail table.

- Retail and unpatched compiler output passed all 132 combinations
  of 66 scenes and two save states. Both followed identical helper
  call order. The saved selection window passed 1,024 guest cases.
- Native O0, O2 and O3 checked the scene gate for 66 scenes and the
  saved selection window for 65,792 inputs per profile. A changed
  scene number and an incorrect saved selection were detected. These
  tests cover the two extracted windows with modeled callbacks.
- The padded object including five neighboring functions and independent
  ELF matched the baseline. Production preserved 1,475 object hashes,
  ELF, map, binary and progress.
- All 5,919 converted functions match without drift. The 845 guarded
  functions use 71,866 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
