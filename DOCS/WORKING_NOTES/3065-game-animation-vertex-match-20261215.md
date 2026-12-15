# 3065 - Animation vertex history `func_15036570`

## What changed

The three-word placeholder in `conker/src/game/generated_63A20.c` now updates
vertex zero and a three-component history. The US function occupies
`0x15036570` through `0x150368C3` (ROM `0x63A20` through `0x63D73`).
Previously 197 of its 213 words differed. The linked function matches all
213 words. IDO emits 204 of them directly.

The actor stride is `0x32C`. The animation ID is an unsigned halfword at
`+0x84`. The frame is a float at offset 8 in the state reached through
`+0x2D0`. The alternate source helped identify the branches. The US loads
and stores establish the widths and the signed coordinate interpretation.

| Animation | Anchor path | Weight on the midpoint path |
| --- | --- | --- |
| `0x3E`, `0x41` | Always | Unused |
| `0x138` | Frame at least 36 | 1.0 |
| `0x139` | Never | 1.0 |
| `0x3D`, `0xD9` | Frame above 21 | 1.0 above 7, otherwise 0.7 |
| Others | Never | 0.7 |

The anchor path transforms `(-7, -17, -7)`. The midpoint path averages
vertices 2 and 3, applies the second matrix, and moves each previous
coordinate toward the result. It truncates to a signed halfword before
reading the position back for vertex zero. `D_80097D80` holds the default
weight. Both paths call the 40-word `func_150A7960` with seven arguments.

The vertex table `D_800C3FC0` and history `D_800C3FC4` start just four
bytes apart. History for slot zero overlaps the next table entry. The
caller rejects positive slots. The guest tests keep the actual addresses,
including the overlap. Slots 1 and 3 exercise indexing in isolation.

## Compiler and relocation checks

The earlier array-indexed form produced 207 words. Computing the history
address in guest bytes with the six-byte stride and expressing the delta
separately recovered the 96-byte frame, both call sites and all 213 words.
The original three-stage Make recipe and IDO 5.3 profile are unchanged.

The remaining differences form a closed register rotation for the three
prior coordinates. Each row changes one conversion destination and both
of its uses. Indices start at zero.

| Axis | Compiler | Retail | Conversion, subtraction, addition |
| --- | --- | --- | --- |
| X | `f2` | `f12` | 152, 157, 160 |
| Y | `f12` | `f14` | 155, 167, 170 |
| Z | `f14` | `f2` | 158, 176, 179 |

The nine expected-word checks preserve all 12 relocations. They add and
remove no instructions. The original 56,603 patch rows remain intact.
The assembly and layout padders agree. An independently assembled retail
substitution produces the identical padded object. The adjacent caller
and owner data pools are unchanged. Twenty GNU links covered the retail
layout and four rebases. All 12 relocation probes and 18 stale patch
controls detected their intended changes.

## Behavioral checks

- `tools/tests/test_game_animation_vertex.py` compares the unpatched owner
  with retail using the linked transform. The 288 cases cover both stack
  phases, frame thresholds and adjacent float values, a negative frame,
  zero and NaN. All 213 target and 40 transform instructions ran. Memory,
  ordered accesses and all seven call arguments agreed.
- The native 32-bit SDK harness passed the same 288 inputs at both
  `-O0` and `-O2` with undefined-behavior checks. It uses separate native
  tables and compares the helper inputs, signed history, vertex output
  and untouched halfwords. All six guest mutations were effective.
- The caller is still a placeholder. Its original ROM instructions supplied
  the matrix and null-pointer checks at the call site `0x15036A9C`.
  The extended 192 executions also verified the RGB writes to five vertices
  and the first display-list call on the successful path. Two overlapping
  destination cases and 229 guest memory access prefixes agreed. These
  checks cover a window of the caller, leaving its full recovery open.
- The five tests passed before and after installation in the embedded
  tools and an isolated overlay. Both shared tool checks passed. Fresh
  fingerprints covered 11,337 unchanged Python and JSON inputs. Earlier
  broad suites were reused. The standalone tools checkout was left intact.

## Production and progress

One ordinary production IDO invocation rebuilt the owner. The private
Make image, independent retail substitution, predicted image and production
ELF agree without exclusions. The image length stayed fixed. Of 649
changed bytes, 633 are in the function and 16 are symbol and string
metadata. The target size changed from 12 to 852 bytes. `D_800997FC` and
`D_800AA81C` exchanged symbol order without changing their values.
All seven image controls detected the injected changes.

The other 1,454 objects, 5,947 named functions, all conversion rows and
189,088 protected bytes across 720 owners stayed fixed. The readiness
check scheduled zero compiler invocations.

| Section | Exact | Address drift | Different |
| --- | --- | --- | --- |
| Total | 5,027 / 5,527 (90.95%) | 0 | 500 |
| Game | 4,354 / 4,854 (89.70%) | 0 | 500 |
| Init | 492 / 492 (100.00%) | 0 | 0 |
| Debugger | 181 / 181 (100.00%) | 0 | 0 |

The 95% threshold is 5,251 functions. Another 224 matches are needed.

- Production ELF SHA-256 `809641ac50a915d986e3cadb20cd1714f529af4b1289c936c319af7a31044246`
- Private qualification archive SHA-256 `2e6732e67a81d61be7eb9bc9e58bdd51811102122c934ed39823a09fb35ab3b9`

## Next function

Recover the 235-word `func_150368C4` in the same file. The sole direct
caller `func_1502BAD0` and all four providers now match. Preserve the
128-byte frame, early returns, color writes, matrix selection, light replay
at `0x15036AF0` and display-list cursor. The nearby `func_15036310` has two
calls from `func_150345E4` and one provider, `func_150440A0`.

The sampled PC-port draw-root output contains empty definitions for this
function and its caller. That snapshot does not establish the active host
build. No host files, Release artifacts or saves changed. Gameplay and
hardware behavior remain unverified.
