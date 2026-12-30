# Game results replay loop

The multiplayer results menu at `func_151E43DC` now has the native alias
`updateMultiplayerResultsMenu`. Its caller at 0x151E229C still submits
the same call. See Note 3437 for the original recovery.

## Compiler behavior

Testing the signed destination comparison explicitly against zero makes
IDO materialize the comparison result. The character and team arrays
still move together from index 2n to n until the destination reaches
16 minus n. Prefixes of eight or more skip the copy.

The new code matches 428 of 511 words directly, up from 405. The loop
starts one word earlier in the raw code, so the guards now cover shifted
branch targets and address setup. Four previously direct sites require
guards and 27 old sites no longer do. All words from index 458 through
the return match directly. The frame remains 96 bytes with 184 relocation
sites. There are no word insertions or omissions.

## Verification

- Run `python3 scripts/verify-multiplayer-results-menu.py` in a US build
  under WSL to check the guard ledger against compiler output, the caller,
  replay branches, delay slot, fitted object and linked retail slot.
- The Unicorn fixture in `tools/tests/test_game_match_results.py` ran
  85 cases each on retail and on the separately bound raw instructions.
  It covers prefixes 0 through 16, axis crossings, held input and timeout.
  Drawing, sound and controller helpers were stubbed.
- The extracted roster block passed 4,352 cases per 32-bit GCC profile
  at O0, O2 and O3. An inclusive-limit mutation failed. This native check
  covers only the copy block.
- The complete fitted object, including 59 neighbors, and independently
  linked 3,208,096-byte ELF were unchanged. Production retained all
  1,475 object hashes, the map, binary and progress.
- All 5,919 converted functions match with zero drift. The 845 guarded
  functions use 72,585 modifying and 2,851 check-only rows. The full
  67,108,864-byte US ROM verified against SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

No multiplayer gameplay or hardware testing was performed.
