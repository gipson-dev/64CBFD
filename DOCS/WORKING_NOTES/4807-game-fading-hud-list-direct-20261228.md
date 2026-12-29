# Game fading HUD list

[drawFadingHudTextList](../../conker/src/game/generated_215960.c#L1195) (func_151EB96C) draws a centered list with a red first line, white subsequent lines and a timer-controlled fade. It returns the graphics cursor to the dispatcher. [Note 2854](2854-game-hud-text-list-match-20261203.md) describes the original callback and table contract.

In the fade-out branch, subtract the timer from 425 using unsigned arithmetic and store the difference in the signed 16-bit opacity variable before multiplying by four. Integer promotion keeps the product in range. On this target, narrowing the product preserves the same low 16 bits as shifting the full unsigned difference. This change recovers IDO's scratch-register choices through the rest of the function. The complete 121-word body, 72-byte frame and all 11 relocations match directly. All 34 guard rows were removed.

## Verification

After a US build in WSL, run `python3 -B scripts/verify-fading-hud-list.py`. The [verifier](../../scripts/verify-fading-hud-list.py) checks the Make compiler output against the fitted code and relocations, compares the linked slot to the prepared image, verifies callback entry 8 and checks all 65,536 possible low halfwords for equivalent scaling.

The local Note 2854 replay used the current pointer prototype for the native text helper and required identical retail, compiler, private fitted and production streams. Original helper and caller inputs were checked against the prepared image. The historical tools and evidence remain unchanged.

- 3,364 guest cases covered all 121 instructions. The decoder is modeled.
- 512 dispatcher cases covered 38 of 92 caller words and all 47 producer words. The optional later HUD branch was disabled.
- 1,262 cases per 32-bit native profile passed at -O0, -O2 and -O3. A separate -O3 LTO build passed another 1,262 cases. Six incorrect C variants and a wrong callback arity were rejected. No rendered HUD test was performed.

The independent fit reproduced the entire 27-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
