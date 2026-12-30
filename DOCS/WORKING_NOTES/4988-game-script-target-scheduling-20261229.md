# Game script target scheduling

[selectScriptTargetAndUpdateSlotThree](../../conker/src/game/generated_E3C90.c#L15)
(`func_150B67E0`) is callback 7 at table base 0x80089670. Making the
three-probe loop condition explicit recovers IDO's later register allocation.
The raw 48-byte frame and 40 relocation sites remain. IDO matches 239 of
246 words directly. Two padding words finish the slot.

Five guards select temporaries for the global target. The last two replace
the less-than test and branch with a comparison against three. The counter
starts at zero and advances exactly once per iteration, so both exit after
three probes even when the fallback call short-circuits.

## Verification

- Run `python3 scripts/verify-game-script-target.py` with the built US tree.
  The unpatched and retail windows from word 94 through 129 agreed on helper
  calls and arguments for four targets and 64 response masks. Native O0,
  O2 and O3 each passed 128 cases and detected a two-iteration mutation.
  These checks model helpers and cover the changed window only.
- `python3 -m unittest tools.tests.test_game_script_target_selection`
  checks the linked callback, defaults, complete retail slot and guards.
  The native SDK32 owner exports the descriptive alias at O2.
- The private padded object and independent ELF matched the baseline.
  Production preserved all 1,475 object hashes, ELF, map, binary and progress.
- All 5,919 converted functions match without drift. The 845 guarded
  functions use 71,846 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
