# Game inline icon color registers

The text and inline icon renderer at `func_150417AC` now has the native
name `drawTextAndInlineIcons`. See Note 3610 for its calling convention,
control codes and initial stack assumptions.

## Color comparison

Testing the first color comparison explicitly against zero preserves
short-circuit evaluation of the remaining channels. From word 127 onward
the only changes are a rotation of t6 through t9. The compiler retains
the 440-byte frame, six calls and all 168 compact relocation sites.

Tools commit `f8d947f3` maps the new allocation back to the original
pinned compiler input before deriving the schedule. This recovered the
original payload byte for byte, including both floating-point control
register transfers. Modified code and relocation inputs were rejected.

Of 1,098 words, 301 match without a guard, up from 279. The replay
reports 309 matching words after address binding. The ledger also checks
relocations, so eight of those 309 words still need guards.

## Verification

- Run `python3 -B -m tools.experiments.game_text_150417ac_object conker/src/game/generated_6E770.c --scheduled`
  for the object, layout, ledger and guest checks. The guest replay
  passed 2,083 cases with controlled drawing callbacks and 116 pool bytes.
- Run `python3 -B -m tools.experiments.game_text_150417ac_native conker/src/game/generated_6E770.c`
  for native O0 and O2. Both matched 17,301,160 bytes across 2,083
  cases. The text queue regression also passed. The initial repeat
  marker uses a cleared stack. No live visual test was run.
- The padded object including seven neighbors and the independently
  linked 3,208,096-byte ELF matched the baseline. Production preserved
  all 1,475 object hashes, map, binary and progress.
- All 5,919 converted functions matched without drift. The 845 guarded
  functions use 72,059 modifying and 2,851 check-only rows. The complete
  67,108,864-byte US ROM verified against SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
