# Animation launch scheduling - 2026-12-31

[launchAnimationEffect](../../conker/src/game_981E0.c#L979)
(func_1506CE6C) emits 215 of 287 words directly, up from 171.
Command 15 reuses the angle temporary for the scaled pitch before
adding seven degrees. An IDO-only label separates the joint angle
calls from their conversions. No additional compiler profile is needed.

The frame remains 160 bytes with 34 relocation sites. The comparison
removed 52 previous guard positions and added eight, leaving 72.
For example, the joint matrix still uses SP+0x58 instead of SP+0x3C.
The action flag uses SP+0x5C instead of SP+0x58. The raw switch is
still at .rodata + 0xBC. The [launch verifier](../../scripts/verify-animation-launch.py)
checks the schedule, stack slots, angle constant references, every ledger
row, 18 switch destinations and both entry paths.

## Verification

- The private build changed only the launch function among 326 raw
  function entries. The literal pool and complete fitted object matched.
  Independent GNU links confirmed all 287 words at eight address layouts
  each for raw and fitted code.
- The [Note 3927](3927-game-animation-launch-angles-20261223.md) harness
  used the current const struct17 pointer argument and actor pointer
  return type for the launch helper. The raw table binding accounts for
  its current 0xBC addend. Commands 0 to 19 across 64 states exercised
  the direct call and table dispatch. Retail, raw and fitted execution
  produced identical 93,312-byte traces. Native -O0, -O2 and -O3
  matched all 1,280 cases each and rejected wrong joint and variant
  controls. Helpers were modeled. Hardware and gameplay were not tested.
- Production preserved all 1,475 object hashes, the ELF, map, binary and
  progress CSV. All 5,919 linked functions match with zero drift.
  The ledger has 66,779 modifying rows and 2,704 checks. Effect dispatch,
  native names, Debugger floating point and assembly retention passed.
  The complete 67,108,864-byte US ROM matched SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
