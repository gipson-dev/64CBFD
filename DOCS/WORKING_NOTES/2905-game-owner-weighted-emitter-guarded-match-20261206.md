# Game owner-weighted emitter: guarded byte match

Verified locally on 2026-12-06. Target `func_151094FC`, owner
`conker/src/game/generated_1368C0.c`, original `conker/asm/1368C0.s`.
VA **0x151094FC..0x15109848**, ROM **0x1369AC..0x136CF8**: **211 words,
844 bytes, frame 200**, with no alignment tail.

The production recount is **4,878 / 5,525 (88.29%)** total,
**4,205 / 4,852 (86.67%)** Game, Init 492/492 and Debugger 181/181.
There is zero address drift, 647 different functions and **95 more to 90%**.
The wider 90% goal remains active. Root README receives aggregate rows only.

## Recovered behavior and shared C type

The complete `void func_151094FC(u8 *effect)` replaces a zero-return
placeholder. It reads the owner payload at effect+0x28. A zero active word
or differing captured owner identity writes signed lifetime-1 at effect+0x0E
and returns. The original dereferences the owner before this test; no owner
NULL guard has been invented.

The existing constructor `func_15109410` and the consumer share the same
`OwnerEmissionState1368C0` type: owner pointer +0, identity byte +4, phase +8,
rate +0x0C, signed update callback+0x10 and signed emitter callback+0x11,
size 20. This gives producer/consumer C type identity as well as byte-layout
identity. Renaming the constructor's fields leaves its emitted body and all
eight other owner neighbors byte-identical. No artificial padding locals or
frame guards are used; the weighted remainder is an actual used float local.

The phase accumulates `rate * total * timestep`. An enabled emitter and
nonzero captured owner's matrix pointer permit strict `phase > 1.0f` emission
iterations. Each iteration selects one of six weighted links through seven
points, interpolates a local point, captures the matrix pointer+0x240 for four
transforms, derives and normalizes a direction, and passes the effect and five
vectors to the current signed-byte emitter selection. The phase is reloaded
and decremented after the callback. The disabled path only subtracts whole
units; update selection is reloaded at completion. Captured owner, per-iteration
matrix capture and live phase/selector behavior are preserved across helpers.

`D_800A2504 + 24 == D_800A251C`: six weights are followed by their total.
`D_80088C64 == D_80088C60 + 4`: the original post entry0 is NULL and the two
emitter entries bind `func_15109848`/`func_15109C20`. No callback null guard or
new selector range check is introduced. Valid native fixtures supply bounded
nonnull callback providers; malformed guest selectors are separate fault cases.
The 184 bytes of points, weights, total and reference points used by the fixture
are independently checked against the licensed retail ROM on each replay.

## Six-word normalization and its limits

The normal O2/g3,mips2,O32 owner route emits **205 of 211 words directly**.
The remaining six guarded words fuse two relocated LUI/load pairs through the
proved+24 alias, move one independent LUI, and commute the finite multiply's
operands. Every one of the 211 source words has unique provenance. No instruction is
inserted or omitted, and frame,branches,saved roles and buffer homes already
match before normalization. The 26 raw relocation sites become 24 normalized
sites as the redundant total-address pair is fused into the common base.

The closed block interpreter checks the actual raw/original instructions,
ordered arbitrary public reads,FPR values and masked FP status. AT/V1 are the
only differing scratch registers and neither is read before the next ABI
helper at word74. The remaining 205 words are literally identical, so the
same interface closes arbitrary loop iterations and helper/retained-buffer
effects. All 65,536 low halves at three high-half translations are checked
(196,608 cases), alongside the HI/LO high-half translation identity. Four
effective controls reject a wrong total offset,reversed load order,broken
alias and scratch use before the helper.

The multiply value/flag axiom is restricted to finite,non-NaN operands.
Raw intermediate FP trap ordering and dead scratch identity are not claimed.
Published normalized code is literally retail; guest prefix checks do not
establish portable C fault semantics or R4300 hardware exception acceptance.

Earlier fingerprint-locked CFE/UOPT/UGEN diagnostics positively identified the
promoted table address and guided the source change. Those captures concern
the earlier private candidate. Suppressed debug real-number output is not
timing/cost evidence. One packet-only Claude advisory used no tools or MCP;
its proposed cached scan load was already tested and rejected. No advisory
claim was accepted as matching evidence.

