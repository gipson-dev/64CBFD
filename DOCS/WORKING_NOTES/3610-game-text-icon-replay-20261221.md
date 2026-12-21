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

## Frame, calls and dispatch checkpoint

Use `layout.c` and `layout.o` for the next compiler pass. The older `candidate.c` remains the baseline for the results above. The new translation unit has SHA-256 `d3cd9ae4017d2e18356d70a142c57fe8bf6540bebd3c2672acb206264c9453f7`. The local n751 script AZlayout.py rebuilds it from search21.json entry 47.

The rectangular glyph path now names the scaled spans, lower bounds and texture steps. A single unsigned byte load feeds the repeat test and the character mapper. Masking the wave phase to eight bits before float conversion reproduces the retail call position. The generated function has 1,098 words, a 440-byte stack frame and the same six call destinations at word indices 247, 267, 336, 488, 590 and 608. After relocation all 116 pool bytes agree, covering both floating constants and every one of the 27 jump targets.

Tools commit `41b20b92` checks this layout separately from behavioral replay. The check rejected 37 individual corruptions across the two stack adjustments, six calls and 29 pool words. From the repository root run

```sh
d=conker/build/game-150417AC-n2159-private
python3 -m tools.experiments.game_text_150417ac_guest --require-layout "$d/layout.o"
python3 -m tools.experiments.game_text_150417ac_native "$d/layout.c"
```

The revised candidate passed 2,083 guest cases. Native -O0 and -O2 each matched 17,301,160 bytes over the same inputs. The callback and cosine limitations above still apply.

## Remaining work

The ROM slice [0x6EC5C, 0x6FD84) matches 254 words directly after binding, up from 153 in the first slot-sized draft. Of 844 remaining differences, the opening 247 words contain 234 and words 634 through 813 contain 179. Check register lifetimes during scale and color initialization, then the texture base calculation and rectangle scheduling. Keep the separate measurement profile on func_150428D4.

The IDO trial addresses blue and the pulse flag separately. Guest replay binds D_800CBD59 and D_800CBD5B to D_800CBD58 plus 1 and 3 after checking the production base. The corresponding retail stores are at ROM 0x6ED90 and 0x6EDA4. The native path uses the shared array directly. Production still needs verified relocation handling for these aliases. No renderer source or ledger rows have been installed. Object padding, strict image verification, production rebuild and recount remain open. The last adopted count remains 5,494 / 5,510.
