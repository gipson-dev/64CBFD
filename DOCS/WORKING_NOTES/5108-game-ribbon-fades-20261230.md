# Game ribbon fades

[drawParticleRingRibbon](../../conker/src/game/generated_E1280.c#L277)
(`func_150B4710`) uses a separate unsigned byte for each fade direction.
The backward pass still overwrites overlapping forward marks. Keeping the
byte width preserves wraparound before each store to the 16-bit opacity
field. The view lookup now applies the 0x2F8 offset before the 0x9A0 stride.

Direct matches increased from 273 to 295 of 596 words. The change removes
25 guard sites and adds three, leaving 301. Two new sites save and reload
a3 at sp+152 where retail uses sp+156. The 288-byte frame and nine adjacent
functions are unchanged. Six stale-word probes failed as expected, including
the three new sites and the view address sequence.

Run `python3 -m unittest -v tools.tests.test_game_ribbon_150b4710_study`
under WSL with Unicorn to check selector 7, the caller, the bound compiler
output and 256 guest comparisons. Run `python3 scripts/verify-ribbon-fades.py`
to check just the two C loops against an independent index calculation.
All 28,400 cases passed at each of -O0, -O2 and -O3, including zero counts,
wraparound and overlapping writes.

Private and production links matched the baseline ELF. All 1,475 object
hashes were unchanged and all 5,919 converted functions matched with zero
drift. The rebuilt 67,108,864-byte US ROM matched SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
