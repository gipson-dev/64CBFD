# Game oscillator scale store

[createSegmentedOscillator](../../conker/src/game/generated_1E6260.c#L71) sets both private segment scales before the parameter and lifetime fields. No call or read intervenes. IDO now emits the second scale store at word 220 (offset 0x370). Only words 220 and 221 changed in the raw constructor. The three neighboring functions stayed identical. Seven scheduling guards remain across 281 words.

All four [constructor tests](https://github.com/gipson-dev/64CBFD-Tools/blob/61b398b8658111593bb0cc9e692d874ecbd37a0f/tests/test_game_oscillator_constructor.py) passed. The regression checks the fitted store and the exact guard list. Make removes the compact object, so the raw comparison used the private build.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
