# Game finalizer and tracker scheduling

[finalizeActorCommands](../../conker/src/game/generated_61D10.c#L71)
(`func_15034860`) tests both signs explicitly in the second channel's reversal
path. IDO matches 352 of 405 words directly, leaving 53 guards, down from 61.
The frame remains 72 bytes and all 25 relocation sites match.

[updateTrackerMotionAndVisibility](../../conker/src/game/generated_1A5440.c#L299)
(`func_151787AC`) uses the same explicit -32768 sentinel comparison before
motion and again after the callbacks. The second read matters when a callback
switches from fixed coordinates to a live point. IDO matches 207 of 251 words,
leaving 44 guards, down from 57. The frame remains 200 bytes and the 15
relocation sites match after mapping the local constant pool.

## Verification

- `scripts/verify-actor-command-finalizer.py` passed 15,288 guest cases,
  385 selector and alias cases, and 200 parent calls. Each native profile
  (O0, O2, O3) passed 4,096 fixtures.
- `tools/tests/game_tracker_motion_schedule.py` passed 630 fixtures each
  for retail, raw IDO and padded code. The replay covers all words except
  unreachable word 225. Native tests ran four calls per profile including
  a target switch during visibility. Five O2 mutations were detected.
- Both private padded objects and the independently linked ELF matched the
  baseline. Production preserved 1,475 object hashes, ELF, map, binary and
  progress. These are build and fixture checks only.
- All 5,919 converted functions match without drift. The 845 guarded
  functions use 71,802 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
