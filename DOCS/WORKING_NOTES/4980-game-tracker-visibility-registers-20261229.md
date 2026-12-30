# Game tracker visibility registers

The native name for `func_151787AC` is `updateTrackerMotionAndVisibility`.
The tracker moves toward a fixed or pointer-based target, checks each
active view, updates positional sound and adjusts size based on distance.

The explicit nonzero comparison on the inclusive view loop keeps the
same condition and changes IDO's temporary register allocation. The
251-word routine retains the 200-byte frame and all 15 relocation
sites after binding the float pool to `D_800A71E4`. The number of
modifying guards falls from 76 to 57.

## Verification

Run `python3 -B -m tools.tests.game_tracker_motion_schedule SOURCE COMPACT PADDED`
with generated_1A5440.c, its IDO object and the padded object.
Run `python3 -B -m unittest tools.tests.test_game_tracker_motion` for
the retail dispatch pointer and native regression tests.

- Each of the retail, raw and padded streams passed 630 cases.
  All 250 reachable instructions executed. Word 225 is a duplicate
  load after an unconditional transfer. View and audio calls use
  controlled hooks. No gameplay or hardware test was run.
- A three-call native sequence passed at O0, O2 and O3. The four
  negative controls detected changes to distance, movement, sound
  ID and lift.
- The padded owner including ten neighbors and the independently
  linked ELF matched the baseline. Production preserved all 1,475
  object hashes, map, binary, ELF and progress.
- All 5,919 converted routines match without drift. The 845 guarded
  functions use 72,018 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
