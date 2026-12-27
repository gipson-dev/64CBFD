# Actor distance scale

updateActorDistanceScale (func_15074A94) now emits all 58 instructions and 19 relocations directly. The [new source](../../conker/src/game/actor_distance_scale.c) uses the existing game_981E0 O2/g3 literal-unit build path. It replaces the eleven register guards described in [Note 79](079-game-interpolation-register-match-20260926.md). Passing the actor array directly matches the distance helper's pointer type.

The function measures distance from actor zero and saves the current scale if the saved field is below 0.2. Between 200 and 1500 units it blends from 0.3 to the saved value. Keeping the span in a local and letting IDO emit the six constants restores the register sequence. The two 0.3 literals have distinct pool offsets. Make checks the pool bytes and six relocation pairs against the layout at D_8009A0E8.

The US image contains the callback address at file offset 0x22AF78. No aligned direct JAL was found. Tests enter the callback directly.

## Verification

Run [the verifier](../../scripts/verify-actor-distance-scale.py) with `python3 -B scripts/verify-actor-distance-scale.py` under WSL from the repository root.

- The verifier checks fresh IDO output against the production slot after binding the literal base. It checks the pool and both linked bodies against retail.
- The linked MIPS test used the actual distance helper and checked both actor records across 234 finite cases, including adjacent floats around 200 and 1500. Native SDK32 builds used the same inputs with a modeled distance helper. All 234 cases passed at each of -O0, -O2 and -O3. Three mutations failed as expected.
- Only game_981E0.c.o changed among 1,475 objects. Its pool references now use one base with addends. The other 327 functions retained their text and relocations. Private and production links preserved the ELF byte for byte. The map, decompressed image and progress CSV also stayed identical. Existing duplicate recipe and unrelated pointer warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,890 guard rows cover 1,056 Game, 57 Init and one Debugger function.
