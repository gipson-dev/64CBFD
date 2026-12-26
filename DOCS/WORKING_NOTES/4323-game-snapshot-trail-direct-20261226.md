# Snapshot trail emitter directly from C

[Note 2528](2528-game-snapshot-trail-emitter-guarded-byte-match-20261117.md) recovered `func_151B0050` (`emitSnapshotTrail`). A local speed sample before the direction call and inline IDO draws for the submission place the four captured values at sp+0x50 through sp+0x5C. This removes eight stack guards. All 90 words, 18 relocations and the 128-byte frame agree with the production slot.

The C language leaves argument evaluation order unspecified. The IDO profile emits the retail order of extent, duration, color, time and request. Other compilers retain explicit sequential draws before the final request. Both paths preserve the zero multiply and snapshot the position before calling any providers.

Run `python3 -B scripts/verify-game-snapshot-trail.py` in WSL after linking. The 2,432 guest cases exercised every word, compared 14,592 ordered floating-point observations and checked all 18 submission arguments and both vectors. The original 16-word caller window passed 80 cases each with retail and raw code. Returning zero instead of one stopped the loop. Native SDK32 passed 640 finite and signed-zero cases each at -O0, -O2 and -O3 with UBSan and rejected seven negative controls at -O2. Providers were modeled. Full parent execution and live gameplay were not tested.

The other 15 raw functions and their relocations stayed fixed. The independent object build used the production paired profile for func_151B03B8 and reproduced the original fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV.

Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,460 guard rows remain across 1,212 functions, including 1,151 Game, 59 Init and two Debugger routines.
