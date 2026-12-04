# Player-status setter recovery and guarded match

Date: 2026-12-04. Target: `func_15085710`, `generated_B21B0`.

The complete twelve-case status updater replaces its zero-return placeholder.
Retail occupies `0x15085710..0x150859AC` (167 words, 668 bytes), prepared ROM
`0xB2BC0..0xB2E5C`, with no stack frame. Semantic C emits 166 words. Six
expected-word guards and one restored retail return-delay NOP reproduce every
retail word and binding. The original assembly remains in `conker/asm/B21B0.s`.
**Raw C is not directly byte-exact.**

The accepted production recount is **4,838 / 5,525 (87.57%)** overall and
**4,165 / 4,852 (85.84%)** in Game. Init remains 492/492 and Debugger181/181.
There is zero address drift and687remaining differences. The90% matching goal
requires4,973matches, leaving **135 more**. This function contributes one match;
it does not change the converted-function denominator.

## Recovered interface and record semantics

The interface is `void func_15085710(s16 slot, s16 field, s32 value)`.
Retail stores both incoming full words at `sp+0` and `sp+4` before narrowing
their low halfwords. Slots at least255 and selectors outside0..11 perform no
status update. Negative slots pass the retail signed comparison; they are
qualified only with explicitly backed guest memory. Known callers ignore V0;
its incidental pointer or scratch bits are not a return contract.

Records have stride28, based at `D_800D2138`. The original field labels remain
available as offset views. A typed24-byte field structure follows the
four-byte record header; update cases retain retail's biased address shape.

| Field | Offset from record | Operation |
| --- | --- | --- |
| 0 | `+4`, word | Assign value. |
| 1 | `+8`, word | Assign value. |
| 2 | `+0xC`, signed byte | Assign value; mode bit0 forces6. |
| 3 | `+0xC`, signed byte | Add, truncate to byte, reload signed, cap at100. |
| 4 | `+0xC`, signed byte | Subtract and truncate only when mode bit0 is clear. |
| 5 | `+0xD`, signed byte | Assign value. |
| 6 | `+0xD`, signed byte | Add, truncate to byte, reload signed, cap at99. |
| 7 | `+0xD`, signed byte | Subtract, truncate to byte, reload signed, floor at0. |
| 8 | `+0xE`, unsigned byte | Assign value. |
| 9 | `+0x10`, word | Assign value. |
| 10 | `+0x10`, word | Add when either `D_800BE616` or `D_800E0C20` is zero. |
| 11 | `+0x10`, word | Subtract with32-bit wrap, then floor the signed result at0. |

Truncation precedes the signed byte clamps:127+1 becomes-128. The C updates
use unsigned32-bit arithmetic before narrowing, preserving retail wrap without
native signed-overflow assumptions. Case11 preserves the retail store before
its branch, and the second store on the nonnegative path.

The shared declaration and local declarations in `generated_B3020.c` and
`generated_20AE20.c` now agree on the second signed-halfword selector. All25
prepared direct calls,13caller functions and10owners were audited. The
handoff's five legacy caller paths incorrectly included `src/game/`; the
corrected census pins the actual `src/game_*.c` paths without changing the
historical handoff.

## Bounded normalization and shared switch pools

Only one instruction packet differs in shape. The compiler emits
`jr ra; sw t9,12(v0)`; retail emits `sw t9,12(v0); jr ra; nop`. The store does
not modify the return register. Under immutable instructions, no PC observation
and quiet mapped RAM, both perform the same store and return. Four branch
displacements grow by one across the inserted NOP. All conditional destinations,
delay words and relocation bindings are checked through the source-to-retail
index map. No arithmetic, register allocation or extra C side effect is used.
Raw fault PC/delay-state identity is not claimed; normalized emitted code is
literal retail and is tested at access boundaries.

The setter adds the48-byte `jtbl_8009D970` before the getter's existing32-byte
`jtbl_8009D9A0`. The compact pool grows32->80bytes. All12setter targets, seven
getter targets and four alignment bytes are checked. The Make binding changes
fromD9A0 toD970; the getter's compact LO addend grows by48. This is explicitly
qualified as `D9A0 == D970 + 0x30`, including HI/LO carry boundaries.

Six other raw neighbors remain identical. Both complete padders equal an
independent before-C/original-setter-ASM reference after its getter's exact
two-relocation rebase. All seven linked neighbor bodies, both physical retail
tables and protected sections remain identical. The getter is never excluded
from the linked or whole-image audit.

## Validation and evidence

