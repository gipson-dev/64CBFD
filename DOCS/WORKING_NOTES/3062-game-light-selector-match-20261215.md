# 3062. Light selection and ambient history

2026-12-15

[`func_1515D914`](../../conker/src/game/generated_18A8F0.c#L171) now matches all 601 words at `0x1515D914` through `0x1515E277`. This replaces a zero-return placeholder with 589 differing words. The production recount adds one Game match.

| Section | Byte-exact C | Address drift | Still different |
| --- | ---: | ---: | ---: |
| Total | 5,024 / 5,527 (90.90%) | 0 | 503 |
| Init | 492 / 492 (100%) | 0 | 0 |
| Game | 4,351 / 4,854 (89.64%) | 0 | 503 |
| Debugger | 181 / 181 (100%) | 0 | 0 |

The current denominator requires 5,251 matches for 95%. **227 more** reach that threshold.

## What the selector does

The selector samples the base color and optional secondary and environment colors. With history enabled it gives the prior RGB sample three quarters of the weight unless flag 8 requests an immediate update. It filters the light list by view and channels, ranks eligible nodes by squared distance, and keeps list order for ties. It writes the optional count and node outputs, builds per-view light packets and returns the advanced display-list cursor.

The [earlier experiment](986-game-light-selector-candidate-fitting-and-connected-frame-witness-20261005.md) identified a stack dependency. A directional light reuses the most recent positional distance. If the first eligible light is directional, retail reads the word 132 bytes below the caller's stack pointer. The 312-byte frame places that word at `180(sp)`. Initializing it to zero changes selection in a measured case. [The viewport renderer](3061-game-viewport-renderer-frame-match-20261215.md) now supplies the original frame. Shifting that frame by 32 bytes reproduces the failure.

**Native portability limit.** A first directional light can read an indeterminate local in C. The guest tests seed that word explicitly. The native tests cover defined inputs. A future host implementation needs an explicit model for this state before relying on directional-first behavior.

## Callers and providers

| Original caller | Frame in bytes | Call address | Production check |
| --- | ---: | --- | --- |
| [`func_1502CCFC`](../../conker/src/game/generated_58F80.c#L685) | 336 | `0x1502D1C4` | Full slot matches. Correcting the light-data and node-output pointer types left the entire object byte-identical. |
| [`func_150311C4`](../../conker/src/game/generated_5D2C0.c#L498) | 280 | `0x150315D0` | Original call and delay slot verified from the ROM. The installed stub lacks this call and differs in 468 of 474 words. |
| `func_1510B9D0` | 152 | `0x1510BCA4` | Full slot matches. Connected tests exercise the original stack displacement. |
| `func_151462C8` | 72 | `0x15146494` | Full slot matches. |

All three providers match their complete slots. The selector calls `func_1515E278`, `func_1515E43C` and [`func_1515EC78`](3060-game-light-packet-match-20261215.md) at byte offsets 76, 140 and 2,036 respectively.

## How the match was checked

- The [US recipe](../../conker/Makefile#L475) keeps the no-unroll profile for the existing shader and takes only the selector from a second IDO compilation with normal loop unrolling. The padder uses its existing `--function-object` support. All 34 neighboring slots stay fixed.
- The unguarded selector emits **516 of 601 words** directly after address binding. The other **85** expected-word checks account for stack spills, the independent rank reset and flag test, the associated branch distances, scratch-register assignments and a reload order. The checks leave all 15 relocations intact. No words are inserted or removed. Six stale-input controls failed as expected.
- Twenty GNU links across five layouts verified relocation binding. The original assembly substitution, independent prediction, private Make and ordinary production Make agree on the complete ELF. Seven deliberate byte changes were rejected.
- The production change covers 1899 code bytes and 2 symbol-size bytes. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes across 720 owners stayed fixed. The conversion tables are unchanged. The subsequent dry run scheduled zero compiles.
- The [selector tests](../../tools/tests/test_game_light_selector_candidate.py) compared each of four compiler outputs with retail in 17,410 cases, including 168 initial-distance cases per profile. The raw production C and retail each reached 599 words. The two remaining retail instructions at `0x1515DC50` and `0x1515E078` have no reachable entry. The complete linked comparison includes both.
- The 16 connected comparisons and 384 native cases include the three historical compiler profiles and the experimental native fixture. The recovered C contributes four connected comparisons and 192 native cases. The focused checks passed again after installation in both the embedded tools and an isolated tools copy. Shared checks passed in both environments. The standalone checkout kept its local changes.

The sampled host output still contains empty stubs. Its active build provenance remains unverified. No port files, Release artifacts or saves changed. This result establishes binary and fixture behavior. Visual and hardware acceptance remain open.

## Next step

Recover `func_150311C4` from its original 280-byte frame. Verify the call at `0x150315D0` and its delay-slot store before testing it with the selector. Neither that caller nor `func_1515E544` receives credit here.

Private evidence is under `conker/build/game-next-function-1515d914-n422-private`. Production ELF SHA-256 is `2c7845531f43e892d51eaf06dade78e80a78b70637c78232005474d2d74587bc`. The pre-installation archive SHA-256 is `88db9d4e8aca509f65ad2195e300075e0166d8cfe7a2337cda3f910aef560d1e`.
