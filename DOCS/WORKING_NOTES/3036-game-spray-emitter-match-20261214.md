# 3036. Spray emitter and direct oriented effect match

2026-12-14 · Game · [generated_17CAF0.c](../../conker/src/game/generated_17CAF0.c)

## What changed

`func_15151A38` now emits a spray from a 136-byte descriptor. The previous five instructions preserved the three-argument interface and returned without submitting an effect. The US slot spans ROM `[0x17EEE8, 0x17F21C)` and VA `[0x15151A38, 0x15151D6C)`. This adds **one** byte-exact function.

| Routine | Direct IDO words | Stack frame | Word patches before and after |
| --- | ---: | ---: | ---: |
| `func_15151A38` | 205 / 205 | 248 bytes | 0 → 0 |
| `func_15152F70` | 202 / 202 | 264 bytes | 37 → 0 |

The first draw picks a count. A zero count skips the loop. Each iteration draws yaw and pitch, looks up both angles and their quarter turns with `func_151423D8`, then draws speed, alpha, entry count, duration, gravity and threshold in that order. The emitter passes the resulting velocity, request, motion and render data to `func_15147DA0`. The channel uses its low byte and context retains all 32 bits.

The emitter saves position and fixed fields before the count draw. The render pointer still points into the caller's descriptor at `0x60`. Some callers leave the last word at `0x84` untouched. On native builds the code copies its four bytes individually. Assigning it a default value would change the bytes seen by the factory.

## Why the second routine changed

The angle helper accepts an unsigned byte. The factory returns a pointer and takes 15 arguments. Correcting those declarations affected the compiler's register choices in the oriented effect emitter. Its old patches could no longer be applied safely.

The factory consumes a 28-byte request, 32-byte motion and 32-byte render record. Giving the local records their full sizes and placing the loop counter between the motion and render records reproduced the stack layout. The direct velocity expressions also reproduce the original multiply order. The unpatched object now agrees with the original for all 202 words. This routine was already counted. Its production bytes stayed fixed.

## Caller coverage

| Caller | US ROM call offsets | Current evidence |
| --- | --- | --- |
| `func_150B7B40` | `0xE5724` | Exact caller and binding |
| `func_150B89E0` | `0xE6210` | Exact caller and binding |
| `func_150B963C` | `0xE706C` | Exact caller and binding |
| `func_150C1F60` | `0xEF590`, `0xEF634` | Exact caller, both submissions executed in the guest |
| `func_150C2290` | `0xEF8BC` | Exact caller executed in the guest |
| `func_150C2558` | `0xEFB94` | Exact caller and binding |
| `func_151CFA4C` | `0x1FD388` | Original call only, current placeholder |
| `func_151D22B0` | `0x1FFB50` | Original call only, current placeholder |

The aligned scan found nine direct calls and no aligned address literals. It cannot rule out computed calls. The two original caller programs used for guest testing match their complete production slots. The sampled PC scene file still contains an empty spray function. Its relationship to the active host build remains unverified. No host files, Release builds or saves changed. These checks do not establish visual or hardware behavior.

## Verification

- Both padding paths and an independent substitution of the original code agreed on the entire 41-function object. The 39 other raw functions and all 40 padded neighbors stayed fixed. Only the 37 rows for `func_15152F70` were removed from the patch CSV, leaving 449 for this owner. The Makefile and optimization profile are unchanged.
- Fifteen GNU links exercised five provider layouts. All 14 incorrect spray call bindings were rejected. Ten additional checks covered the oriented emitter at the alternate layouts.
- Across both emitters, 188 cases ran against original, raw and padded instructions for 564 executions. Another 2,634 executions compared state at 878 memory access boundaries. The tests visited 406 of 407 instructions. The remaining `break 7` at `0x15151C00` follows an unsigned byte plus one, so its divisor ranges from 1 through 256. Other ranges exercised 20 divide traps and eight bounded loop prefixes.
- The guest executed both RNG providers, the angle lookup and the effect factory. Across the original cases the factory saw 184 successful and 90 failed allocations. The allocator, copy routine and follow-up band effect were modeled. The native tests used 76 input vectors, including 12 captured caller descriptors, across three SDK32 optimization profiles. All 228 entries passed. Each of eight intentional C changes failed the runtime check at all three profiles. Native coverage is limited to the recovered functions and defined output fields. It does not establish aliasing safety across separately declared caller types.
- The tools checkout and isolated sibling overlay each passed seven fresh tests. The earlier speed control that triggered a compiler warning was superseded by a sign inversion that compiles and fails at runtime. Shared checks passed and 11,106 existing helpers and fixtures were fingerprinted. Earlier broad suite results were reused.
- The private build and ordinary production Make each compiled one owner. All 1,454 other objects and all 5,947 other named functions remained fixed. The full ELF agreed with an independent link and byte prediction, with no exclusions. The 588 changed bytes comprise 586 code bytes and 2 metadata bytes. All 189,088 protected data bytes across 720 owners stayed exact. Both installed copies of the replay verified the production image and inputs again.

## Checkpoint

The production recount gives **4,996 / 5,527 (90.39%)** overall and **4,323 / 4,854 (89.06%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. There is no address drift. Of the 531 remaining differences, **255** more matches would reach 5,251 at the current denominator.

The private evidence lives under `conker/build/game-next-function-15151a38-n396-private`. The test module is `tools.tests.test_game_spray_emitter_15151a38_match`. The replay requires the local frozen inputs.

- Production ELF SHA-256 `6be2cb049f35d43bfc2fe150714715a01b2311f801c8cc27e1e5ca68328d39a0`
- Private evidence archive SHA-256 `56a939c82c994f90323c60a8aa6ae97b9657cf0090af6fb480a3f8220f09c557`

Next, inspect the adjoining `func_15151670` placeholder. Its current 242-word slot has 231 different words. Keep all private candidates uncredited until verified.
