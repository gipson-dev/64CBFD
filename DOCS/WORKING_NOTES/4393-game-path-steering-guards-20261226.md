# Path steering temporary register recovery

`func_150611E8` (`steerActorAlongPath`) keeps the nearest point distance separate from the distance to the next point. The points pointer is local to the interior segment calculation. A local rate holds the speed multiplier. These changes recover the retail integer registers, remove the redundant actor reload and restore part of the floating-point allocation from [Note 3312](3312-game-path-steering-match-20261218.md).

IDO emits 235 of 253 words directly with the same 56-byte frame and 12 relocation sites. The remaining 18 guards cover one equality operand swap and 17 floating-point register changes. The compiler profile, caller interface and four-way scan are unchanged.

Run `python3 -B scripts/verify-game-path-steering.py` under WSL with Unicorn installed. The verifier checks fresh compiler output, the guarded object and the linked slot. The retail, raw and linked streams each ran 514 cases through the JAL and delay slot at 0x15059584 with simulated heading and steering helpers. Words 207 through 209 correct a negative conversion input that the unsigned halfword cannot produce. All three matched statically. The other 250 executed.

The original 512-case fixture passed at -O0, -O2 and -O3 in native i386 tests. It caught changes to the speed threshold, default speed, first-point tie rule and factor cap, but missed a cutoff change from 28000 to 29000. Two new guest cases use asymmetric neighbors and squared distances of 27997 and 28001. The latter rejected the changed cutoff in a private IDO build. Extreme coordinate overflow and live gameplay remain untested.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,628 guard rows remain across 1,163 functions, including 1,105 Game, 57 Init and one Debugger function.
