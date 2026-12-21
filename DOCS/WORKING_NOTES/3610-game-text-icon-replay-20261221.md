# Text and inline icon renderer match

## Scope

`func_150417AC` in `conker/src/game/generated_6E770.c` replaces the production placeholder. It takes a display list, position, text, four color bytes, two scales and a character count. It returns the updated display-list pointer or rolls back the current character at the buffer limit. It handles color changes, fade, vertical motion, icon frames, glyph tile reuse and clipping. Retail restores Y with the X scale and advances X with the Y scale. A marker byte of 0xBC skips mapping and retains the previous code. The initial marker case assumes a cleared stack.

## Earlier private replay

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

The first frame-matched draft is preserved as `layout.c` and `layout.o`. The older `candidate.c` remains the baseline for the results above. The new translation unit has SHA-256 `d3cd9ae4017d2e18356d70a142c57fe8bf6540bebd3c2672acb206264c9453f7`. The local n751 script AZlayout.py rebuilds it from search21.json entry 47.

The rectangular glyph path now names the scaled spans, lower bounds and texture steps. A single unsigned byte load feeds the repeat test and the character mapper. Masking the wave phase to eight bits before float conversion reproduces the retail call position. The generated function has 1,098 words, a 440-byte stack frame and the same six call destinations at word indices 247, 267, 336, 488, 590 and 608. After relocation all 116 pool bytes agree, covering both floating constants and every one of the 27 jump targets.

Tools commit `41b20b92` checks this layout separately from behavioral replay. The check rejected 37 individual corruptions across the two stack adjustments, six calls and 29 pool words. From the repository root run

```sh
d=conker/build/game-150417AC-n2159-private
python3 -m tools.experiments.game_text_150417ac_guest --require-layout "$d/layout.o"
python3 -m tools.experiments.game_text_150417ac_native "$d/layout.c"
```

The revised candidate passed 2,083 guest cases. Native -O0 and -O2 each matched 17,301,160 bytes over the same inputs. The callback and cosine limitations above still apply.

## Texture offset and isolated link

The adopted translation unit was qualified as `texture.c` in the same private directory. Its SHA-256 is `4eef49afdd9b861fb2dd518ed4f36eb5db53cd7acc0829959f0b926e72a723c8`. The n751 script AZtexture.py builds this trial from search24.json entry 100. Calculating the 224-byte glyph offset before tile setup and moving the texture step divisions into the rectangle macro brought the direct count to 286 / 1,098 while preserving the stack frame, calls and dispatch table.

Tools commit `feb74188` compiles the source in a temporary mirror, checks the compact object and runs the repository Make rule including the separate measurement profile. The second command runs the native replay.

```sh
d=conker/build/game-150417AC-n2159-private
python3 -m tools.experiments.game_text_150417ac_object "$d/texture.c"
python3 -m tools.experiments.game_text_150417ac_native "$d/texture.c"
```

All 2,083 guest cases passed. Both native builds matched 17,301,160 bytes each. The temporary ledger uses 22 checked binding rows. It maps blue and pulse to D_800CBD58 plus 1 and 3, and binds the two cosine constants and jump table to D_80098B10, jtbl_80098B14_game and D_80098B80. These bindings preserve the resolved instructions. The 6,800-byte padded object has 168 renderer relocations and unchanged code, symbols and relocations for all seven neighbors. Flipping one bit in the first neighboring routine passed renderer replay but failed the neighbor check.

The private AZlink.py test linked the candidate against the existing object set. The slot exactly matched the independently bound texture.bin. No loaded bytes outside the slot changed. All 116 retail pool bytes were intact. The 739 other differing file bytes were in ELF symbol and string metadata. Comparing symbol records by name and attributes showed only the renderer size change from 12 to 4,392. The control relink reproduced the production ELF byte for byte. See texture-link.json in the private directory.

## Production match

The production ELF matches the complete 4,392-byte slot at ROM offset 0x6EC5C. Its SHA-256 for the slot is `b24ec998ddfd429d1f4bf37baff2c73d522ec49a7b91829228ed5f0e22b9745a`. Of 1,098 instructions, 286 match after ordinary binding. The 819 checked ledger rows cover 812 differing words and seven bindings whose resolved values already agree. They include the color and pool bindings described above. No separate insert or omit rows are needed.

Tools commit `63c2825b` derives the transformations from the compiled instructions and relocations. It checks the input fingerprints, keeps the scaled coordinates in floating registers on entry, changes the color stores and pulse schedule, rotates icon temporaries and retains the glyph table base across rectangle clipping. It also restores the normal-exit icon and frame spills. The final object has 172 renderer relocations and all seven neighbors remain unchanged. The verifier rejected a one-bit mutation at each of 1,098 word positions and removal of each of 168 compact relocations.

From the US checkout on Linux with IDO, MIPS binutils, Unicorn and 32-bit GCC available, run

```sh
python3 -m tools.experiments.game_text_150417ac_object conker/src/game/generated_6E770.c --scheduled
python3 -m tools.experiments.game_text_150417ac_native conker/src/game/generated_6E770.c
```

The compact guest replay and both native runs passed again on the installed source. These checks use a cleared stack for an initial repeat marker. The C draft initializes icon and font state defensively, while the retail schedule can read existing stack contents. Malformed text, live graphics output and hardware behavior remain unverified.

The independent prediction, isolated Make build and production ELF agree at SHA-256 `93f7945b9a0a5903f5e0bceda0130e35efec86c0c38a2ef86765fc00aaabd521`. The image audit preserved 5,914 other sized functions and all 189,088 protected bytes across 720 owners. The production recount is 5,495 / 5,510 overall and 4,822 / 4,837 in Game. Fifteen Game functions remain with no address drift.
