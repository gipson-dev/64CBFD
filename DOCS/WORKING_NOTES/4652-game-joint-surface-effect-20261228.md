# Joint surface effect direct match - 2026-12-28

[emitJointSurfaceEffects](../../conker/src/game/generated_F9430.c#L91) (func_150CBF80) emits all 430 words after relocation with 25 binding sites and the original 384-byte frame. The two guards from [Note 4577](4577-game-surface-effects-20261227.md) are gone.

## Ring span

IDO schedules the load before the ring address calculation when the span is a literal. Its exact bits are 0x415E6667 (US offset 0x245184). Make checks the pool and binds the pair at +0x524 and +0x528 to D_800A06C4. The resulting MIPS reads this slot after the first particle call. Native builds use an explicit global read at the same point because they lack the IDO pool binding. The radius remains a separate load.

## Verification

Run python3 -B -m unittest -v tools.tests.test_game_joint_surface_effect tools.tests.test_game_contact_effect under WSL with tools a59e8112.

- All five tests passed. Raw and linked MIPS each ran three callers with five original stages and two extra stages per caller. In the extra stages the first particle changes the span before ring emission. The tests check both fade and phase increments. Disabling the simulated write in a private negative control failed the fade check.
- The native ring fixture passed 24 cases per profile at -O0, -O2 and -O3 and rejected the duration mutant. Helpers are simulated. No gameplay or hardware testing was performed.
- The other five functions retained their code and bindings. Production matched the predicted object and all 1,474 other object hashes. The ELF including all 20,292 symbol positions, map, binary and progress CSV stayed byte-identical.
- The linked count remains 5,919 / 5,919 with zero drift. The inventory retains 132 assembly entries. The entire 67,108,864-byte US ROM reproduced with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

4,962 functions are guard-free. The remaining 82,473 rows cover 957 routines (901 Game, 55 Init and one Debugger).
