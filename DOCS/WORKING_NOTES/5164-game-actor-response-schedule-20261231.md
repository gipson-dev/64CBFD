# Game actor response and countdown

[updateActorResponseAndCountdown](../../conker/src/game_77AD0.c#L3774)
(`func_15054F74`) retains the actor pointer interface and call at 0x15052728
described in [Note 3307](3307-game-actor-response-match-20261218.md).
An explicit halfword mask schedules the mode load before packing the
projected coordinates. The signed heading error wraps before division by
three. The labeled return lets IDO load the return address in the exit
branch delay slot. The timer and sound logic are unchanged.

The production compiler emits all 187 words with an 88-byte frame and
all 20 relocations. Nine register adjustments remain from the original
58 guards. Six cover coordinate packing and three cover the heading step.
The routine remains guarded. No insertion or omission is needed.

## Verification

- Run `PYTHONPATH=. python3 -m unittest tools.tests.test_game_actor_response`
  after building. Both tests passed. The native test covers all 65,536
  heading differences. The object test checks each changed register at
  its producer and consumer, the caller instruction, and the ELF and
  retail bytes at ROM 0x82424.
- The private replay compared raw and fitted MIPS against retail for 1,280
  cases each. It covered 186 words. Word 62 is bypassed as documented in
  Note 3307. The same 1,280 fixtures passed at -O0, -O2 and -O3 with
  modeled helpers, checking all 812 actor bytes and helper events.
  Gameplay and host pointer integration remain untested.
- Both the normal compilation and the separate -Olimit 5000 build for
  func_1504CB98 were included. The fitted object and all 1,475 production
  object hashes, ELF, map, binary and progress CSV remained identical.
  All 5,919 converted functions match with zero drift. The 67,108,864-byte
  US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
  Debugger floating-point and assembly retention checks passed.
