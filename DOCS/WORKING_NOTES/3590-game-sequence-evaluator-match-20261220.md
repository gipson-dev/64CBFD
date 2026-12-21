# Sequence channel evaluator

## Interface and behavior

`void func_1501EC38(s32 group)` replaces the zero-return placeholder. Four direct calls at ROM offsets 0x46684, 0x4AEFC, 0x4B31C and 0x4B85C pass a group index and ignore the result. The frame driver's corrected declaration leaves its compiled object identical.

The evaluator skips inactive groups. For active groups it clears the ready flag, initializes each 17-float output record by type and samples up to 15 interleaved channels. The previous key selects linear or spline interpolation. The spline path duplicates the nearest endpoint when an outer sample is missing. Channel 10 supplies the path percentage. The evaluator updates heading and position through the existing helpers and marks the group ready. Type 4 also clears output +0x38 before keyed overrides.

## Matching

The C body follows the other definitions to preserve their literal pool offsets. Its -9999.0f constant at compact .rodata+0x34 binds to D_800969CC. The primary IDO profile emits 700 words with a 736-byte frame. The 86 ledger entries handle the literal binding, temporary register choices, reuse of an increment, and the spline return branch. Retail duplicates the shared channel increment in that branch's delay slot, skipping the original increment on that path. The test derives the adjustments from the compiler output and checks all affected branch displacements.

## Verification

Run `python3 -m unittest tools.tests.test_game_sequence_evaluator_1501ec38` on Linux with the US checkout built, Unicorn and 32-bit GCC. Across 256 synthetic cases, retail MIPS, unadjusted IDO and native C at -O0 and -O2 agree on output records, ready state and 4,165 simulated helper calls. Seed 6 detects a deliberately missing type 4 clear. Helpers are simulated and live gameplay remains untested.

The adjusted object and ELF match all 2,804 retail bytes at ROM 0x4C0E8, SHA-256 `444b6e14e38770708bbf8c30b558ebf02115b3daa99a84e05cf26d278afbe34d`. All 56 neighbors stayed unchanged. Independent prediction, isolated Make and production agree at ELF SHA-256 `449f0b175d54391f15348ee6d5a561ce998e9fe0f7fa08d544169912f1b99910`. The audit preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. Production reports 5,475 / 5,510 exact and zero address drift.
