# Game HUD status scheduling

[drawHudStatus](../../conker/src/game/generated_215960.c#L149) names `func_151E89A0`
in native builds. Following [Note 3601](3601-game-hud-status-match-20261221.md),
compute the texture row inside the visible digit path and advance the row
position before incrementing the player index. IDO now matches 690 of 819
words directly, up from 560. Of the old differences, 139 disappeared and nine
new ones appeared. The frame remains 344 bytes with 78 relocation sites.

The [HUD test](../../tools/tests/test_game_hud_status_151e89a0.py) follows
the current Make recipe and derives the remaining 129 rows independently.
Raw MIPS and retail agreed across 2,048 cases with simulated helpers, covering
806 words and 16,482 calls. Each native profile (-O0 and -O2) matched
4,417,684 output bytes across 1,024 cases. Four negative controls detected
errors including an incorrect texture row shift. All four HUD and multiplayer
tests passed, along with 1,080 adjacent player row cases.

The focused Make rebuild preserved all 1,475 object hashes, the map, binary,
ELF and progress. The 67,108,864-byte US ROM matched retail with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. No gameplay test was run.
