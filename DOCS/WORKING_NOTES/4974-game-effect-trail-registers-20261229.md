# Game effect trail registers

The trail renderer `func_150DD640` now has the native name
`drawEffectTrail`. Its callback entry at ROM 0x22ED74 is unchanged.
See Notes 3526 and 3569 for the original stack-index investigation.

## Ring traversal

Testing the negative previous-index comparison explicitly against zero
preserves the ring wrap and changes IDO's register allocation. Starting at
word 162, t5 and t7 agree with retail and only t6, t8 and t9 need rotating.
The phase copy and shift at words 321 and 322 and the saved point slot at
476 and 483 still need adjustments. The 548-word routine now has 336
direct words, up from 256. Its 192-byte frame and 17 relocations remain
unchanged.

## Verification

Tools commit `878f1207` extends the schedule and checks every remaining
guard against the raw instructions and fitted object. Run
`python3 -B -m unittest -v tools.tests.test_game_trail_draw_150dd640`
under WSL with the US build.

- Both sets of 256 guest cases passed. Changing the valid inherited stack
  index affected the two expected alpha bytes in 90 cases. GNU C still
  selects the newest point and can differ from retail with another index.
  Neither replay establishes the index left by a live caller.
- The native O0 and O2 traces matched the default replay. Seam, axis and
  alpha mutations all changed the trace.
- The complete fitted object including 11 neighbors and the independently
  linked 3,208,096-byte ELF matched. Production retained all 1,475 object
  hashes, map, binary and progress.
- All 5,919 converted functions matched without drift. The 845 guarded
  functions use 72,294 modifying and 2,851 check-only rows. The complete
  67,108,864-byte US ROM verified against SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
