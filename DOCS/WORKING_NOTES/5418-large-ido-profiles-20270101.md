# Compiler replay across fixed-size guard groups

At 317c6ede0, run `python3 -B scripts/screen-ido-passes.py --all-fixed -j 7`
from the checkout under WSL. The [profile table](5418-large-ido-profiles-20270101.csv)
extends [Note 5416](5416-ido-pass-screen-20270101.md) with 276 functions
having more than 16 guard rows. The script also handles the MIPS III
matrix owners and the OS initialization source. The default remains
a smaller screen of functions with at most 12 rows.

All 474 groups without insertions or omissions passed their control checks.
The other 274 groups require a length-aware comparison. Across 29,814
alternate runs, 78 improved the score on 15 functions, 10,427 tied and
19,309 worsened. No complete match emerged. Scores count instruction or
relocation differences, so unchanged checks do not add to the score.
The option column records the first improving minimum in screen order.
Processor overrides are diagnostic only.

## Review before adoption

- func_1516C934 with -nosymregs removes two guards. Only this routine
  changed among the eleven primary definitions. The two origin subtractions
  at +0x74 and +0x78 match directly. The private fitted object, all
  144 window cases and the SDK32 fixture passed. Reordering initializers
  across 896 variants yielded no further improvement.
- func_151CFA4C scored 79 instead of 136 with -do_opt_saved_regs. It
  moved the saved registers within the frame and disturbed 54 previously
  matching sites. Preserve the existing private stack access evidence
  while investigating source alternatives.
- func_10003ACC with -moremotion shortened the clear from 64 to 61 words
  and changed the neighboring video initializer. Do not adopt this result.
- func_10009BE4 scored 18 instead of 26 under the R4600 diagnostic.
  A further 1,440 source variants using the production target did not
  improve the control. Keep the production CPU settings.
- func_1511B7D4 with -noxbb scored 89 instead of 97. Check the inherited
  stack slots on the skipped initialization path before adoption.

No production code or ledger changes are included in this screen.
