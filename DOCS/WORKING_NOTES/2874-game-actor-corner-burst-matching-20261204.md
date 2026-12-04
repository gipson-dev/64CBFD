# Actor corner burst matching - 2026-12-04

`func_1506E0EC` replaces its zero-return placeholder with complete semantic
`void(void)` C in `conker/src/game_981E0.c`. The production routine matches all
**120 words / 480 bytes**, with its original **224-byte frame**. This is a
guarded match: raw C emits 121 words; **73 expected-word/binding guards** normalize
pointer roles and scheduling, omit two redundant materializations and repeat
one source-written finite negation. No private stack address is relocated.

Fresh production totals: **4,849 / 5,525 (87.76%)**, Game **4,176 / 4,852
(86.07%)**, Init 492/492 and Debugger 181/181. Address drift is zero; 676
functions still differ. **124 more** matches are required for the active 90%
target, 4,973. Conversion rows, shared headers, layouts and compiler profiles
remain unchanged.

Retail VA **1506E0EC..1506E2CC**, ROM **9B59C..9B77C**. The original assembly
is retained in `conker/asm/nonmatchings/game_981E0/func_1506E0EC.s`; every
annotated word was checked against the fingerprinted prepared US ROM.

The routine gates on the current actor's matrix at +0x1D4, captures actor height
at +0x180 and float coefficients D_80099D98/D_80099D9C, then transforms four
corners at +/-270: (+,+),(-,+),(-,-),(+,-). Each transform is followed by an
eight-argument func_151875E0 burst using the transformed XYZ, constants
30/20/7 and the two captured coefficients in their measured order. A flat
twelve-float quad uses transformed X/Z and the captured height. Finally,
func_151700D8 receives the quad, freshly loaded actor X/Z, preset four, full
XZ scale and the remaining 0/4/4/255/0 arguments. Actor and matrix pointers
are reloaded around callbacks; captured height/coefficients remain fixed.

The local union gives captured values and final origins disjoint lifetimes;
it does not read through an incompatible active member. It recovers the
physical quad at SP+148 and X/Y/Z outputs at SP+220/+216/+212. The source
uses SDK float types, typed matrix/emitter interfaces, local f32 declarations
for the coefficients and an existing compatible s32 burst-provider prototype.
Unknown provider semantics keep address-based names. The provider remains a
production placeholder: this leaf does not claim to recover it.

The complete original Game edge census finds the sole incoming direct call
at 1506E068 in func_1506DE84 and no external interior edge or aligned entry
literal. The parent selects this leaf for subtype **8** of its fourteen-entry
table. It is installed in slot **249** of the shared void(s32) dispatch table.
The original parent physically forwards V0/F0 on return; no explicit result
consumption is invented. Complete original parent execution (154 words), the
28-word byte bridge func_1507B884 and 16-word word bridge func_15071D38 pass
288 cases / 864 executions. The byte route independently selects table slot
249 with subtype eight. The word route passes 249 as the subtype and exits
the parent's range gate. No parent/bridge source or extra credit changes;
all fourteen parent cases and all computed routes are not claimed.

The first two source forms used frame232; bounded lifetime/order experiments
recovered frame224. The selected conventional XYZ form is instruction-identical
to qualified candidate08. Normalized diagnostics retain the owner's existing
incompatible-pointer warning. Raw instructions preserve all **327 neighbors**
and literal pools. The sole raw metadata delta adds F26..F29 to the CP1 mask
(03FFFFFF->3FFFFFFF); retail uses F26/F28 and saves their o32 doubleword pairs.
Complete padded metadata and overflow sections stay fixed.

The projection is constructed from raw C, its closed GPR/FPR role maps, local
addresses and control-flow indices, then separately compared with retail.
It removes raw word64's redundant X load and word85's duplicate global-address
LUI, reuses the cached address and loaded Z, and repeats raw word73's finite
NEG for the separately written Z assignment. The operand is asserted as
binary32 0x43870000 (+270), with result 0xC3870000. Original full execution
performs four such negations; raw C performs three. Structural symbolic proof
covers arbitrary incoming registers/public memory, opaque callback havoc and
previously escaped matrix output homes under both preserve-status and
clear-current-cause finite-NEG models. Full final physical RAM, registers,
modeled FP state and helper effects agree; raw access prefixes, exact NEG
counts, hardware traps, cycles and timing are not asserted equal.

