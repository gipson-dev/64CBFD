# Game sequence time bracket guarded match - 2026-12-04

`func_15023DE0` is recovered as a twelve-word, void-return C interface that
publishes the last matching event at/before a timestamp and the first later
event. Its complete 212-word retail body and bindings match after 73 guarded
rows: 72 replacements and one duplicate cursor-word omission. The raw semantic
C emits 213 words, frame32, and is **not byte-exact**. No words are inserted.
The routine occupies `0x15023DE0..0x15024130`, prepared US `0x51290..0x515E0`,
in `generated_50D80`. Original assembly, shared headers, owner layout, existing
compiler profiles and the `func_150241B4` no-unroll selector are preserved.

Accepted production total: **4,835 / 5,525 (87.51%)**; Game **4,162 / 4,852
(85.78%)**; zero address drift; 690 still different. Init492/492 and Debugger
181/181 remain exact. The 90% threshold is4,973; **138 further matches** remain.
These totals require the production audit and installed replay receipts below.

## Recovered behavior and ABI

The four leading arguments are optional before-record output, mandatory
after-record output, optional before-time output and mandatory after-time
output. Eight signed words follow: record index, tag, value-check flag/value,
filter4-check flag/value, current time and slot. The former zero-return stub
misstated this interface. The original caller consumes output cells and does
not use a return value; no shared prototype or caller body is changed.

The eight-byte record has signed tag+0, unsigned delta+1, signed value+2,
signed filters+4/+5 and signed mode+6. The root is
`D_800C3688[slot][index]`, limit `D_800C35D8[slot][index]`. The scan skips four
header records and starts from the root's signed halfword time. Flags0 ignore,
1 require equality and other values reject. Zero-delta groups share time;
zero tag/delta resets it. Inner matching precedes reset handling and count
exhaustion performs the backed tail-delta read.

Outer comparisons use the supplied time, while the inner group reloads
`D_800C35B0[slot]`. The root/count tables are also reloaded after publication
where retail does so. Output aliases can change those values. Caching one
time or table value across the entire scan is not equivalent. Failure leaves
the after pointer clear and after time at `D_800C3640[slot]`; optional before
outputs retain the last qualifying event/time or their initialized zero.

## Allocation and entry proof

Ordinary normalized words preserve opcode, immediate, shift, memory width,
branch topology and symbol binding; only register operands differ. The
operation/encoding gate also checks unused/reserved encoding fields. The
opening replaces `root-root; +32` with cursor materialization and
`cursor-root`, omitting its duplicate at source46. Modular affine expressions
over arbitrary entry registers and paired load values prove the identity.
HI16 and signed LO16 components remain distinct symbolic atoms, so zero
relocation values are not a premise.

The prefix checker covers12 paths. A fixed-point intersection of guaranteed
register equalities closes174 CFG states,255 reads,59 load states and8 store
states, including branch-likely annulment and delay-slot successors. All
callee-preserved register pairs/SP/RA/GP/FP are equal at return; the void
return register is intentionally unconstrained. Eleven effective corruption
controls reject wrong homes, widths, arithmetic, predicates and bindings.

All209 reachable retail words execute. Original indices116/129/169 are
unreachable and retained literally. A source117 register mutation is correctly
semantically equivalent because that word is unreachable; both padders still
reject its changed guard preimage. The boundary fixture records that distinction,
rather than treating semantic irrelevance as permission to change literal words.

## Fresh focused qualification

- Independent guest model:4,674 cases; four actual streams give18,696
  executions. All public bytes/four outputs agree. All four streams also have
  identical complete memory and ordered accesses. Literal retail and both
  guarded streams have identical complete CPU/fault states.
- Additional320 incoming-home alias cases/1,280 executions cover index,
  slot, tag, filter/value flags and time homes. There are238 access-cut
  quadruples, seven effective semantic controls, four tail-read fault controls
  and eight mandatory-output-home fault controls. Raw fault-register equality
  is not claimed.
- SDK18 layout/sign/width pins pass actual IDO and native32 compilation;
  two wrong-width controls reject. Native3,928 cases per O0/O2/O3 profile
  give11,784 executions, plus3,928 separate three-translation-unit LTO cases.
  Strict aliasing, trapping UBSan, typed65-record storage, explicit endian and
  pointer-result normalization apply. Seven runtime controls and a wrong-arity
  declaration reject. Incompatible output aliases remain guest-only.
- The complete original826-word `func_15029BB8` executes on its actual type5
  command path:1,536 cases/6,144 connected executions,3,072 target entries at
  `0x1502A440`, with1,536 reference-callee runs. All12 arguments and output
  consumption agree. Poisoned reference V0 is unused. The exercised86 caller
  words include208 bounded color-service occurrences; other command paths,
  actual rendering and a full native caller are not claimed. Two mutations
  reject a wrong twelfth stack home and the wrong output consumer.
- Both complete padders equal independent before-C/original-ASM substitution.
  All10 neighbors/bindings/pools and82 original jump exports are fixed in
  both owner profiles. Actual Make executes8 private stages/four compiles.
- All213 source words receive426 mutations:146 guarded preimage rejections
  and280 visible changes. Eight bindings produce16 visible corruptions;
  146 injected guarded bindings reject. The relation rejects72 controls and
  accepts only the proved-unreachable source117 operand edit. Twenty actual
  GNU links and60 executions check carry lows0/7FF8/8000/FFF8 and rebased entries.
- The strict whole-image prediction changes601 bytes:599 code plus2 symbol
  extent bytes12->848. No exclusions or metadata permutations. All5,948 other
  named functions and189,088 protected Game bytes across720 owners are fixed.
  Production uses the unchanged two-profile recipe, audits all712 objects and
  every pinned input, and changes only source, guard suffix, owner object and ELF.
- Fresh pre/installed/committed suites run in primary and isolated sibling
  tools namespaces. The real dirty sibling is preserved. Shared tools checks,
  retained-ID Graphify reconciliation, tools-first local commits, immutable
  evidence banks and six process-local drift controls close custody.

## Receipts and limits

Evidence is under `conker/build/game-sequence-time-bracket-15023de0-n211-private`:
`anchor.json`, `allocation-proof.json`, `proof-controls.json`, `objects-screen.json`,
`actual-Make-screen.json`, `image-screen.json`, `guest-qualification.json`,
`native-qualification.json`, `caller-qualification.json`, `boundaries.json`, phase
pair audits, `production-audit.json`, `final-checkpoint.json` and the final
`continuation-audit.json`. The tools manifest binds the selected source/object,
all qualified copies, helper imports and private provenance.

One packet-only Claude review was attempted with tools/MCP disabled. It timed
out at240 seconds, exited1 and supplied no answer: zero completed peer reviews
or adopted advice. No retry, provider/account/model/billing change or push.
Host applicability was inspected read-only; no host build/edit/launch and the
Release checkpoint remains frozen. Retail matching does not establish host
gameplay acceptance. Continue ordinary remaining Game work after custody,
preserving parked/shared/handwritten exclusions and the active 90% goal.

Baseline consumer: `2a35a1be47fdd1c5d388748cf7ca8c2eb98f5c6f`.
Baseline tools: `62f112e6998b8a1fb1de3e02f50fbf4f9c326ebc`.
Selected source SHA-256: `7813ba4fef4fd42c3256f60ea445391b219452cd8866c0351946a098e7fddb90`.
