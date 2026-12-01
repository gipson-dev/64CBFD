# Note 2810: Damped motion updater guarded match

Accepted 2026-12-01. `func_15158684` in
`conker/src/game/generated_185560.c` replaces its zero-return placeholder
with the complete damped motion update and matches all **167 retail words**
with the **48-byte frame**. Semantic C emits **105 words directly**; **62
expected-word guards** normalize register allocation and independent scheduling.
The stock O2/g3/mips2/o32 profile is unchanged. There are no insertions or omissions.

Production: **4,785 / 5,525 (86.61%) total**, Game **4,112 / 4,852 (84.75%)**.
Init492/492 and Debugger181/181 remain exact. Zero address drift,740different,
and **188 more** to the90% threshold of4,973/5,525. Conversion rows are unchanged.

## Registered ABI and recovered state

Original VA15158684..15158920, prepared185B34..185DD0,668bytes;
SHA-256 `941a1f512be20e1e9bb60593392e62f82353f7b320dc62e7f519593a8282a2d5`.
No direct Game JAL references exist. The sole aligned pointer22F8C0 is index0
of update table D_8008AE00. Its next entries are1518A5F4 and15158AFC;
the following render table has a separate ABI. The target takes one ordinary
state pointer and returns1. Dispatcher15158224 removes a state for an expired
lifetime or a zero callback return. Its original JALR passes A0.

The C update-table declaration is now `s32 (*D_8008AE00[])(u8 *)` and the
dispatcher explicitly supplies its state argument. This source-only ABI repair
preserves all41 caller words. The generic factory151580B0 and third callback
15158AFC remain exact across74 and16 words respectively.

The payload atF8..127 contains rotation3, a retained104word, velocity3,
rotation-rate3, vertical acceleration120 and horizontal damping124.
Three original velocity words108/10C/110 are copied to privateSP20/24/28.
For every low32 tick, X/Z velocity are each multiplied by damping with a
binary32 rounding step. The retail remainder loop and four-step unrolling
are retained; there is no power/closed-form replacement or small-counter restriction.

VelocityY gains verticalAcceleration*time. Horizontal acceleration is
(newVelocity-oldVelocity)*inverseTime. Position48/4C/50 then gains
(oldVelocity+(0.5f*acceleration)*time)*time, using verticalAcceleration for Y.
RotationF8/FC/100 gains rotationRate114/118/11C*time. All operand grouping,
old-vector lifetime and repeated timing reads remain semantic C.

## Normalization proof and validation

The first96 compiled words equal retail, establishing all low32-tick loop
paths by instruction-step induction. The complete suffix checker decodes every
instruction and proves identical seven public stores,32 per-address memory
events, ordered binary32 expression trees and the27-FP-operation multiset.
One multiplication by the finite exact constant0.5 has reversed operands;
its sole potentially NaN operand has the same propagation/exception behavior
in either position. No arbitrary two-variable FP operand swap is allowed.
All saved GPRs/FPRs, SP and RA are preserved; FCSR control is never written.

The raw C proof covers ordinary disjoint heap state, globals and private
stack with nontrapping FP execution. It does not assert enabled-FP-trap-prefix,
MMIO, asynchronous or fault-prefix equivalence. After normalization, every
retail instruction and binding is identical, including retail exception order.
All six symbolic defect controls fail as expected.

Six relocations retain their three HI16/LO16 symbol pairs; one LO16 changes
instruction position. Both full padders equal an independent original-ASM
substitution byte for byte. Stale expected-word controls fail in both padders.
Sixteen actual GNU links qualify four placements and HI16/LO16 carry boundaries.
All36 raw/padded owner neighbors and literal pools remain unchanged.

Each selected tools root freshly passes:

- 1,024 differential guest executions over512cases, plus128 executions of
  the original dispatcher over64cases. Complete public bytes, returns and
  savedFPRs agree. Six defective ISA variants are effective.
- 1,536 direct SDK32 C executions and1,536 calls through the actual repaired
  C dispatcher, across O0/O2/O3 with UBSan, strict aliasing and no inlining.
  Complete fixture bytes and timing globals agree. Six defective C variants
  fail; omitting the callback argument is rejected by the typed prototype.
- The five actual Make stages with all40 source-record timestamp fields
  explained, both padders,16 rebases and the independent full-image check.

The before/after ELF comparison reconstructs every byte with **zero exclusions**:
499changed bytes comprise497target-code bytes and two explicit symbol-size
bytes. No symbol/string permutation, address drift, ELF growth or other
definition change occurs. Protected GameData stays exact across189,088bytes
and720owners; SHA-256
`0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

The real production Make matches the independently predicted ELF,
`7c4796a2e492871f418f88f3278cad55915e818ba72882bd634d13a7f0505c93`.
Shared tools-check passes. Paired tests use12 independently copied task files
and an isolated tools twin, with every observed import/data dependency pinned.
The dirty real tools sibling is retained. Prior unchanged broad-suite receipts
are reused explicitly; they are not described as fresh tests.

## Investigation, storage and continuation

The initial166-word draft passed ordinary semantic screens but had61 differing
positions, rather than a one-word content mismatch. Fingerprint-locked UOPT
mode5/mode6 traces observe constant0.5 promotion into a persistent register.
Each complete diagnostic driver exits0 and preserves normal code, function
metadata, relocations and pools. Suppressed debug real-number output is not
a measured cost or timing. The accepted167-word C body retains half the
vertical acceleration before position writes and permits proved normalization.

One bounded, tool-free Claude advisory was attempted/completed. Its one-word
diff and scratch-register claims were corrected; both suggested experiments
failed. The register-pressure explanation remains a hypothesis, not acceptance
evidence. Codex independently derived and validated the accepted proof.

Old-build cleanup compressed490completed artifacts while verifying their
bytes, sizes and timestamps. No files were deleted or moved, and no cold
cloud content was recalled for the final cleanup pass. Detailed receipts,
frozen inputs, qualified snapshots, full-image predictions and committed
replays are retained in ignored
`conker/build/game-damped-motion-15158684-n160-private/`.

Graphify retains all old IDs and reconciles the target and source-only caller
repair against the current owner AST. This is a scoped refresh, not a full
corpus re-extraction. Root README changes only its two aggregate match rows.
The archived host reference is unchanged; no host edits, builds or launches
were performed and Release stays frozen. Retail matching is not gameplay evidence.

Next qualify `func_15159890` in the same owner from its complete original
200-word window and registered/direct callers. Preserve parked candidates
and continue the active90% goal.
