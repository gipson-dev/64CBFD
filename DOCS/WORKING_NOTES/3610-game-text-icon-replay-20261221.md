# Text and inline icon renderer replay

## Scope

`func_150417AC` in `conker/src/game/generated_6E770.c` still has its production placeholder. The private candidate takes a display list, position, text, four color bytes, two scales and a character count. It returns the updated display-list pointer or rolls back the current character at the buffer limit. It handles color changes, fade, vertical motion, icon frames, glyph tile reuse and clipping. Retail restores Y with the X scale and advances X with the Y scale. A marker byte of 0xBC skips mapping and retains the previous code. The initial marker case assumes a cleared stack.

## Reproduction

The local candidate and object are in `conker/build/game-150417AC-n2159-private`. Keep this directory during cleanup. The candidate.c SHA-256 is `2f171604dbef7365d39c33de45954985bffd87d3123dd06631a762f2096a2a2a`. The local AZbank.py in the n751 private directory builds the candidate and negative control using the generated slice flags and relative IDO paths. From the repository root with Unicorn and MIPS binutils available, run

```sh
python3 -m tools.experiments.game_text_150417ac_guest conker/build/game-150417AC-n2159-private/candidate.o
```

Tools commit `aec6f9d2` runs the original character mapper, icon measurement and cosine routines. It substitutes recording callbacks for `func_15094F70` and `func_15095A48`. The fixture uses synthetic glyph metrics and compares return values, display-list bytes, helper arguments and global state. It also checks stack restoration and saved integer registers. All 2,083 cases passed, including all 27 control codes. Replacing the A8 descriptor with the A9 descriptor in wrong-icon.o caused 426 failures. This covers guest behavior with simulated graphics callbacks. It does not establish native or visual acceptance.

## Native replay and caller audit

Tools commit `c67c5f7b` runs the same cases on 32-bit x86 with undefined-behavior traps at both `-O0` and `-O2`. Use the private candidate translation unit from the directory above.

```sh
python3 -m tools.experiments.game_text_150417ac_native conker/build/game-150417AC-n2159-private/candidate.c
```

Each build matched 17,301,160 bytes across 2,083 cases. Native uses the C mapper and icon measurement functions, checks the input to each cosine call and replays its retail result. The fixture checks the display list, cursor, color and animation state, and recorded graphics calls. Both graphics callbacks remain simulated. Substituting the A9 icon for A8 failed at case 5, byte 8 of the callback log.

All eight direct Game calls consume the returned display-list cursor. The ROM call sites and source owners are listed below.

| Owner | ROM offsets | Purpose |
| --- | --- | --- |
| `func_1503FB40` | 0x6D604, 0x6D6E8, 0x6D72C | Separator and white or red labels |
| `func_15043384` | 0x70AF4, 0x70B58 | Queued shadow and foreground text |
| `func_1516C934` | 0x199FE8, 0x19A034, 0x19A078 | Offset and foreground text lines |

The queue now uses the same unsigned character pointer and four byte color arguments as the other owners. Only strlen needs the char pointer cast. Isolated old and revised IDO builds and the rebuilt production game_70200 object all gave the same 7,908 bytes (SHA-256 `093761415bf677de1e8395951773b7254b0f4f527d02c47eafc5fe601693cc72`).

## Remaining work

The ROM slice [0x6EC5C, 0x6FD84) and the IDO candidate both contain 1,098 words. After binding relocations, 153 words match directly. The candidate frame is 408 bytes against 440 retail. The six call indices are 246, 268, 335, 489, 591 and 609 against 247, 267, 336, 488, 590 and 608. Start with the lifetime of the text pointer in s1, scale spills and the stack layout of the color and icon metrics. Keep the separate measurement profile on func_150428D4. Check the neighboring metrics jump table and the two cosine constants around the renderer table before integration.

The renderer remains private with no ledger changes or production credit. Repeat both replays after layout changes. Renderer padding, strict image verification, production rebuild and recount remain open. The last adopted count remains 5,494 / 5,510.
