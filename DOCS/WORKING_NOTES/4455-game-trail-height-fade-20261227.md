# Trail height fade

[fadeTrailByHeight](../../conker/src/game/height_fade.c#L24) (func_151CDB94) now emits all 163 words without guards. [Note 3048](3048-game-height-fade-match-20261214.md) describes the ring and dispatcher. The entry remains at D_8008A284[7]. The callback computes the fade-in and fade-out scales from the absolute span and uses signed offsets from the oldest sample.

Naming startScale before the loop restores the multiply operand order at +0x10C. The new translation unit uses the same Makefile mechanism as motion_sampler and ground_emitter. IDO emits the three retail floats in order. Binding the pool at D_800AAFE4 with addends 0, 4 and 8 removes the six remaining relocation guards.

Removing 12 bytes from the original pool moved 11 later LO16 addends in func_151D15D0, func_151CEC54 and func_151D014C. Only the expected input words changed for these guards. Their replacements are unchanged. Private comparison verified the shifted pool bytes and exact fitted code and relocations for all 51 neighbors.

[Verification](../../scripts/verify-trail-height-fade.py) checks fresh IDO output, literal bytes, callback registration and linked code against the US image. It exercised 2,688 MIPS rings and the same cases at -O0, -O2 and -O3 with SDK32 and UBSan. Coverage includes wrapping and full rings, negative and zero counts, equal endpoints, both height directions and fade thresholds. Each profile rejected three mutations. The neighboring motion pool verifier also passed. The tests call the callback directly. Gameplay and hardware were not tested.

The private and production links preserved the ELF. The 1,475-object audit found no unexpected changes. Existing Make recipe warnings and unrelated IDO pointer warnings remain. All 5,919 linked C functions match without drift. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,829 guard rows cover 1,047 Game, 57 Init and one Debugger function. Assembly remains at 84 Game, 47 Init and one Debugger slot.
