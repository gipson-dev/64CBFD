# Game point shading and Init audio state - 2026-12-28

IDO schedules these independent assignments differently when they share
a source line. The order of operations in C is unchanged. Keep the paired
statements together when formatting either function.

- [shadePointColor](../../conker/src/game/generated_18A8F0.c#L380)
  (func_1515E278) finishes the end address before the source address.
  This retires the last two guards from [Note 4767](4767-game-point-color-shading-20261228.md).
  All 113 words and eight relocation sites match with a 96-byte frame.
- [updatePackedAudioState](../../conker/src/init_B1B0.c#L563)
  (func_1000C530) copies the initial value and mode on one line. IDO
  schedules the mode mask first. All 174 words and 23 relocation sites
  match with an 88-byte frame, removing both remaining guards.

## Verification

Both verifiers now require zero guard rows and identical raw and fitted
payloads. [Point shading](../../scripts/verify-point-color-shading.py)
passed 1,553 guest executions including both caller windows and 4,608
native cases at each of O0, O2 and O3. Six guest and nine native mutations
were rejected. [Audio state](../../scripts/verify-packed-audio-state.py)
passed 2,400 MIPS cases per body and 2,400 native cases per profile at the
same optimizations. Each rejected the incorrect refresh condition.

Only the targets changed among 33 Game and 50 Init raw definitions.
The alternate unrolled Game profile was unchanged. Both fitted objects
and the linked ELF stayed identical. Verified 1,475 production objects,
20,292 symbols, 836 native aliases, 132 retained assembly entries and
5,919 linked matches. The 67,108,864-byte US ROM passed SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
