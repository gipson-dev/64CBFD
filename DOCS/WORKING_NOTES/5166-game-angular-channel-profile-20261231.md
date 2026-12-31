# Game angular channel compiler profile

[updateActorAngularChannel](../../conker/src/game/generated_142560.c#L2571)
(`func_1511B51C`, Note 5068) uses a second IDO compilation with
`-Wo,-nordstore`. Only this callback selects the second object. The
source, native alias and the other functions retain their existing behavior.

The 174-word routine retains its 80-byte frame and 13 relocations.
The second profile recovers 17 words and changes the destination of
`neg.s` at word 71, leaving 108 guards. The raw code still saves
`$f20` and allocates several temporaries differently from retail.

- [Tools 45ab6f16](../../tools/tests/test_game_angular_channel.py)
  compiles both profiles, compares the changed words and guard offsets,
  and checks the fitted function against the ELF and ROM at 0x1489CC.
  Five native calls passed at each of -O0, -O2 and -O3.
- Private MIPS replay began at 0x150BF760 and stopped at 0x150BF79C
  after the call at 0x150BF794. Retail, raw and fitted streams agreed
  on 160 actor bytes and 1,424 channel events over 2,304 cases each.
  The replay used the original angle helper, fixture constants and
  modeled channel callbacks. Gameplay was not tested.
- The complete owner and all 1,475 production object hashes, ELF, map,
  binary and progress CSV remained identical. All 5,919 converted
  functions matched with zero drift. The 67,108,864-byte US ROM retained
  SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Native names,
  Debugger floating-point checks and assembly retention passed.
