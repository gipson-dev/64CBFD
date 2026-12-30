# Game trail signed fields

[updateAttachedTrailFeed](../../conker/src/game/generated_1C2C60.c#L2132)
names `func_15199C34`, the second timer selector 12 at 0x8008A26C.
[Note 3506](3506-game-trail-feed-guarded-match-20261220.md) documents the
original ring update, particle submissions and player events.

[Note 5016](5016-game-trail-feed-interpolation-20261230.md) established
the current 859-word compiler body and 860-word retail slot. This pass
changes only four compiler words, indexed from zero.

- Words 352 and 833 now load -1 for the request byte at +0x14 and the
  event index. Signed byte fields preserve the 0xFF representation. The
  request byte has an observed write, so its name changes from gap14 to
  field14. Its gameplay meaning remains unknown.
- Words 642 and 644 now use retail's temporaries. Initializing the three
  signed sprite bytes individually in address order gives IDO that order.

775 words match directly after alignment. The 84 remaining guards include
one insertion for the duplicate upper immediate. No guard was added or
rewritten. The frame, 44 relocation entries and 30 direct calls stayed fixed.

## Owner and verification

All three compiler profiles preserved the other 68 functions and the
literal pool. The constructor still writes zero to field14.
Tools commits `a04c16c6` and `8277a1a3` remove the four transformations
from the independent schedule model and check the shared field.
Run the following in the US build environment.

```sh
python3 -B -m unittest tools.tests.test_game_trail_feed_15199c34_study tools.tests.test_game_trail_feed_native_15199c34_study
python3 -B -m unittest tools.tests.test_game_effect_constructor tools.tests.test_game_ring_child
```

The caller and callback passed 512 paired MIPS cases. Native builds at
-O0, -O2 and -O3 reproduced the pinned fixture and rejected six mutations.
All six constructor and ring-child tests passed. The helper services are simulated. Gameplay was not tested.

The private object and independent ELF matched the baseline. Production
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions match. The 67,108,864-byte US ROM retained
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
