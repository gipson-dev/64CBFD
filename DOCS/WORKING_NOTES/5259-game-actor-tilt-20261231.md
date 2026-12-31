# Actor movement and ground tilt - 2026-12-31

[updateActorMovementAndTilt](../../conker/src/game_77AD0.c#L2826)
(func_15051558) reuses the damping temporary for ground tilt and shake
after the velocity updates finish. The water calculation retains its own
temporary. IDO now emits two floating-point register assignments directly
across the damping and steering blocks. The spill and reload at words
666 and 668 still need correction from SP+72 to SP+84. Direct matches
rose from 640 to 659 of 749 words, leaving 90 guards.

## Verification

- All three owner profiles preserved the other 57 definitions and data
  sections. The primary object retained its 152-byte frame and 69
  relocation sites. The fitted object was identical.
- [Movement tests](../../tools/tests/test_game_actor_movement_15051558.py)
  selected the primary IDO command explicitly and regenerated all 90
  guard rows. The guest comparison ran 2,048 cases with 10,091 calls
  and covered 745 of 749 retail words. The caller and linked slot matched.
- SDK32 runs at -O0 and -O2 each reproduced the same 678,604-byte trace
  for 512 cases. Mutations to jump timing, ground tilt and water tilt all
  changed the output. Helpers were modeled. No hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,664 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,308 modifying
guards and 2,704 checks. No assembly classification changed.
