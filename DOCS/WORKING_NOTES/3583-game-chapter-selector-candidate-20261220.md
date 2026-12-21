# Chapter selector candidate

The page 2 dispatcher calls `func_151DF574` at 0x151DF068 and ignores the return value. The proposed void handler probes unlocked chapters before fading out the old page. It maps the visible cursor to a scene index for `func_151E30C4`. The nine chapter lengths at ROM 0x2502C4 include the chapter heading.

## Reproduction

Tools commit `3fe23674` holds `tests/fixtures/chapter_151df574_candidate.inc`. Run `python3 -B -m unittest tools.tests.test_game_chapter_151df574` in a built US checkout with Unicorn and 32-bit GCC. The test substitutes the candidate in a temporary copy of generated_20AE20.c and uses its Make flags.

Across 1,024 seeded inputs, the IDO build and native GCC builds at -O0 and -O2 with undefined behavior traps reproduced the retail trace and final menu fields. The harness models resource availability and records resource queries, colors, text, sound, selected scene and callback. Suppressing the selected-scene store at word 474 changes the first case. This checks helper boundaries only. Live resources and screen output remain untested.

## Remaining work

Retail occupies 625 words at ROM [0x20CA24, 0x20D3E8), SHA-256 `75b6dc27cbe4dd92c7f3c366967714b9bd033c84feba4fe4684c36709206f068`. IDO emits 611 words with the correct 192-byte frame. Reading the previous chapter inside the retry loop aligns calls at words 112, 131 and 154. Word 14 already differs as IDO reserves a register for the direction address. Retail keeps 3 in the frame pointer register and later uses it for 25 in the opacity calculations. Investigate global address reuse, signed scroll updates and multiplication before attempting the full object and image checks.

Production retains the stub. The count stays at 5,468 / 5,510 with 42 differences.
