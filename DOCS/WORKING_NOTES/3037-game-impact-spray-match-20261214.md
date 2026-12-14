# 3037. Impact spray from a triangle

2026-12-14 · Game · [generated_17CAF0.c](../../conker/src/game/generated_17CAF0.c)

## Recovery

`func_15151670` replaces a three-instruction zero-return placeholder. It accepts a pointer to a 164-byte impact descriptor, a channel byte and a 32-bit context. The function returns no value. Its 242-word US slot spans ROM `[0x17EB20, 0x17EEE8)` and VA `[0x15151670, 0x15151A38)`. Before recovery, 231 words differed.

The aligned ROM scan found one direct caller and no address literals. [The caller in generated_E5E90.c](../../conker/src/game/generated_E5E90.c#L308) is `func_150B8F44`. Its entire 391-word slot matches. At VA `0x150B93F8` it passes the packet at stack offset `0x68`, the actor byte at `0xC` and the actor byte at `0x1`. The angle of the spray depends on the sign of the dot product with the supplied velocity. The caller negates the three displacement components before the call.

| Input offset | Use |
| --- | --- |
| `0x00`, `0x0C` | Position and supplied velocity |
| `0x18` | Nine signed halfwords passed to the triangle basis routine |
| `0x2C` | Radius for the two in-plane components |
| `0x30`, `0x38`, `0x40` | Gravity, threshold and speed base/range pairs |
| `0x48`, `0x4C`, `0x50` | Signed count, entry count and duration pairs |
| `0x54` through `0x7B` | Request mode, motion bytes, alpha range and factory arguments |
| `0x7C`, `0x9C`, `0xA0` | Render record, two motion halfwords and the last request word |

The emitter stops before drawing any random values if `func_15144E80` fails. Otherwise it normalizes three vectors in place. It reverses the normal only when the dot product is strictly negative, then scales it by 1,000. Each iteration projects a random radius and byte angle onto two axes, adds the scaled normal and multiplies each resulting component by the sampled speed. The factory receives the 28-byte request and 32-byte motion layouts recovered in [Note 3036](3036-game-spray-emitter-match-20261214.md).

## Checks and limits

- All 242 instructions compile directly from C with a 272-byte frame and 16 call relocations to seven providers. Both padding paths and original-code substitution agree. Forty neighboring functions, all 449 existing word patches, the Makefile and conversion rows are unchanged. Fifteen independent GNU links across five layouts agree. All 16 wrong-binding controls failed as intended.
- The original, raw and padded forms ran 136 cases each, including 24 cases that start at the original caller's packet setup at `0x150B9240` and end at `0x150B9400`. The tests exercised 241 instructions. A byte plus one cannot reach zero, so the alpha divide trap at `0x15151888` remains unreachable. Six other divide traps and four bounded loop prefixes were checked. The harness compared 2,376 interrupted executions at 792 memory access boundaries.
- The guest ran the original normalization, dot product, projection, angle lookup, random routines and effect factory. The factory saw 154 successful and 76 failed allocations across the original cases. The test supplied controlled basis vectors and modeled allocation and copying. It did not execute the earlier collision trace or the complete caller.
- The native SDK32 tests replayed 61 vectors, including 12 original caller packets, with separate translation units, strict aliasing and trapping undefined-behavior checks. All 183 entries passed over three compiler profiles. Eight deliberate changes to the recovered C failed the runtime check at all three profiles. Native tests cover the emitter with bounded helpers and defined output fields. They do not establish alias safety for every caller type or visible gameplay behavior.
- The tools submodule and isolated sibling overlay each passed seven fresh tests. Both ran the shared tool check. A fresh comparison covered 11,115 helpers and prior fixtures. Earlier broad suite results were reused. The real sibling's 358 pre-existing changes were preserved.
- Private and ordinary production Make each invoked IDO once. All 1,454 other objects and 5,947 other named functions stayed fixed. The independent link and full ELF prediction agreed with production without exclusions. The 740 changed bytes comprise 738 code bytes and 2 metadata bytes. All 189,088 protected data bytes across 720 owners stayed exact. Both tool copies rechecked installed inputs and the complete image.
- The sampled PC scene source still contains an empty function. Its use in the active host build is unconfirmed. The host checkout, Release and saves were untouched.

## Checkpoint

The production recount gives **4,997 / 5,527 (90.41%)** overall and **4,324 / 4,854 (89.08%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. There is zero address drift. Of 530 remaining differences, 254 more matches would reach 5,251 under the current denominator.

The evidence directory is `conker/build/game-next-function-15151670-n397-private`. The focused test is `tools.tests.test_game_impact_spray_15151670_match` and requires the local frozen inputs.

- Production ELF SHA-256 `2bdb1ff1b1addb6cae8b266f712f060e1363005f0045d03a56bc1f722ffdd923`
- Private evidence archive SHA-256 `69f0f4f5a4ab57af6cfd9d23375e485ba23a028b52191eddb53e7f752d5d68e3`

Next, inspect the adjacent `func_151511FC` placeholder. Its 285-word slot has 278 differing words. No private candidates count toward the total.
