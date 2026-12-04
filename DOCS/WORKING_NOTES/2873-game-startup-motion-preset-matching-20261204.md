# Startup motion preset matching - 2026-12-04

`func_1500E8C0` now replaces its zero-return placeholder and obsolete commented
draft with complete semantic `void(void)` C in `conker/src/game_3BA70.c`.
Production matches all **120 words / 480 bytes**, frame **0x90**, with **48
expected-word and relocation guards** for a closed initialization schedule.
There are no inserted or omitted words. This is a guarded match: the raw C
matches 72 words directly, not all 120. The 48 changed words permute the same
complete instruction/binding multiset; no behavior is supplied by extra words.

Fresh production totals: **4,848 / 5,525 (87.75%)**, Game **4,175 / 4,852
(86.05%)**, Init 492/492, Debugger 181/181, zero address drift and 677 different.
**125 more** matches are needed for the active 90% target, 4,973. Conversion
inventory rows, layout and compiler profiles remain unchanged.

Retail VA **1500E8C0..1500EAA0**, ROM **3BD70..3BF50**. Original assembly stays
in `conker/asm/nonmatchings/game_3BA70/func_1500E8C0.s`. The callback initializes
two channels, fills an 80-byte motion descriptor, submits it with flag one and
starts sound 0x61F. The sound position is 52 in scene six and seven otherwise.
All 12 audio arguments, including the func_1000EF40 callback address, retain
their measured widths and values.

The complete original Game edge census has no direct incoming call or external
interior edge. Its aligned entry literal is at ROM 227854, VA 80082D94, slot one
of `D_80082D90`, whose shared type is a void(void) callback table. The original
parent func_1500E470 dispatches through this table and ignores the result before
reloading the next call's argument. This supports the recovered void(void)
interface; no caller or shared function declaration is changed.

The local descriptor has all 80 bytes accounted for by typed fields, with known
position/velocity names and offset names for unknown fields. The copy provider
func_15189900 keeps its existing canonical MotionEffectDescriptor15189900 type
and implementation. Its only read of the incoming descriptor is through memcpy.
The alignment-compatible pointer conversion therefore exposes object bytes,
without reading the source through an incompatible typed structure lvalue.
Separate native32 translation units test that exact interface. No provider
recovery or extra matching credit is claimed.

`D_80096210` is recovered as f32 in `variables.h`, agreeing with the original
lwc1/swc1 and float literal storage. A source-wide C/header check finds no other
live C use. The former integer declaration forced an extra bit-copy load/store
pair. A private float header copy removes it before the declaration is adopted.
Only that declaration line changes; existing header line endings and unrelated
declarations remain intact. The neighboring globals at 6214/6218/621C already
have float declarations. The Z velocity remains an actual 900.0f-positionZ
subtraction, rather than a folded 500 literal that shortened the routine.

Source experiments reached the correct length/frame/register allocation but
left independent instruction scheduling. One tools-disabled, packet-only
Claude review proposed bounded assignment-order checks; Codex measured them
independently and did not obtain a direct match. A failed private literal-edit
probe is retained with diagnostics; it never entered production. The final
source uses no volatile trick, instruction substitution or assembly body.

The 48 guards affect only the straight-line descriptor setup, offsets 0x74
through 0x15C. Calls, control flow, saved RA and frame stay literal. Both padders
reject corrupted expected words and relocation bindings: four effective guard
controls. All **48,062 existing rows / 7,005,673 bytes** of guard history remain
an exact prefix; only this target's 48 rows are appended. An initial private CSV
rewrite normalized missing trailing fields; it was corrected and fresh suites
rerun before installation. Historical v1 receipts/ledger are retained separately.

Both default O2/g3 and the existing reset's no-unroll profile preserve all **five
owner neighbors** and literal pools. The override still applies only to
func_1500E5C0. Generic and generated complete padders equal independent original
target substitution, including allocation metadata. The generated-pad reference
master reconstructs all six owner slots from the fingerprinted prepared ROM.
Raw register metadata changes GPR A300CFFE->A300FFFE and CP1 50550->70555. Added
GPR12/13 and F0/F2 occur in retail; F17 is unused caller-saved allocation
bookkeeping. This is explicitly audited, not excluded. Padded metadata is fixed.

Independent guest tests cover **240 cases / 480 original-versus-raw executions**,
all **120 retail words**, all 80 payload bytes and complete return states. Cases
include both sound branches, signed-zero/subnormal/infinity/NaN payload bits,
and callee mutations of channel globals, coefficients and the later scene
selector. Raw instruction access order differs and is not called fault exact.
Original and both normalized padded targets agree across **720 executions** and
**156 literal fault-prefix triples**, including full RAM, registers, calls and
access traces. The original **12-word table-dispatch window** runs **120 cases /
360 executions**, covering zero-selector bypass, actual connected callback code
and the next call's argument reload. The full parent is not executed.

Native32 uses separate target/driver TUs, backed typed storage, a memcpy-only
provider, direct and volatile void callbacks and the complete descriptor bytes.
O0/O2/O3/two-TU LTO pass with UBSan trapping, **1,920 calls**. Six effective
semantic controls reject wrong channel mode, descriptor selector, provider flag,
sound position, numeric coefficient conversion and an early scene snapshot.
External providers are bounded contract stubs. Hardware FCSR/cycle timing,
complete parent execution and gameplay acceptance are not claimed.

Actual frozen-before and selected Make recipes each perform their two existing
compiler profiles. The final selected recipe was freshly repeated against the
byte-prefix-preserving ledger. Both raw profile objects and the complete padded
object agree with isolated qualification; existing CRLF diagnostics are fixed.
The production dry run and build emit exactly **two target compiler invocations**
with shared dependencies pinned. All **712 production objects** are audited.

Independent baseline linking reproduces the frozen ELF. Original substitution,
literal prediction and production agree over the entire ELF with **zero
exclusions**: **391 changed bytes**, 389 target code bytes and two symbol extent
bytes for **12->480**. There are no symbol-name permutations. All **5,948 other
named functions** and **189,088 protected bytes / 720 data owners** stay fixed.
Six full-image corruptions are rejected. ELF SHA-256:
`54e27b607c943f4c9768e368143eca057e04e9b053d6f88c85d31aa570e10519`.

The eight public tools files have fresh primary and private-overlay replay
receipts before installation, after installation and at the committed checkpoint.
The dirty real tools sibling remains untouched. Fresh `make tools-check` passed.
The extra pre-sibling-v2 label actually selected the primary namespace because
it lacked the required suffix; the separate pre-v2-sibling receipt is the actual
second-root qualification. Actual-Make/image and guard-control receipts are
separately fingerprinted, not called fresh per-root tests.

Run the focused suite with CBFD_CONSUMER_ROOT and CBFD_STARTUP_MOTION_OUT set to
the consumer and a fresh child of its ignored task folder, using
`python3 -B -m unittest tools.tests.test_game_startup_motion_1500e8c0 -v`.
It requires the audited frozen-before bank and prepared retail input. Graphify
uses scoped owner/header/tool AST reconciliation, retaining every old ID; this
is not full-corpus extraction. Commit hooks are observed until their actual
graph writers terminate, then the retained graph is reconciled again.

Private evidence: `conker/build/game-startup-motion-preset-1500e8c0-n225-private`.
Tools are committed before the consumer pin and source/docs. Root README changes
only its two aggregate matching rows. No remote push or host build/edit/launch.
The completed round21 lossless old-scratch cleanup remains banked; no additional
frozen bank deletion is used for this candidate. Continue the remaining Game
inventory, keeping the 90% goal active and the host Release frozen.
