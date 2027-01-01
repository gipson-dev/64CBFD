# IDO pass replay

At d3cbc1cc7 the [screen](../../scripts/screen-ido-passes.py) checked
196 fixed-size guard groups. The [scores](5416-ido-pass-screen-20270101.csv)
count differing word or relocation sites. Six of 12,332 alternate runs
improved on the control, 4,802 tied it and 7,524 scored worse.

All six improvements were in func_150C5568. Using -nosymregs alone
reduced 14 differences to three. Only the operand order of three
floating-point comparisons remained. A standalone Make trial with
-Wab,-nosymregs on a separate paired object reproduced this result and
the unchanged fitted object. A further 725 source variants retained
at least three differences. No production edit is credited here.

The five adjacent swaps in [Note 5415](5415-final-guards-20270101.md)
resisted the pass settings. Ground style reload and pickup flag trials
also retained both differences. The EEPROM settings writer with a
header-based cursor emitted the requested displacement but reused the
header address later and changed the surrounding code.

## Reproduction

In WSL run `python3 -B scripts/screen-ido-passes.py -j 7` for the 165
fixed-size groups with at most 12 rows at this commit. Supply explicit
function names to select other groups. The remaining 31 were the control
functions in [Note 5364](5364-compiler-profile-screen-20270101.csv)
still above 12 rows. The script uses that report for source and profile
selection, plus the primary game_83300 profile for func_1505DADC.

The capture uses a temporary copy of IDO. Separate driver invocations
must agree on file-backed section contents except .mdebug, which records
the command path and invocation time. Replaying the original pass options
from captured inputs must reproduce every byte of the captured object.
Blank cells for the codec routine reflect its Make profile skipping uopt.

Scores compare unpadded direct C compiles with the control plus its ledger
edits. The screen does not run assembly preprocessing, fit objects or
simulate the target CPU. Processor switches are diagnostic only. Each
candidate still needs the actual owner recipe, caller checks and linked
image verification.
