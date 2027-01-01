# Game radial sprite scheduling - 2027-01-01

[updateRadialSprite](../../conker/src/game/generated_1E6B40.c#L166) names
`func_151B9964`, entry zero in the sprite callback table at 0x8008C9C8.
The wave branch captures renderSettings after the cosine callback.
The shrinking branch reuses the settings it already read. Only the width
and height fields can change in that branch before the ground test.

Compared with [Note 2985](2985-game-radial-sprite-callback-guarded-match-20261211.md),
direct matches rose from 110 to 115 of 163 words. Words 57 through 61
and 78 now match. Word 65 needs a new guard, leaving 48. The frame
remains 112 bytes. All three neighboring functions stayed unchanged.

The [guest model](../../tools/tests/game_radial_sprite_update_151b9964_match_model.py)
passed 1,361 cases on both raw and fitted code, covering 162 words each.
The retail parent dispatched the callback 36 times across 108 connected
cases. The two wrong dispatch controls diverged as expected. The
[native harness](../../tools/tests/game_radial_sprite_update_151b9964_match_native.py)
ran 1,361 cases each at -O0, -O2 and -O3 with a separate registry caller
and modeled external providers. The harness used the current source and
fresh vectors in place of its historical private fixtures.

All 1,475 production objects, ELF, map, binary and progress CSV stayed
byte-identical to 6f4135867. All 5,919 linked functions match.
The 67,108,864-byte US ROM passed SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