## Qualification

- Both complete owner padders equal an independently assembled original
  substitution. All nine raw/padded neighbors stay fixed. Raw `.reginfo`
  additions are accounted for by decoded uses and conservative odd companion
  bits 3, 5, 7, 9, 11, 17, 19; those bits are not claimed as explicit instructions.
  All other raw allocatable data and all padded metadata remain fixed.
- 520 cases / 1,560 original, raw and normalized guest executions cover all six
  links,four rounding modes,two stack phases and quiet-NaN phase skips.
  All 210 reachable words execute; duplicate retail load word 25 is unreachable
  and retained. Memory,registers,FP status,calls and root accesses agree in
  this corpus,including live alias-table,owner,matrix,retained-vector,phase
  and selector changes.
- 4,096 SDK32 native executions use direct and volatile typed calls at
  O0/O2/O3/LTO,strict aliasing,UBSan traps and LTO type checks. Each profile's
  complete 16,126,448-byte transcript agrees: all 2,720 seeded public bytes,
  callback arguments,defined vector contents and FP flags at every call.
  Geometry/total and callback aliases have actual shared native storage;
  retained buffers remain live. Opaque-provider memory barriers are in the
  fixture providers,not the target. Six wrong source variants are effective.
- The complete 45-word original `func_15149264` dispatcher runs 128 scenarios /
  384 executions across original/raw/normalized children:112 dispatches, 16 skips,
  60 destruction callbacks and 51 release paths. All 45 caller words and 210 child
  words are reached. Timer halfword wrap,invalid-owner lifetime changes,
  destruction,revival and release are checked with two effective controls.
- 190 access-cut pairs, 208 sparse-byte pairs (160 faults) and 14 invalid pointer,
  selector or callback pairs (all faulting) retain equal published/original
  boundary state. A shifted-address control is rejected.
- 32 actual GNU links move the helper/global groups through HI/LO and JAL
  seams,including eight alias carry cases. Raw 26 / normalized 24 bindings are
  checked against an independent relocation predictor; no numeric-address
  guards are used.

The RNG 25-word, transform 98-word, normalizer 50-word and dispatcher 45-word
production slots are independently byte-exact against ROM. Target/native
and connected-caller suites use bounded providers; they do not execute all
retail helper implementations or establish gameplay acceptance.

## Full image, production and reproducibility

Actual Make reproduces the selected complete owner through its measured
three-stage route: one IDO compile,padder,assembler; no GLOBAL_ASM or owned
rodata arguments. An independent baseline link reproduces the frozen image.
The candidate link equals an independently assembled retail substitution.

The zero-exclusion image predictor accounts for all 736 changed bytes:
669 target code bytes and 67 metadata bytes. Only the target extent changes,
12 to 844 bytes,with eight symbol/string permutation positions and no image
growth. All 5,948 other named function bodies,addresses and extents stay fixed.
All 189,088 protected data bytes across 720 owners stay exact. Production audits
all 712 objects and observes exactly one production IDO compile. Conversion
rows and the old guard-prefix bytes remain unchanged.

The final image SHA-256 is
`62a6c7707e8e2392acce741c0d4d07fe0656796825c8f1b9b60ab9f5806cda5a`.
The 13-file tools packet is
`tools.experiments.game_owner_weighted_emitter_151094fc_match` with
`tools.tests.test_game_owner_weighted_emitter_151094fc`. Fresh five-group
pre-install and installed suites pass in both the embedded namespace and an
independent sibling overlay. The real dirty sibling remains untouched;
conflicting dependencies use frozen bytes in that overlay. `make tools-check`
passes. Replays require the preserved local frozen baseline and licensed ROM,
and write only to a new owned child. ROM bytes and private banks are not
published as part of the tools packet.

Detailed receipts are in ignored
`conker/build/game-next-function-151094fc-n257-private/`. The original 270-file
screening epoch,predecessor banks and partial diagnostic failures are retained.
The source,guards,tools packet and concise indexes are committed coherently,
tools before consumer. No host build,launch,Release change or remote push is
part of this checkpoint.

Next read-only lead: `func_15109848` in the same owner, 246 words/frame 272,
the first emitter callback. Its six supplied argument words are known from
this recovered dispatcher, but its complete ABI/body/helper and matching
gates remain to be qualified. It receives no new matching credit here.
