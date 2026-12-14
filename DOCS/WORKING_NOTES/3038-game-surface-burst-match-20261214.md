# 3038. Surface burst and per-object motion

2026-12-14 · Game · [generated_17CAF0.c](../../conker/src/game/generated_17CAF0.c#L416)

## Recovery

`func_151511FC` now emits a burst from a triangle. The previous three-instruction stub returned zero. The caller passes a 116-byte descriptor, a channel byte and a 32-bit context and consumes no return value. The US slot spans VA `[0x151511FC, 0x15151670)` and ROM `[0x17E6AC, 0x17EB20)`. Before recovery, 278 of its 285 words differed.

The aligned scan found one direct call and no address literals. [func_150B9ED0](../../conker/src/game/generated_E7380.c#L119) sets the count base to 15 and the inclusive range to 10. It passes the packet at stack offset `0x70`, the mode and the tag at VA `0x150BA340`. Its full 291-word slot matches. The emitter exits if the triangle basis fails. Otherwise it normalizes the three axes, flips the normal when the dot product is negative and scales that normal by 1,000.

| Input offset | Use |
| --- | --- |
| `0x00`, `0x02` | Signed count base and range |
| `0x04`, `0x10`, `0x1C` | Position, supplied direction and nine triangle halfwords |
| `0x30`, `0x34` | Radius and four request header bytes |
| `0x38`, `0x3C` | Lifetime and size pairs. One draw sets both width and height |
| `0x44`, `0x48` | Request flags and alpha pair |
| `0x4C`, `0x54` | Gravity and speed pairs |
| `0x5C`, `0x60`, `0x64`, `0x68` | Two request bytes, resource, extra parameter and two request halfwords |
| `0x6C`, `0x70` | Cached motion field and horizontal drift spread |

[The factory](../../conker/src/game_169510.c#L409) accepts the 88-byte request, the address of `D_800A4AA0` in a 32-bit slot, kind `0x19`, setup `0x17`, a two-bit variant and the remaining parameters. Only a successful return receives the 32-byte motion record at offset `0x110`. The code leaves request bytes 6–7 and 72–83 untouched, as in the original instructions. The guest checks these retained bytes. Native checks read only initialized fields. Explicit temporaries preserve the order of random draws on native compilers.

## Verification

- IDO emitted all 285 words with the original 328-byte frame. The owner matched the object built by substituting original assembly, including both padding checks. All 40 neighbors and the owner's 449 existing guard rows stayed fixed. The emitter uses zero guards.
- All 23 calls to eight providers and the high and low relocations for the table matched. Fifteen GNU links agreed across five layouts, including the signed low-half boundary. The tests rejected 23 redirected calls, both split table bindings and a coherently redirected table.
- Original, raw and padded code agreed on 128 guest cases each. These included 24 caller setup cases and 60 cases running the two original random routines. The guest covered 284 of 285 words. The unused divide trap at `0x15151508` follows a divisor in the range 1 through 256. Two count-range traps and four bounded prefixes exercised exceptional inputs. The three streams also agreed across 818 interrupted memory accesses each.
- The guest ran the original normalization, dot product, projection, angle lookup and factory. The factory saw 308 successful and 152 failed allocations in the original runs. The harness modeled the triangle basis, allocation, copies and secondary factory helpers. It executed the caller's setup window only.
- The SDK32 harness ran 61 vectors, including 12 caller descriptors, in separate translation units at three optimization levels with strict aliasing and trapping undefined-behavior checks. All 183 entries passed. All 24 runs with deliberate source changes failed as intended. These checks cover the emitter with controlled helpers. Full native caller behavior, hardware execution and visible gameplay remain unverified.
- The embedded tools and an isolated overlay of the sibling tools each passed seven focused tests and the shared project check. The comparison covered 11,124 unchanged helpers and fixtures. Prior broad suite results were reused. The separate tools checkout retained all 358 existing changes.
- Private and ordinary production Make each compiled the owner once. The other 1,454 objects and 5,947 named functions stayed fixed. Production matched the independent reference link and complete image prediction without exclusions. The 942 changed bytes comprise 940 code bytes and 2 metadata bytes. All 189,088 protected data bytes across 720 owners stayed exact. Both tools setups rechecked the installed source and image.
- The sampled PC scene source still has an empty body. Its use by the active host build is unconfirmed. The PC checkout, frozen Release and saves were untouched.

## Checkpoint

Production gives **4,998 / 5,527 (90.43%)** overall and **4,325 / 4,854 (89.10%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. Address drift is zero. Of 529 remaining differences, 253 more matches would reach 5,251 under the current denominator.

The focused test is `tools.tests.test_game_surface_burst_151511fc_match`. It requires the frozen inputs in `conker/build/game-next-function-151511fc-n398-private`.

- Production ELF SHA-256 `e94f3be0391a4288f280c139747e214131f5809eff11b9bd948bfd1d56310023`
- Private evidence archive SHA-256 `249295f1e47b76d8b45e2f95b3e556b3cb0db895267de180b2f47eeac9324ea9`

Next, inspect `func_15150400` in this file. Its 259-word slot has 242 differing words. All private holds remain uncredited.
