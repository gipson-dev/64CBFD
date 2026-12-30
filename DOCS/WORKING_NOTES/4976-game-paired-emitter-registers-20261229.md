# Game paired emitter registers

The paired effect function at `func_150FB8C0` now has the native name
`emitPairedActorEffect`. The caller at 0x150FC6FC in `func_150FC614`
still submits the actor, side, age, mode, slot and context. See Note 3760
for the original callback and projection behavior.

## Side bounds and schedule

The unsigned side cannot be negative. IDO nevertheless emits the retail
negative branch after a byte load. Testing that comparison explicitly
against zero preserves the branch and improves register allocation.
The upper bound still rejects side values of two or more.

Direct words increased from 347 to 402 of 682. The frame is still 456
bytes and all 73 relocation bindings are unchanged. After moving the
independent aim reload from word 216 into the branch delay slot and
advancing the final projection store, 250 register differences remain.
The ledger needs 280 rows before that scheduling adjustment.

## Verification

- Tools commit `b77946b7` checks a fresh compiler payload against the
  guard offsets and expected words. The schedule test verifies the raw
  digest, bindings, independent reload and live register pairs across
  paths. Run `python3 -B -m unittest tools.tests.test_game_paired_emitter_150fb8c0`.
- A private run compared raw and retail helper traces in 2,048 MIPS
  cases, reaching 25 call sites. Actor lookup, transforms, cross product,
  random draws and submissions were controlled. This does not test live
  rendering. The extracted native 32-bit objects were byte-identical
  before and after at O0, O2 and O3. No fresh native gameplay run was made.
- The fitted owner including eight neighbors and the independently
  linked 3,208,096-byte ELF matched the baseline. Production preserved
  all 1,475 object hashes, map, binary and progress.
- All 5,919 converted functions matched without drift. The 845 guarded
  functions use 72,178 modifying and 2,851 check-only rows. The complete
  67,108,864-byte US ROM verified against SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