Ten effective symbolic controls reject frame, quad base, saved register,
matrix pointer, emitter preset, full scale, captured height, coefficient,
last bound and burst target faults. Four padder controls reject stale words
and bindings. All **7,011,982 existing guard bytes** remain an exact prefix;
only the 73 target rows are appended, including twelve binding-change rows.

The complete generic production owner equals independent original-target
substitution byte for byte. The isolated generated padder also matches.
Both before/after complete generated-owner routes retain the existing
fail-closed func_1506EE60 overflow (0x50 bytes into a 0x4C span); no unrelated
guard, layout or overflow policy is weakened to force that route through.
Sixteen independent GNU links exercise all data/helper bindings across
HI16/LO16 carry seams and four entry groups; raw linked words agree with
independent binding prediction and the normalized stream equals retail.

Guest qualification runs **2,560 cases / 7,680 executions**, reaching all 120
leaf words and all 40 original matrix-helper words. It covers null/full paths,
all four corners/nine helper calls, four rounding modes, two finite-NEG status
models and callback mutation of actor, matrix, scale, height, coefficients,
page and retained output homes. Complete final physical states agree; original
and normalized literal traces agree. Another **357 access-cut pairs** and
**119 sparse-boundary pairs** compare full literal RAM/register/callback/FP
states. Raw interrupted prefixes are outside that normalized-only claim.

Native32 uses actual SDK struct127 objects (812 bytes), aligned float matrices,
the flat quad and separate target/caller translation units. Direct and volatile
void callbacks pass O0/O2/O3/two-TU LTO with strict aliasing and trapping UBSan:
**4,096 calls**, comparing all **1,781 public bytes**, all callback lanes and
rounding context. Seven effective source controls reject wrong extent, height,
quad order, half scale, burst mode, coefficient reload and loop bound. A wrong
result-type declaration is rejected by the frontend. Native matrix stubs use
an independent ordered SSE formula; external burst/emitter implementations and
hardware/gameplay acceptance remain unvalidated.

Actual frozen-before and selected Make recipes each run all five mixed-owner
stages with one O2/g3 compiler invocation. Both preserve all 328 raw function
payloads/bindings/pools relative to their qualified counterparts. The baseline
independent link reproduces the frozen ELF literally. The selected and original
substitution links equal the declared image prediction with **zero exclusions**:
**398 changed bytes = 360 code + two symbol-size + 36 metadata serialization**.
The symbol extent grows 12->480. Three closed GNU symbol/name swaps are
D_800AAEBC<->D_800A548C, D_80099D9C<->D_800AB004 and D_80099D98<->D_800BE598;
all named values/types/extents remain fixed. No entire table is ignored.
All **5,948 other named functions**, **712 production objects**, **189,088
protected data bytes / 720 owners** and inventory rows are audited. Six image
corruptions are rejected. Production performs exactly one pinned compiler run.

The public six-test suite replays fresh in the primary tools root and an
isolated second namespace over frozen dependencies before installation and
again against installed production. The real dirty `64CBFD Tools` sibling
keeps its HEAD, status and dependency/extra-state hashes. Shared `make tools-check`
passes. The committed checkpoint requires the same two fresh replays and final
input/blob/bank audit after tools-first and consumer-second local commits.
Graphify receives scoped AST reconciliation for this owner and eleven Python
modules, retaining every old ID and migrating unchanged neighbor qualification
to current definitions. This is not full-corpus re-extraction.

Evidence bank: `conker/build/game-actor-corner-burst-1506e0ec-n226-private/`.
Baseline consumer abd1960daa7d4723383ec7d86e5dc30b3f8082b6; tools
d910db2b6e1d84165eeb97a1b55af35d935bd9f7. The immutable starting bank covers
7,231 inputs / 7,159 copies plus compressed graph. Final ELF SHA-256:
`5a78bf5d618a881f06be942155273ea5c7b0ab470e84478a4f349091b4b3a21b`.
Source SHA-256: `352ab45c77dc3f18e6bba3d97397b1b8d5111a1af787a59f9f4cfe5fb8b0352a`.

Review record: Codex owns source, proof, builds, independent audits and commits;
**zero Claude calls** for this target. Prior shared machine/FP and SDK runtime
fixtures are reused under content pins; task checks are fresh. The unchanged
neighbor bodies do not require rerunning unrelated historical suites. No push
or host edit/build/launch is part of this task. Keep the wider 90% goal active;
audit the next remaining ordinary Game routine from the live unmatched list.
