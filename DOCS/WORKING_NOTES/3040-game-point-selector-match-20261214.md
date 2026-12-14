# 3040. Point selection without replacement

14 December 2026 · Game · N400 · `func_1515080C`

The new body in [generated_17CAF0.c](../../conker/src/game/generated_17CAF0.c) replaces a three-word zero return. IDO reproduces all 324 instructions in the original 0x510-byte slot, from `0x1515080C` up to `0x15150D1C`. The previous build differed at 312 words. The frame is 288 bytes. The compiler profile, padding rules and all 450 existing guards for the file are unchanged.

## How the emitter works

[The matching caller](../../conker/src/game_161520.c) builds a 68-byte configuration and a 12-byte modifier. Its fifteen arguments provide the selector and scale tables, limit, optional modifier, flags, signed variant, transform, radius, channel and context. The emitter reuses the 124-byte request layout from `func_15150400`. It converts the 32-bit address returned by [the Init allocator](../../conker/src/init_3C40.c) to a byte pointer. A second build with this declaration reproduced the same machine code as the initial pointer-return experiment.

1. Allocate and clear one byte per table entry. Allocation failure returns immediately, before any random draw. Clamp the requested count to the table length.
2. Draw the angles and speed, project velocity and position, then apply the origin and randomized rotation, spread, vertical component and lifetime.
3. Draw a rank among the unused entries. Skip occupied slots without consuming a rank. Read the selector and scale from the same index. Mark that index used before attempting creation, so failure still consumes it. Equal values at different indices are independent choices.
4. Select the alternate effect and identity for this request. Pass the request to `func_1513264C`. A non-null modifier and successful creation trigger a copy of the supplied length to object offset `0x170`.

Keeping the flag terms separate reproduced the compiler's temporary register order. A block-local unsigned rank put the saved cursor at stack offset `0x68`. The code preserves the original signed count check and unsigned remainder operations. It assumes valid table lengths, count ranges and modifier storage. The original leaves some request bytes unspecified.

## Caller and provider evidence

| Original caller | Call address | Current build |
| --- | --- | --- |
| `func_150BE494` | `0x150BE608` | Placeholder |
| `func_150F1D10` | `0x150F1FF0` | Placeholder |
| `func_1513A24C` | `0x1513A468` | All 144 words match |
| `func_151D22B0` | `0x151D244C` | Placeholder |

The aligned scan found these four direct calls and no literal address words. Computed references remain possible. Guest runs used the matching caller from entry through the emitter's return and bounded setup windows for the other three. Only the matching caller supplies an active production call. The receiver has 19 calls to six providers and a high/low address pair for `D_800A5FF8`. The factory remains unmatched.

## Validation

- The baseline reproduced the complete padded object. Both padding routes agreed with a substitution of the original assembly. All 40 neighboring functions remained unchanged. Fifteen GNU links tested five layouts, including low-half carry boundaries. The checks rejected all 19 changed call bindings, two split pairs and a redirected data pair.
- Original, raw and padded code agreed for 238 cases each, including 64 caller cases, 112 using the original random routines, ten allocation failures and ten guest divide traps. The guest ran the original heading, trigonometry and copy helpers. Controlled factory results covered 684 successes and 334 failures on the original stream. All three streams agreed at 826 access boundaries, for 2,478 interrupted runs.
- Those cases visited 320 instructions. A separate forced occupancy inconsistency reached the three defensive wrap instructions in all three streams. The remaining instruction at `0x15150BD8` duplicates the branch-likely delay assignment. The unconditional branch and its delay slot skip that copy. The test checks the branch destinations explicitly.
- Native SDK32 runs used 114 vectors, including 32 caller packets, at three optimization levels with strict aliasing and undefined-behavior traps. All 342 entries passed and all 30 deliberate changes were detected. Native checks compare initialized fields. These are bounded function tests. Full gameplay and hardware behavior remain unverified.
- The embedded tools and an isolated sibling overlay each passed seven focused tests and the shared tools check. The checks compared 11,142 unchanged helpers and fixtures. Broader unchanged suites reuse prior results. All 358 existing changes in the separate tools checkout were preserved.
- Private and production Make each rebuilt one object. The other 1,454 objects and 5,947 named functions stayed fixed. Production matched the independently linked and predicted ELF without exclusions. Of 996 changed bytes, 994 were code and 2 were symbol metadata. All 189,088 protected bytes across 720 owners matched. Both tool setups verified the installed image.
- The sampled PC scene source still contains an empty body. Its role in the active host build is unconfirmed. No host files, Release artifacts or saves changed.

## Checkpoint

The production recount gives **5,000 / 5,527 (90.46%)** overall and **4,327 / 4,854 (89.14%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. Address drift is zero. Of 527 differences, 251 more matches would reach 5,251 with the current denominator.

The focused test is `tools.tests.test_game_point_selector_1515080c_match`. It uses frozen inputs under `conker/build/game-next-function-1515080c-n400-final`.

- Production ELF SHA-256 `6fb6dd6990f254f8e6fd67daa22277d5ec34df67902ff52d7967afd3ee846063`
- Private evidence archive SHA-256 `a01d5e9190dfe7800346db8c1dfa0fb3ccdadc45eee8651d3b436ded947d2620`

## Next target

Check `func_15154D80`. [Note 1996](1996-effect-actor-update-direct-match-20261102.md) described it as recovered, but the current source still returns zero and 435 of 451 words differ. The aligned ROM scan found two address words at offsets `0x23111C` and `0x231254` and no direct calls. These are the draw fields at `0x8008C65C` and `0x8008C794` in the 52-byte descriptor array `D_8008B4A8`. Kinds 87 and 93 both use mode 1. Both full entries match the original data. Their update callback is `func_15154C90`, which matches all 60 words.

The [list renderer](../../conker/src/game_1944C0.c) `func_151674F8` matches all 348 words. Its draw type is `Gfx *(*)(Gfx *, void *, s16)`. Start with the mode-one indirect call at `0x151677F8` and verify the returned display-list cursor and signed view. The second dispatcher call at `0x151678B0` is in the other mode. Private candidates remain uncredited.
