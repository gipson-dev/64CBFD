# Actor pose matrix setup - 2026-12-31

[buildActorPoseMatrices](../../conker/src/game/generated_58F80.c#L1047)
is the native name for func_1502DB84. Explicit block boundaries follow
the model table recheck and the sparse mapping pointer load. This lets
IDO match 11 more words around animation setup and table addressing,
while four words at indices 112?115 now differ in the mapping loop.
The compact function matches 189 of 237 words directly, up from 182.

## Verification

- The 1,056-byte frame, 42 relocation sites, 37 neighboring definitions,
  paired override for func_1502EEF4, data and read-only data were checked.
  The fitted object matched the production hash.
- [The pose test](../../tools/tests/test_game_actor_pose_1502db84.py)
  checked the direct and retail MIPS bodies with 144 cases each. Cases
  combine cached, loaded and missing models, two matrix capacities,
  absent, empty and sparse joint mappings, and eight flag combinations.
  Repeated joint indices take the last value.
- A private SDK32 UBSan harness ran the same 144 combinations per profile
  at -O0 and -O2. Helpers were modeled and the animation was preloaded.
  No hardware or gameplay test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,811 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,455 modifying
guards and 2,704 checks. No assembly classification changed.
