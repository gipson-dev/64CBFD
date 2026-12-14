# 3035. Surface effects on nearby hits

2026-12-14 · Game · `func_15150D1C` · [generated_17CAF0.c](../../conker/src/game/generated_17CAF0.c)

## What changed

The zero-return placeholder is now a void function that emits an effect only after a successful trace, a passing zone check and a strict comparison against the descriptor's limit. An equal result fails. The US slot spans ROM `[0x17E1CC, 0x17E440)` and VA `[0x15150D1C, 0x15150F90)`.

The 48-byte input holds a base count and range at `0x00`, the origin at `0x08`, two signed angle pairs at `0x14`, the threshold at `0x1C`, a scale pair at `0x20`, a duration pair at `0x28` and an effect kind at `0x2C`. The two remaining arguments carry the channel byte and a 32-bit parameter.

One integer draw chooses the number of attempts. Each attempt draws two angles, generates a direction of length 100 and passes the origin and direction to `func_150AC9C0`. Its original assembly can write nine signed halfwords for three triangle vertices, three separate hit coordinates, a floating result and the zone index. The recovered emitter forwards the triangle and coordinates to `func_151D9B8C`. It consumes scale, alpha (100 through 255) and duration draws only on qualifying hits. Range endpoints are inclusive.

As in [Note 3034](3034-game-point-effect-emitter-match-20261214.md), IDO emits the verified draw order from argument expressions. Native compilers receive explicit scale and alpha draws before the duration expression. The two macros are local to the function. Declaring the counter before the direction vector reproduces the stack offsets without padding variables.

## What remains disconnected

| Original caller | US call site | Setup exercised |
| --- | --- | --- |
| `func_15136C3C` | `0x1642F4` | 12 to 15 attempts, kind 0 or 1 |
| `func_151CFA4C` | `0x1FD41C` | 15 to 21 attempts, kind 2 |

Both callers still return zero in the production ELF. The trace slot also contains placeholders at its entry and eight internal labels. The tests use the original caller setup blocks through return from the emitter, with seeded inputs. They model the trace, direction and effect factory. The original zone check and both random routines ran in the guest. The SDK32 runs replayed descriptors captured from the original blocks. No native C caller was substituted for a missing implementation.

This match adds one function. It cannot establish a visible effect in the current build. The sampled PC scene source still has an empty stub and its use in the active host build is unconfirmed. The host checkout, Release and saves were untouched.

## Verification

- All 157 instructions match directly from C, with a 208-byte frame, ten call relocations to six providers, no alignment words and no new guards. Both padding paths agreed. All 40 neighbors and 486 existing owner guards stayed fixed. Fifteen GNU links across five address layouts agreed, and ten incorrect call bindings were rejected.
- The guest harness ran 234 cases against the original, compiler and padded forms for 702 executions. It covered every instruction, 32 caller cases, 112 cases with original random routines and 228 access stopping points across the three forms. Eight software breaks and two bounded negative-count prefixes were guest-only tests.
- The SDK32 harness ran 112 vectors at three optimization settings. All 336 runs passed, including 16 caller-derived vectors per setting. All 24 deliberately changed builds failed the checks. Both tools environments passed their seven focused tests.
- The independent substitution link, complete prediction, private Make build and ordinary production build agreed. The change covered 453 code bytes and 2 symbol-size bytes, 455 bytes in total. No bytes were excluded. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes across 720 owners stayed fixed. The Makefile, patch table and conversion records were unchanged.

Production ELF SHA-256 `c00de90ea8a0cbf9f8d16d24e95c21f9f94098d93adc1e9744c5249afca35990`

Private pre-install archive SHA-256 `122ea450118d93bc8dc88a3c2cdcba6d2e0056a6ec07208ed07cea92bf4e17d0`

## Next step

The production recount reached **4,995 / 5,527 (90.37%)** overall and **4,322 / 4,854 (89.04%)** Game. Init and Debugger remain exact. Address drift is zero. Of 532 remaining differences, **256** more matches reach 5,251 and the 95% goal.

Check `func_15151A38` in the same file next. The original `func_151CFA4C` calls it immediately before preparing the surface emitter. The current void stub differs in 192 of 205 words.
