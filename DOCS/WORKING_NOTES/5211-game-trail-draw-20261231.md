# Trail renderer vertex scheduling - 2026-12-31

[drawEffectTrail](../../conker/src/game/generated_108E90.c#L869)
(func_150DD640) sets the first color byte before clearing the transverse
texture coordinate on the first vertex of each new pair. Both axis
assignments select a valid texture halfword distinct from the color
bytes. Moving this one store lets IDO use the retail temporary registers
from word 364 onward. The point spill and reload still need adjustment.

Compared with f02636e40, direct words rose from 336 to 419 of 548.
All 129 remaining guards change words. The 192-byte frame, seven calls,
17 relocations, 11 neighbors and data sections were preserved.

The regression in tools commit e4703370 independently reconstructs the register mapping and
the order of the texture and color writes at words 357 through 363.
It checks every guard and the production slot against retail. Run
`python3 -B -m unittest -v tools.tests.test_game_trail_draw_150dd640`
from the repository root in WSL with a built US image.

Both sets of 256 MIPS cases passed. The alternate inherited stack
index affected only the two initial alpha bytes in 90 cases.
Native builds at -O0, -O2 and -O3 passed 256 cases each using the
newest-point fallback. Three deliberate errors were detected.
As described in [Note 3569](3569-game-trail-draw-match-20261220.md),
the live caller's stack index remains unknown. These tests use simulated
services and do not establish runtime visual behavior.

All 1,475 production object hashes, ELF, map, binary and progress CSV
were preserved. The full US ROM matches SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
