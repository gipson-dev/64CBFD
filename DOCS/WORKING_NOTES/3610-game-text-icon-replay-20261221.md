# Text and inline icon renderer replay

## Scope

`func_150417AC` in `conker/src/game/generated_6E770.c` still has its production placeholder. The private candidate takes a display list, position, text, four color bytes, two scales and a character count. It returns the updated display-list pointer or rolls back the current character at the buffer limit. It handles color changes, fade, vertical motion, icon frames, glyph tile reuse and clipping. Retail restores Y with the X scale and advances X with the Y scale. A marker byte of 0xBC skips mapping and retains the previous code. The initial marker case assumes a cleared stack.

## Reproduction

The local candidate and object are in `conker/build/game-150417AC-n2159-private`. Keep this directory during cleanup. The candidate.c SHA-256 is `2f171604dbef7365d39c33de45954985bffd87d3123dd06631a762f2096a2a2a`. The local AZbank.py in the n751 private directory builds the candidate and negative control using the generated slice flags and relative IDO paths. From the repository root with Unicorn and MIPS binutils available, run

```sh
python3 -m tools.experiments.game_text_150417ac_guest conker/build/game-150417AC-n2159-private/candidate.o
```

Tools commit `aec6f9d2` runs the original character mapper, icon measurement and cosine routines. It substitutes recording callbacks for `func_15094F70` and `func_15095A48`. The fixture uses synthetic glyph metrics and compares return values, display-list bytes, helper arguments and global state. It also checks stack restoration and saved integer registers. All 2,083 cases passed, including all 27 control codes. Replacing the A8 descriptor with the A9 descriptor in wrong-icon.o caused 426 failures. This covers guest behavior with simulated graphics callbacks. It does not establish native or visual acceptance.

## Remaining work

The ROM slice [0x6EC5C, 0x6FD84) and the IDO candidate both contain 1,098 words. After binding relocations, 153 words match directly. The candidate frame is 408 bytes against 440 retail. The six call indices are 246, 268, 335, 489, 591 and 609 against 247, 267, 336, 488, 590 and 608. Start with the lifetime of the text pointer in s1, scale spills and the stack layout of the color and icon metrics. Keep the separate measurement profile on func_150428D4. Check the neighboring metrics jump table and the two cosine constants around the renderer table before integration.

No ledger changes, source installation or production credit. Native replay, complete caller review, object padding, strict image verification, production rebuild and recount remain open. The last adopted count remains 5,494 / 5,510.
