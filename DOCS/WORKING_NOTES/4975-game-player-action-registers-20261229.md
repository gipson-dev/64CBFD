# Game player action registers

The player action selector at `func_150642AC` now has the native name
`selectPlayerAction`. Its caller at 0x1506075C and all 12 action switch
destinations are unchanged. See Note 3315 for the original recovery.

## Compiler schedule

An explicit boolean test on the threshold of 100 for the other actor's
field at 0x2E4 makes IDO hold the comparison result in t1. The pointer
check still short-circuits before the bone read. The temporary rotation
previously needed from word 70 onward now ends before word 161.
Words 161, 167 and 168 need t1 changed back to at. The updated schedule
derives all 445 words. The frame is still 112 bytes.

Direct matches rose from 286 to 347. The two pool references at offsets
0x80 and 0x88 are bound to jtbl_800997A0 by the padder. Counting them as
word guards would overstate the remaining 98 rows by two.

## Verification

- Run `python3 scripts/verify-player-action-selector.py` under WSL with
  the US build to check the raw owner, 40 relocations, ledger, fitted
  slot, caller and compiler switch offsets against the linked and retail
  tables.
- The guest replay agreed in 4,096 cases and visited 444 of 445 retail
  words. Word 358 was not reached. Native O0 and O2 matched the same
  671,744 bytes of observations. The installed regression runs O2 via
  `python3 -B -m unittest tools.tests.test_game_player_action_selector`.
- The four compilation steps and padding preserved the complete owner
  including 18 neighbors. The independent 3,208,096-byte ELF was
  identical. Production retained all 1,475 object hashes, map, binary
  and progress.
- All 5,919 converted functions matched without drift. The 845 guarded
  functions use 72,233 modifying and 2,851 check-only rows. The complete
  67,108,864-byte US ROM verified against SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

These replay checks do not establish live gameplay or hardware behavior.
