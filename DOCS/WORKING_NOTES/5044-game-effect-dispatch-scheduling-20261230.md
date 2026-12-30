# Game effect dispatch scheduling

[func_15141A7C](../../conker/src/game_16EE20.c#L219) reads the list head after the selected effect callback returns. The explicit jump to the list scan folds away in IDO. The two conditional branches and the unconditional branch now enter the shared setup with empty delay slots. This removes guards at offsets `0x50`, `0x54`, `0xA4`, `0xA8`, `0xC8` and `0xCC`.

The table address now starts at `0xE4` in the compiler output. Four expected words were updated through `0xF0` to reflect its placement before the list head and cursor setup. The 19 remaining guards cover register choices, independent setup order and the private cursor access.

## Verification

A private replay adapted the [original dispatcher tests](../../tools/tests/test_game_effect_dispatch_match.py) to this source and the current compiler warning flags. It used the new offset list, exchanged the cursor and list head at `0xEC` and `0xF0`, and retained the argument swap at `0xF4` and `0xF8`. The old project-wide CSV snapshot was replaced in the replay by exact checks of all dispatcher rows. The install check independently compared every other row to the pre-change CSV. The historical tools fixture is unchanged.

All 11 replay tests passed. The 13,824 guest cases reached every word of the raw, normalized and retail functions. Connected tests covered 69,632 classifier cases and 864 caller cases. Each of ten negative controls changed behavior. The 32-bit native harness passed 70,848 cases at each of -O0, -O2 and -O3, including callbacks that retained the cursor address.

The function keeps its 100 words, 72-byte frame and 14 relocation sites. All 83 neighboring compiler functions were unchanged. The private padded object and ELF matched the baseline byte for byte. Production retained all 1,475 object hashes, map, binary and progress CSV. All 5,919 converted functions matched. The complete 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Retained assembly and the host port are unchanged.
