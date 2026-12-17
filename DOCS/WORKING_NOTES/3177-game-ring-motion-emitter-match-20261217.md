# 3177. Ring motion emitter in `func_150EFB80`

2026-12-17 · Game · `generated_11C2B0.c` · N543

## Callback and payload

`func_15149264` dispatches index 34 through `D_8008A4E8` at `0x8008A570` (ROM `0x22F030`). It passes the record header and ignores the return value. The retail creator `func_150EEF80` selects 34 at `0x150EF2E0`, calls `func_15149130` at `0x150EF2F0` and copies eight bytes to record offset `0x28` on success. The two words are a source pointer and a floating accumulator. The creator itself still differs in the linked build.

The callback draws once, then adds `(364 + draw × 300) × 0.001` to the accumulator. At or below one, it returns without accessing the source. Above one, it reads bit 0 at source offset `0x128` once. When the bit is clear, the callback subtracts whole units without creating rings or drawing further random numbers.

When enabled, the callback copies the position from source offset `0x40` once. For each unit above one it selects a count of 3–5 and a lifetime of 40–55, then draws the decay value, heading, pitch and speed. `func_15143794` turns the angles and speed into a velocity. Two further draws set vertical acceleration and alpha. Submission passes the current priority and context. The callback reloads the accumulator and consumes a unit even if allocation fails.

## Matching the retail slot

The slot spans ROM `0x11D030` through `0x11D377`. IDO emitted all 210 instructions with a 240-byte frame and 17 relocation sites. There were no instruction insertions, omissions, register changes or scheduling changes.

The definition follows the other functions to keep the original 32-byte constant pool in place. The compiler appended two floats at offsets 32 and 36. Their bytes equal the retail values at `D_800A1828` and `D_800A182C`. Four guarded relocations at words 151–154 bind those two HI16/LO16 pairs to their retail symbols and remove the corresponding pool offsets. The other 206 words need no guards. The rate uses `D_800A1824` directly.

Both padding tools produced the same target. Fifteen GNU links across five placements passed. Altering either the expected word or relocation at each guard produced eight rejections. All 315 prior guards in this owner and all 43 neighboring slots stayed fixed. The owner now has 40 exact functions out of 44. Its remaining differences are `func_150EEF80`, `func_150EF38C`, `func_150F03F8` and `func_150F16DC`.

## Behavior checks

| Check | Result |
| --- | --- |
| Independently bound raw and retail streams | 887 cases each, 207 of 210 words executed. The three unvisited breaks protect division by nonzero constants. |
| Original dispatcher | 384 cases per stream, including lifetime, release and revival paths |
| Interrupted memory accesses | 530 pairs with equal visible state, calls, floating status and interruption site |
| Original random generators | 768 cases per stream against independent seed progression |
| Original velocity and angle helpers | 400 cases per stream, all 40 and 27 words executed, including quadrant boundaries |
| Original ring creation | 384 cases per stream, all 38 submission words, 84 of 115 core words and all 11 copy words executed |
| Native SDK32 | 127 cases at each of `-O0`, `-O2` and `-O3` |
| Deliberate errors | 10 C mutations and 21 instruction mutations detected |

The connected tests exercise separate helper paths. The creation test checks the 28-byte request and 60-byte parameter copy with allocator and zero-fill calls modeled. It covers allocation failure and success for this callback's arguments. Other allocation modes, visible gameplay and hardware behavior remain unverified.

## Production and progress

Ordinary Make recompiled one owner. The installed ELF matches the isolated build, assembly substitution link and complete independent prediction. The 700 changed bytes comprise 631 code bytes in the target, 31 symbol table bytes and 38 string table bytes. Six symbol positions changed without changing those symbols' definitions. Only the target's size changed. No bytes were excluded. The other 1,454 objects and all 189,088 protected bytes in 720 owners stayed identical. The final dry run requested no compiler work.

Both the isolated and installed suites passed 423 tests. Shared helper and prior fixture verification covered 11,447 files. The dirty sibling tools checkout remained separate. The sampled PC port source still contains a stub. Its active build provenance was not established. No port, Release or save files changed.

| Evidence | SHA-256 |
| --- | --- |
| Installed ELF | `34f9b8d0bf646e35c007a8d7cf6c8f71f8bf2f6162e2b43f9066a41c7cdb47f5` |
| Private qualification archive | `10e23127265204d073af0a120e88a4a3eab9a2fe602196dd28fde23fc3cfd2cf` |

The fresh recount gives **5,141 / 5,527 (93.02%)** overall and **4,468 / 4,854 (92.05%)** in Game. All 386 differences are in Game. Address drift remains zero. Another 110 matches reach the 5,251 required for 95%.

## Next

Qualify `func_150B54A8` in slot 36. Its private draft matches the instruction stream and 16-byte literal pool. The final float must encode as `0x3E3C6A80`. Check both emission rates and the default-lifetime creator before adding credit.
