# Actor target speed

At f89d2c2e4, func_1505A3A8 differed only at +0x20 and +0x28.
Swapping the source statements alone changed 20 words. Capturing the
braking input and time scale separately lets IDO emit both multiplies in
retail order while keeping the argument transfers and saved F20 intact.
The same C runs on both targets. The approachActorTargetSpeed alias
describes the existing state-dependent acceleration, braking and clamps.

## Verification

- All 137 raw instructions and 14 relocations matched the guarded control.
  All 89 other compact definitions were unchanged. The complete padded
  game_83300 object matched after deleting the two ledger rows.
- [Direct check](../../scripts/verify-actor-speed-direct.py) binds the fresh
  IDO body to both US images and runs 2,878 guest cases plus 12 rebases.
  The guest cases visited 135 of 137 instruction addresses.
- The private SDK32 harness adapted the historical motion test to the
  scalar time scale and the two new multiply expressions. All 2,862 cases
  and 24 mutation controls passed at each of -O0, -O2 and -O3 with UBSan.
  Physical alias cases remain guest-only.
- Private link and production rebuild preserved the ELF and binary.
  Production also preserved the map, progress CSV and all 1,475 object
  hashes. The linked recount matched 5,919 of 5,919. The complete
  67,108,864-byte US ROM passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
  Native names, Debugger floats, assembly decisions and guard checks passed.

A separate 216-variant loop screen for func_15195868 retained at least
two differences. Keep its branch guards.
