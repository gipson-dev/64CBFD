# Rotated quad cosine delay slots - 2026-12-20

Tools `171a2a4f` advances the [quad study](../../tools/tests/test_game_quad_15166268_study.py) from 281 to 285 exact words in the 404-word `func_15166268`. The candidate stages each next angle in the integer later used as the vertex index. Declaring cy after the two volatile coefficients places their slots at sp+0x78 and sp+0x7C. IDO now emits the pitch and yaw loads at words 226 and 229, followed by the cosine calls and the respective stores of f0 at 228 and 231. The whole range 223?231 matches retail.

Compared with [Note 3481](3481-game-rotated-quad-load-order-20261220.md), four changed instructions became exact. Eight other changes adjust offsets of coefficient reloads inside the loop. All eight were already mismatches. No previously exact words were lost. The owner and Unicorn tests from that note passed again, including neighboring bodies and relocations and 69,632 guest cases.

The counted-loop trial reproduced the branch encodings but ended at 403 words. Copying both volatile coefficients to local floats before the loop raised the frame to at least 248 bytes. The retained draft keeps the 224-byte frame. The next target is to load the two coefficients once at words 239 and 240 in f16 and f18 while preserving the saved register set. There are 119 remaining differences and no production credit.
