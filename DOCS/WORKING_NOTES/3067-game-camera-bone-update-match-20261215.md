# 3067. Camera-relative bone update

2026-12-15 · Game · `func_15036310` · direct C match

The three-instruction placeholder in [generated_637C0.c](../../conker/src/game/generated_637C0.c)
now implements the complete 149-instruction update. The 596-byte body starts
at ROM `0x637C0` and ends just before `0x63A14`. Three zero words fill the
slot up to `0x63A20`. The frame is 120 bytes. No guard rows were added.

## Interface and arithmetic

The sole direct caller, [func_150345E4](../../conker/src/game/generated_61490.c),
passes zero, an actor slot, a bone number and zero. It updates bone 9 at
`0x150346C8`, then bone 4 at `0x150346DC`. The corrected four-argument
declaration returns `void`. Rebuilding this caller through the assembly
processor and table-aware padder reproduced its original object exactly.

The target skips a null matrix block. Actor records are 812 bytes apart.
The matrix pointer needs a cast before indexing because each matrix uses
64 bytes and the SDK field's declared pointee occupies 580. The last row
supplies the eye coordinates. For a nonzero rotation flag the X and Z
direction components become Z and negative X. Two cross products supply
the up vector for `func_150440A0`. After that call the routine reads the
live horizontal and vertical scales and updates the first three rows.

The earlier experiment that dropped four multiplications failed 88 of
256 signed-zero cases. Initializing the up vector after the optional
rotation keeps all 12 products in IDO's output. Saving the original X
component and keeping the cross products in matching operand order
restored the register schedule. The ordinary `-O2 -g3` profile suffices.

## Verification

- Rechecked the archived source, 16 layout and type checks and 50
  incompatible compilation results against the selected source hash.
  Both padding paths agreed with the independently assembled routine.
  Twenty GNU links covered five address layouts. All five relocation
  controls detected the intended changes.
- The five tests in `tools/tests/test_game_camera_bone_update.py` passed
  before and after installation in the embedded tools and a separate
  overlay. Each run covered 544 direct guest cases, 72 caller cases and
  544 native 32-bit inputs at both `-O0` and `-O2` with undefined-behavior
  checks. All 149 instructions ran. Four instruction mutations were
  detected. The controlled helper rewrote matrix contents and scales.
- The first native fixture faulted on an aligned SSE spill at `-O2`.
  Realigning the freestanding test entry fixed the fixture. Production
  code did not change for this issue.
- A separate connected run used the installed caller, target, matrix
  builder and square-root leaf. The ordered float32 model agreed for
  288 direct and 72 caller cases, including 180 matrix calls and 540
  square roots. Degenerate normalization remains outside this check.
- Both shared checks passed. Fresh fingerprints covered 11,339
  unchanged Python and JSON inputs. Broader unchanged tests rely on
  earlier results. The separate tools checkout was preserved.

## Production image

Ordinary Make rebuilt the two affected files. The production image,
private build, independent link and predicted ELF agreed byte for byte.
The only differences from the prior build were 487 instruction bytes
and 2 symbol-size bytes, 489 bytes total. All 1,454 other
objects, 5,947 other named functions, 56,612 patch rows, conversion rows
and 189,088 protected bytes across 720 owners stayed unchanged. Seven
image controls passed. The subsequent dry run scheduled zero compiles.

| Section | Exact | Address drift | Different |
| --- | --- | --- | --- |
| Total | 5,029 / 5,527 (90.99%) | 0 | 498 |
| Game | 4,356 / 4,854 (89.74%) | 0 | 498 |
| Init | 492 / 492 (100.00%) | 0 | 0 |
| Debugger | 181 / 181 (100.00%) | 0 | 0 |

Another 222 matches reach 5,251, the first whole-function count at 95%.

- Production ELF SHA-256 `40c5da8af50f5c115c444e577b0ddba304464360a4ae0721316ecc94d86aeb75`
- Private qualification archive SHA-256 `1bc886412c175549f7a67df236b7b337ffe4ec79c210ed5068defdf5d217589b`

The sampled PC-port draw-root output contains empty definitions for this
routine, its caller and its matrix helper. Its active build provenance
remains unverified. Host files, Release artifacts and saves were untouched.
Gameplay and hardware acceptance remain open.

## Next investigation

Inspect the 234-word slot for `func_150380C0` in `generated_64120.c`.
The caller `func_1503B708` and provider `func_15037698` match. The other
caller `func_150379DC` remains a separate 441-word slot with 420 differences.
