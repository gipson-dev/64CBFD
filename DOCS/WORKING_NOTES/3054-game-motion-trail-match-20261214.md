# 3054. Motion trail renderer in `func_151CDE20`

On 2026-12-14, N414 replaced the zero-return stub in `conker/src/game/generated_1FA770.c`. The US slot starts at `0x151CDE20` and ends just before `0x151CE47C`. The linked code matches all 407 words with a 192-byte frame. The compiler emits 404 words before the existing object builder applies 257 guards and inserts three cursor copies.

## Caller and motion samples

At `0x15147CF8`, `func_15147C4C` calls draw selector 9 with an actor, the current display list cursor and a signed 16-bit view. The entry in `D_8008A2A4` is at `0x8008A2C8`, ROM offset `0x22ED88`. It returns the updated cursor. The renderer shares the 28-byte sample and 80-byte state layouts used by `func_151CD7BC`.

The alternate source from `CBFD-Recompiled` suggested the control flow. The original byte, halfword and floating-point loads establish the field types. The function returns its input cursor if fewer than two samples are active or allocation fails. Otherwise it uses the variant byte at state offset `0x4C` to select a texture index through `D_800AAEE0`. Each texture record in `D_80090B60` occupies 12 bytes.

Two choices determine the first segment.

- With bit `0x2` set in the actor halfword at offset `0x1E`, the first pair uses the actor's position with the newest sample's width, cycle and alpha. The next pair uses the newest sample position.
- With that bit clear, the first two pairs use the two newest sample positions. Both paths walk backward through the ring to the oldest sample.

The width scales the two horizontal view components. Each pair has opposite offsets, white RGB and the low byte of the signed alpha halfword. Each segment submits four vertices and two separate triangle commands. When the texture cycle wraps, `memcpy` duplicates the final pair. The original pair moves back by 16,384 texture units while the copies keep their phase. The IDO path decrements the sample address before ring correction. The host path avoids forming a pointer before the array.

## Object and instruction checks

- At their original offsets 117 words agree directly. Aligning the three cursor copies leaves 147 of the 404 raw words unchanged. The 257 guards replace the remaining words. Three of those rows also capture the display list cursor, one per command. The vertex pointer moves from offset -4 of the advanced cursor to offset 4 of its captured base. Four branch distances change.
- An independent register analysis compared 564 operand origins across branches, annulled delay slots, calls and the loop. It accounts for one commuted unsigned address sum and four width multiplies whose compiler operands are reversed. The floating-point tests use finite game values. They make no claim about NaN payload selection.
- Both object builders preserved all 18 original relocation bindings. All 51 neighbors, the constant pool and the 980 pre-existing guard rows in the file stayed fixed. All 257 stale expected values failed. Fifteen GNU links across five layouts agreed. The checks rejected 407 word changes, 198 incorrect bindings and nine changed caller, table or provider sites.

## Execution and build checks

- The original, raw and padded streams ran 624 profiles each. All 1,872 executions agreed on final memory, ordered nonstack writes, helper calls and return values. Each stream covered 144 allocation failures and 392 calls to the linked `memcpy`. The guest modeled the five rendering helpers. All six provider slots match across 339 words.
- The guest visited 406 of 407 words. The branch at word 87 takes the load in its likely delay slot and jumps to word 108. The other path branches around word 107 at word 105. All 54 store removals were detected. Word 290 advances a private cursor that can be overwritten before a read, so the test checks the write trace as well. Original and padded interpreter states agreed in 3,970 interrupted runs.
- The SDK32 suite replayed the C function directly and through the actual C dispatcher with the rendering calls modeled and the explicit copy instrumented. All 1,728 positive entries passed under O0, O2 and O3 with strict aliasing and UBSan traps. All 30 intentional errors were rejected.
- Production Make rebuilt one owner. The complete ELF matched the private build, independent link and prediction. Of 1216 changed bytes, 1214 were in the routine and 2 in symbol metadata. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes across 720 owners stayed fixed. ELF size and conversion totals were unchanged.
- Seven focused tests passed in each tools setup. The shared checks covered 11,268 existing helper and fixture fingerprints and reused earlier broad results. The isolated overlay preserved 358 pre-existing sibling changes. The scoped graph refresh retained the previous IDs and checked the dispatcher and six direct calls.
- The sampled PC scene contains an empty generated function. Its active build provenance remains unknown. No host files, frozen Release artifacts or saves changed. Gameplay and hardware rendering remain untested.

## Evidence and handoff

Local evidence is under `conker/build/game-next-function-151cde20-n414-private`.

Production ELF SHA-256 `800e9104109ca98ee18b162d65f28e62ece2a05e644e2968e5d46f6eac2d516b`

Private evidence archive SHA-256 `ed27c01162970bdf5fa2765e8cb8dbfd3573491162fbeb39bd5283c48e9ff0b6`

Total **5,014 / 5,527 (90.72%)**, Game **4,341 / 4,854 (89.43%)**, zero address drift and 513 still different. **237 more** exact functions reach 5,251 and the 95% goal.

Two zero-return stubs remain in this file. Start with `func_151D014C`. Its 489-word slot has 465 differing words and a 328-byte frame. The exact 20-word caller `func_15149490` uses `D_8008A670[4]` at `0x151494C0` with the display cursor first. Its 12 direct calls use ten distinct matching providers. The second stub, `func_151CE6D0`, still calls the unmatched `func_151432BC`. Both stubs and earlier private holds remain uncredited.
