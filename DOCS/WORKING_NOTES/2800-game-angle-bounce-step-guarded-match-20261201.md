# Note 2800: Angle bounce step guarded match

Accepted 2026-12-01. The restored slot for func_15117518 in
conker/src/game/generated_142560.c matches all **150 words**, with its
**64-byte frame** and no alignment tail. The semantic C emits **145 words**:
75 retain their instruction values and bindings after alignment, 70 receive
checked temporary/stack/scheduling replacements, and five stack/register
traffic words are restored. **73 expected-word guard rows, five insertions
and zero omissions** implement that measured normalization. This is guarded
matching; the raw unmodified compiler output is not claimed to be 150 words.

Production recount: **4,775/5,525 (86.43%) total**, Game
**4,102/4,852 (84.54%)**, Init 492/492 and Debugger 181/181; zero address drift
and 750 different. **198 more** reach 4,973/5,525, the 90% threshold. Converted
functions remain 5,525/6,038. The broader matching goal remains active.

## Source and interfaces

The preserved original is conker/asm/142560.s, VA 15117518..15117770,
prepared 1449C8..144C20. The C body captures damping, timestep-scaled
acceleration, packed target/sound selector and velocity before optional audio.
The signed 10-bit target and upper 22-bit selector retain the existing 12-byte
sound table view. Starting from zero velocity may submit the selected signed
sound ID through the existing six-argument sound helper.

The body obtains the signed angle error before movement, reloads the timestep,
advances the angle, then obtains the new error. A meaningful local before/after
error pair preserves both signed values. Crossing either direction snaps the
angle to target and reflects velocity by the captured damping factor. Otherwise
it adds/subtracts the captured acceleration. Settling uses strict error<2 and
speed<1 comparisons, followed by the original single 360-degree wrap. The
early return preserves signed zero. Source comments identify the angular spring
and crossing reflection; no dummy parameters, padding locals, volatile tricks
or handwritten instruction words are added to C.

Two complete 10-word original wrappers, func_15117770 and func_15117798,
pass A0 actor/A1 float bits and store F0 into actor offsets 0/8. Their integer
caller-saved temporaries are not consumed. The aligned loaded-pointer census
finds no literal entry references. The existing 24-word C angle helper
func_15048A70 is byte-exact. The real 120-word func_15114D24 sound helper
has no FP instructions and touches only 24 bytes of incoming integer arguments.
It cannot inspect the target-private float cells. Its integer return is ignored;
no handle meaning is inferred. Nested audio APIs remain bounded providers.

## Why the checked traffic restoration is safe

The stock O2/g3/mips2/o32 profile is unchanged. Source-only screens recovered
145 words, including variants with the original 64-byte frame. Scalars, error
arrays/structs, declaration order, register hints, named zeros/magnitudes,
source-line layout and condition assignments did not recover the five extra
retail words. Split crossing arms produce 148 words/frame56 and are not adopted.
The selected error-pair body has all 83 raw neighbors and pools unchanged.

An independent symbolic product execution compares **545 possible return
paths**, 544 paired branch nodes and 18 paired call nodes. It checks 1183 ordered
FP operation instances, every ordered public read/write, each call interface,
F0 and callee-saved state. Public reads are independent symbolic inputs at each
ordered access, overapproximating valid input/alias streams. Private cells must
be aligned, initialized before every read, disjoint from public objects and
unescaped. Qualified callees may clobber caller registers and outgoing integer
homes; they cannot inspect private floats. No FP algebra identities are used.
Six altered instruction/binding controls fail, including a wrong HI symbol
whose current high literal is unchanged.

The five inserted words are two velocity spills, the zero-current-error spill,
the merged current-error reload and a constant-to-FP bit move. No arithmetic
instruction is inserted. Other checked replacements restore register roles,
private cells, branch displacements and equivalent argument-home scheduling.
The latter includes duplicating a home store across mutually exclusive paths;
the proof compares its exact ordered public effects. No actor/global access
class or arithmetic operation is replaced by a different operation.

