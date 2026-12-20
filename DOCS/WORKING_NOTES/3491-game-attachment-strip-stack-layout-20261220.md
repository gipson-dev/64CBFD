# Selector 2 stack layout - 2026-12-20

Tools `ec4f7e4e` updates the [study](../../tools/tests/test_game_attachment_strip_15197148_study.py) from [3490](3490-game-attachment-strip-recovery-20261220.md). Reusing the consumed tangent components for the scaled side vector and changing the local declaration order brought the direct match from 24 to 143 of 556 words. The first 29 words now match, including the floating point saves. The candidate has no word guards. Production remains unchanged.

The owner test now checks all seven call sites and targets at zero-based words 34, 84, 92, 97, 101, 111 and 490. It also checks stack offsets for the previous position, current position and initial width. Both tools import paths passed the owner build and neighbor comparison. The bound candidate SHA-256 is `5137002c5521ab455bcb8452a71eace06ebb6565e14801bd8f493d0febe36331`.

The 256 Unicorn dispatcher comparisons passed with exact stack locations for texture (+196), material (+200), sync (+221) and vertex output (+308). The independent native 32-bit run passed all 256 fixtures at -O0, -O2 and -O3 and rejected all five mutations. Helpers are simulated. Live rendering remains untested.

## Next comparison

413 words differ. Compare phase and stride register lifetimes and the loop back edge before considering any scheduling changes. The zero tests still arrive late in both vector calculations. Use the commands in Note 3490 to reproduce the owner and dispatcher checks.
