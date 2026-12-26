# Linked effects and player switches

## Game

| Function | Name | Words | Relocation sites | Guards removed |
| --- | --- | ---: | ---: | ---: |
| func_1501175C | createLinkedActorEffects | 199 | 26 | 78 |
| func_1507F640 | selectPlayerAnimation | 379 | 37 | 41 |
| func_15085710 | updatePlayerStatusField | 167 | 34 | 6 |

The parent link offset now belongs to the block that copies the two child links. This restores the two setup sequences in [Note 3320](3320-game-linked-actor-effects-match-20261218.md). The animation selector names the alternative animation locally inside the random selection path. IDO now emits the complete override sequence from [Note 3453](3453-game-player-animation-selector-match-20261220.md). The status setter derives the stride from the typed record in the gated addition case. This restores the return delay no-op and branch offsets in [Note 2863](2863-game-player-status-setter-guarded-match-20261204.md).

## Verification

All 745 instruction words match before padding. The two switch functions each bind a single compact .rodata high/low pair to the existing retail jump-table symbol. No instruction replacements are needed. The 64 animation destinations and 19 status destinations (12 setter and seven getter) match the linked and retail tables. All 24 neighboring functions retain their instructions and relative bindings.

- `python3 -B scripts/verify-player-switches.py` checks raw code, relocation bindings, jump destinations and 3,360 guest status cases, including signed selectors, byte wrap, clamping and adjacent record canaries.
- `python3 -B -m unittest tools.tests.test_game_player_animation_selector tools.tests.test_game_linked_actor_effects` passed 512 linked animation cases and the native linked-effect comparison. The private guest fixture covered all 199 actor-effect instructions in 1,024 scenarios and reproduced the 458,752-byte expected output.
- The private native runs covered 32,768 animation and 34,824 status cases each at -O0, -O2 and -O3. Native status field views use separate typed arrays. Guest tests exercise the physical aliases. These checks use controlled services.
- All 1,475 object hashes, ELF, map, binary and progress rows are identical after rebuilding the three owners. All 5,919 linked C slots match with zero drift. All 132 assembly slots remain. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,295 guarded functions use 92,751 rows. The Debugger glyph search tested 2,304 loop and scope variants. Its best candidate still differed at 17 words, so the guarded implementation remains unchanged.