Branches land on inserted words 58 and 111. Both full-owner padders equal an
independent original-target assembly substitution every byte, retaining all 83
neighbors, bindings and pools. The generic registry needs no boundary fix.
Both reject a stale expected word and a sixth insertion; independent checks
reject a wrong inserted branch-landing word. The old guard CSV is an exact prefix.

## Execution and whole-image evidence

- **9,762 guest executions:** 3,190 direct cases in original/raw/canonical
  streams plus 64 complete-wrapper cases in all three streams. All 146 reachable
  original words execute. Four orphan words are unreachable in both CFGs
  (raw141/145, retail146/150); restored bytes still include them. Canonical
  complete state agrees. The real 24-word angle and 120-word sound helpers run.
  Sound arguments, all 12 nested audio arguments, callback mutations, all 1,024
  signed targets, signed zero and crossing/settling edges are checked. Four
  instruction controls include corruption of the inserted merge reload.
- **9,138 SDK32 native executions:** 3,046 defined-object cases at O0/O2/O3,
  strict aliasing, no-inline, UBSan traps and asserted pointer/record layouts.
  Every case compares all 136 actor bytes, globals/table values and call order/
  arguments against expectations rechecked on original ISA. The actual C
  angle helper runs; audio is a typed bounded provider. An initially ineffective
  threshold control led to 182 additional boundary cases. All ten mutants now
  fail. Negative table indices remain guest-only.
- The actual five-stage generated-owner recipe predicts every raw byte,
  including 39 typed debug source/header timestamp records with paths, sizes,
  hashes and process bounds checked. All 84 functions/bindings and both complete
  padded owners agree. **16 GNU links**, four placements, 9 relocation sites
  and 6 HI/LO entries qualify the inserted stream and moved symbols.
- Independent original-ASM and actual-C links predict every ELF byte:
  **437 changed bytes = 435 target-code + 2 symbol-size bytes**, zero growth and
  zero exclusions. Only the target definition size changes 24->600. No string/
  symbol-name permutation occurs. All other definitions, addresses and loaded
  bytes, including 189088 GameData bytes and 720 owners, remain unchanged. Four
  image controls fail. Actual production compiles only this owner and equals
  that complete prediction.

These gates do not establish FCSR, MMIO, fault-prefix, private-frame inspection,
hidden-register observers, full-parent behavior or gameplay acceptance.
The symbolic helper contract and native defined-object domain are explicit.

Production ELF SHA256: e698b477ca2b74d64b0faaec96a228464bc96bd12b42c123e73080ea23b045f6.
Selected source SHA256: 80ab69a87f527239c090d6cc41ce4cb0de1feb24da5188b428bb24963133ff94.
Padded owner SHA256: 2ee33e6c0cf3472f239f35ab205bca3cc21bee01a9e64f43aa4ab31afe2d3121.

## Package and continuation

The ignored bank is conker/build/game-angle-bounce-step-15117518-n150-private/.
It freezes 5313 live inputs, 4892 copies and an independently verified graph
archive; 63 qualified artifacts have separate independent copies and hashes.
Twelve public task files use prefix game_angle_bounce_step_15117518.
Both isolated tools roots pass two fresh preinstallation tests each with seven
equal reports and exact imported code/data closure, then two installed tests
each with five equal reports. Shared tools-check passes. The native report-return
and replay-guard fixture wiring were corrected before the tools commit.
Tools are committed before installing only the C source and target guard rows.

One packet-only Claude advisory completed with no tools or Git changes. Its
suggestions repeated already-tested variants and add no matching evidence.
Codex performed all implementation, proof and validation. The real dirty tools
sibling, prior frozen banks, unresolved N147 interpolation family and host
Release remain preserved. The archived host output was inspected read-only;
there is no root host Git/CMake project and host transfer/runtime is unqualified.
No host edit, build or launch was performed.

Graphify receives a scoped AST refresh retaining every old ID and all 74 current
C definitions, followed by consumer commit, actual hook completion, immutable
committed bank, fresh installed replay and six drift controls. Root README gets
aggregate rows only. Continue the unmatched Game queue; private candidates
receive no credit until their complete acceptance chain passes.
