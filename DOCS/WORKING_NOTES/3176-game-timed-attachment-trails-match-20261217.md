# 3176. Timed attachment trails in `func_150F64DC`

2026-12-17 · Game · `generated_1228D0.c` · N542

## What the callback does

The 98-entry effect table selects this routine at index 85. The pointer at `0x8008A63C` (ROM `0x22F0FC`) is read by `func_15149264`, which passes the common record header and ignores the return value. The 34-word creator `func_15011A78` supplies a `struct182` payload at offset `0x28`. The payload holds the owner pointer, saved identity and signed 16-bit countdown.

An inactive owner or changed identity expires the record by writing −1 to its lifetime. A missing attachment or owner flag mask 2 suspends the timer. Otherwise the callback subtracts `D_800BE9E4` and tests the stored halfword. Zero waits for the next tick. A negative result plays sound `0x679` at the owner's truncated coordinates and transforms the local point (0, 465, −102) through the current attachment. The transformed coordinates locate the flash. Each trail receives the original point and owner.

The first integer draw selects two or three trails. Two more draws select the flash parameters. Each trail draws alpha, heading, pitch and duration in order, then draws its floating spread. The final draw resets the countdown to 90 through 180. Separate statements preserve the integer draw order across compilers. The shorter guard list from the earlier draft depended on argument evaluation order.

## Match and boundaries

- The 884-byte slot spans ROM `0x12398C` through `0x123CFF`. IDO emits all 221 words with a 200-byte frame. 208 words agree directly. Thirteen expected-word guards reconcile the rest without insertion or omission.
- The payload spill and reload move together from stack offset `0x80` to `0x84` at words 59 and 202. Words 70–74 reorder independent count and address setup, carrying the point's HI16 relocation with its instruction. Words 150, 152, 154, 155, 159 and 174 rotate three saved registers for heading, pitch and duration.
- Both padding paths, 15 GNU links across five placements and 26 stale instruction or relocation controls passed. The owner keeps its existing compiler profile and literal binding. The 19 relocation sites, 109 existing neighbor guards and 23 neighboring slots were checked. Only `func_150F56B0` still differs in this owner.
- The raw and retail streams each passed 1,259 model cases, 384 dispatcher cases and 384 cases connected to the original integer and floating generators. Of 221 words, 217 executed. Word 27 is bypassed by the matched identity branch and three breaks protect divisions by nonzero constants. The 456 access interruptions agree on visible memory, calls, observations and floating status. Private stack layout and interrupted program counters can differ.
- The native SDK32 harness passed 174 cases each at `-O0`, `-O2` and `-O3`. Ten C mutations and 21 instruction mutations were detected. The tests model the sound, transform, flash and trail helpers at their call boundaries. No audio, visual or hardware acceptance is claimed.
- The isolated and installed suites each passed 420 tests. Shared helper and prior fixture checks covered 11,445 files. The separate tools working tree was left intact.

## Production verification

Ordinary Make recompiled one owner. All 1,454 other objects stayed identical. The independently predicted image, the assembly substitution link and the production ELF agree without exclusions. The 653 changed bytes comprise 651 code bytes and 2 symbol table bytes. All 189,088 protected bytes across 720 owners stayed exact. The final dry run requested no compilation.

| Evidence | SHA-256 |
| --- | --- |
| Production ELF | `e6e2de7c8715503f82d78083b0630803f1ececa1c1bda262c7c060f28e4fc358` |
| Private qualification archive | `41aaeb7a0ca3eab99ff4938bca95d9610d1fca7170ac2e302aaa4e72d93aae24` |

The fresh recount gives **5,140 / 5,527 (93.00%)** overall and **4,467 / 4,854 (92.03%)** in Game. Init and Debugger remain exact. All 387 differences are in Game, with zero address drift. Reaching 5,251 requires 111 more matches.

The sampled PC port source still contains an empty stub. Its active build provenance was not verified. No port, Release or save files changed.

## Next

Qualify `func_150EFB80` in slot 34. Check the ring parameters, suppressed emissions and placement of the three floating constants before adopting any draft.