- Complete ABI compilation covers12profiles across10owners, including both
  existing mixed recipes in `game_33990` and `generated_B3020`. Caller code,
  bindings, all allocatable sections and normalized diagnostics remain fixed.
  Actual Make replays cover82stages and24compiler invocations. The production
  build repeats12compiles across those10owners; all712objects are audited.
- The independent full-RAM guest model runs13,661cases across four streams
  (54,644executions), reaches all167retail words, and checks original argument
  homes, signed widths, negative backed slots, upper-word patterns and
  status/home/flag aliases.75literal access-prefix triples and39table-backing
  faults qualify normalized instruction behavior.
- Native32 runs34,824cases per profile at O0/O2/O3/LTO (139,296calls), with
  undefined-behavior traps, direct and typed-pointer calls, full object-byte
  canaries,14SDK layout/width pins, two rejected bad-layout compiles and six
  detected semantic mutations. Native field-label arrays are disjoint typed
  objects; biased updates address actual record subobjects. Physical overlapping
  labels, negative slots and incoming-home aliases are guest-only domains.
- All25original JAL/delay windows run384cases each:9,600boundary cases and
  28,800executions. Delay results are independently checked before the callee
  model. Complete original parent-function execution is not claimed.
- Every166raw word has a negative relation control. Both padders reject12
  changed guarded preimages and expose320unguarded edits;34binding controls
  remain visible through68emissions,12injected guarded bindings reject, and
  99shared-pool byte/R32 corruptions are detected.45GNUlinks and1,920rebased
  executions cover both tables at original and low halves0/7ff8/8000/fff8;
  25independent original-getter links retain every getter word. Eleven literal
  image corruptions are rejected by the production whole-image gate.
- Independent linked prediction permits only541code bytes and two function-size
  bytes (12->668):543changed bytes, zero exclusions or metadata permutations.
  All5,948other named functions and189,088protected data bytes across720owners
  remain fixed.
- Fresh pre-install, installed and committed target suites run in the primary
  and isolated sibling tools import namespaces. Both padder APIs run in each
  namespace; actual Make shell commands retain the consumer's fingerprinted
  compiler/processor/padder paths. Shared `tools-check`, production recount,
  retained-ID scoped Graphify reconciliation, tools-first local commits,
  immutable banks and six effective drift controls complete custody.

The existing CRLF warnings from `structs.h` are unchanged and qualified; the
shared structure header is not reformatted. One tool-disabled Claude packet
review timed out at240seconds without an answer; no independent advice is
claimed and no retry or account/provider change was made.

The sibling host path has no available source checkout for this recovery.
This note establishes N64 decomp qualification, with no host build, launch,
save edit or gameplay acceptance. The real dirty tools sibling and frozen
Release remain preserved. No push is performed.

Private evidence is under
`conker/build/game-player-status-setter-15085710-n214-private/`: the baseline and
qualified-input banks, corrected census, object/ABI/Make/image/guest/native/
caller/boundary receipts, phase suites, production audit and final checkpoint.
The committed bank and final custody audit pin all current input hashes.

Selected raw owner SHA-256:
`2f29eacd054c03e840b3574adcbd8c62147502c69cf7163e51bba4ca240f9ce9`.
Padded owner SHA-256:
`b3f58c204ecc6c5d117aae9e92ce7523a7771ee4c9ea8dcda02c8a4220f2c801`.
Predicted ELF SHA-256:
`a87bb75dde3ce1b83c1cee9f12b4cea96742b8a3c7b3fc9fee48ba1f2115206d`.

## Next work

- [x] Recover and qualify the full setter, widths, callers and shared getter pool.
- [x] Adopt, recount, document and commit after the phase gates above.
- [ ] Select the next ordinary remaining Game routine after committed custody.

Keep the90% goal active. Preserve the parked scene-provider transition,
shared pools, handwritten/math exclusions, existing historical evidence,
private inputs and frozen host Release.

## Old-build cleanup

Round11 losslessly compressed17,241independent working outputs in20fully
audited closed task/replay roots. A second read verified all paths, hashes,
mtimes and single-link status. It reclaimed1,522,396,241allocation bytes; the
recorded cleanup rounds now total12,722,249,758bytes (11.849GiB). Zero bytes
were deleted. Frozen, qualified and baseline directories, hardlinks, symlinks
and active outputs were excluded. Exact receipts are in
`build-cleanup-20261204-round11/` and `old-build-cleanup-audit.json`.

Baseline consumer: `ad916ff0c07dc47e0c1bcd672f7af994731c4b08`.
Baseline tools: `c951c7b60d3cf71220388c23ea080d1e69f9b99f`.
Selected source SHA-256: `6e5af8e10a22ee0ba4704b3f3a7d0507c877fe30fdd7ca8964b61a37f612abb8`.
