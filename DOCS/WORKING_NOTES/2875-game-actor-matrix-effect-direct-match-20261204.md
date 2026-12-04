# Actor matrix effect direct match - 2026-12-04

`func_150AFE64` replaces its zero-return placeholder in
`conker/src/game/generated_DC6B0.c` with complete semantic `void(s32)` C.
All **118 words / 472 bytes**, the **168-byte frame** and **eight bindings**
emit directly from the normal O2/g3 compiler profile. There are **no guards,
insertions, omissions, frame rewrites or shared declaration changes**.

Fresh production totals: **4,850 / 5,525 (87.78%)**, Game **4,177 / 4,852
(86.09%)**, Init 492/492, Debugger 181/181, zero address drift and 675 different.
**123 more** matches are required for the active 90% target of 4,973. Conversion
inventory rows, guard history, layout and compiler profiles are unchanged.

The original routine occupies VA **150AFE64..150B003C**, ROM **DD314..DD4EC**,
in retained `conker/asm/DC6B0.s`. Every original annotated word agrees with
the fingerprinted prepared US ROM. The complete original Game edge census
finds calls at **1506E078** and **1506E088** in func_1506DE84, passing zero
and one respectively. No external interior edge or aligned entry literal is
found in that bounded scan.

The routine gates on the current actor's matrix pointer at +0x1D4. Selector
zero chooses matrix slot three; every nonzero selector chooses slot two.
It caches that selected 64-byte matrix across two calls to func_150A7960,
transforming points (0,0,-20) and (0,0,-150). It submits both resulting points
and all remaining preset lanes to the **28-argument** func_150E1AB0 factory.
After that callback, it reloads the current actor and its named `unique_id`
byte at +0x3B, then submits the **14-argument** func_150E2DB4 attached effect.
The matrix slot is passed as s16; the remaining measured constants and widths
include -1, -39/-150, 3, 255, 4 and zero. Local prototypes match the existing
typed translation-unit wrapper declarations; no provider implementation or
shared header is changed.

The original parent selects these two sites for subtypes **9 and 10** of
its fourteen-entry table. It belongs to slot **249** of the shared void(s32)
dispatch table. The parent physically forwards V0/F0 on return; it does not
explicitly consume a leaf result. The outer void callback contract and exact
emitted stream qualify the recovered void return. The complete **154-word
parent**, **28-word byte bridge** func_1507B884 and **16-word word bridge**
func_15071D38 execute **288 cases / 576 runs**. Both actual zero/one sites run.
The byte bridge independently selects slot249 while the global subtype selects
9/10. Word-selected249 exits the parent's range gate. Complete return states,
public RAM, callback context and literal access traces agree. Other parent
cases and all computed call routes are outside this bounded claim.

The selected source keeps six named output floats, an s32 matrix index, a
cached matrix pointer and a zero value. Its physical outputs remain at
SP+164/+160/+156 and SP+152/+148/+144. The first private compile used an
unavailable offset-style actor field; it was corrected to the existing
`unique_id` name before successful compilation. No failed body was installed.
The corrected body immediately matched all118 words; explanatory lifetime
comments preserve all raw owner payloads. All **17 neighbors**, the retained
GLOBAL_ASM body, literal pools and normalized pre-existing diagnostics stay
fixed. Raw CP1 metadata adds only F20/F21 (the saved doubleword pair):
0x000F3FF1->0x003F3FF1. Original sdc1/ldc1 F20 at SP+112 are explicit checks.
Both complete generic/generated padders equal independent original-target
substitution byte for byte, including padded metadata. Sixteen GNU links
across four entry groups and data HI16/LO16 carry seams verify all bindings.

Guest qualification runs **5,120 cases / 10,240 executions** and reaches all
**118 leaf words and 40 original matrix-helper words**. It covers null/full
matrix gates, zero/one/FFFFFFFF/80000000 selectors, four rounding modes and
ten data patterns, including signed zero, subnormals, infinities and NaNs.
Callback mutations replace current actors, matrices, IDs and page state,
change cached-matrix contents and overwrite retained output homes. An
independent model checks every factory/attached lane, fresh actor/ID and
cached matrix. Raw C and original instructions agree on complete final RAM,
registers, modeled FP state and literal access traces. Another **175 literal
access-cut pairs** and **92 sparse-boundary pairs** agree completely.

Native32 uses actual SDK struct127 objects (812 bytes), two banks of four
aligned float matrices and separate target/caller TUs, including direct and
volatile void(s32) callbacks. O0/O2/O3/two-TU LTO pass strict aliasing and
trapping UBSan: **4,096 cases/profile / 16,384 calls**, comparing **2,157 public
bytes**, all28 factory and14 attached argument lanes and rounding context.
Seven effective semantic controls reject wrong matrix slot, second point,
matrix reload, factory mode, ID, attached distance and slot argument. A wrong
result-type declaration is rejected by the frontend.

An initial native arithmetic-stub probe found a NaN-payload policy difference:
the native stub returned 7FC12345/7FE12345 while the SSE primitive/reference
returned FFC00000. Its diagnostics and artifacts are retained. The leaf does
no FP arithmetic; the provider does. Qualification therefore explicitly tests
finite matrix arithmetic against the independent ordered formula, plus a
separate opaque-provider domain for exact quiet-NaN/infinity/subnormal/
signed-zero forwarding. It does not claim equal native arithmetic NaN payloads,
signaling-NaN policy, R4300 traps/cycles or hardware/gameplay acceptance. The
guest's original matrix execution and the direct byte match remain separate
evidence. Factory/attached implementations are contract stubs in these tests.

Actual before/selected Make recipes each execute all five mixed-owner stages,
with one O2/g3 compiler invocation. All18 raw payloads/bindings/pools/metadata
agree with their qualified objects. The independent baseline link literally
reproduces the frozen ELF. Original-substitution and selected links match the
declared complete-image prediction with **zero exclusions**: **364 changed
bytes = 362 code + two symbol-size bytes**, extent12->472. There are no symbol/
string-table permutations. All **5,948 other named functions**, **712 objects**
and **189,088 protected data bytes / 720 owners** remain fixed. Six full-image
corruptions are rejected. Production performs exactly one pinned target compile.

The public five-test suite replays freshly before installation and against the
installed source in both the primary tools namespace and an isolated overlay
of frozen dependencies. The real dirty tools sibling keeps its HEAD, full
status and dependency/extra-state hashes. Shared `make tools-check` passes.
The committed checkpoint requires both fresh replays again, Git blob checks
and a full current/frozen bank audit after tools-first/consumer-second commits.
Graphify receives scoped AST reconciliation for this owner and eight Python
modules with old-ID/qualification retention; it is not full-corpus extraction.

Private evidence bank:
`conker/build/game-actor-matrix-effect-150afe64-n227-private/`.
Starting commits: consumer **9f118425439929bfc7b76d5a82f2a71382908fb6**;
tools **6c6f06ee0977f371e9259a97f5b5f2eabe5db606**. Frozen inputs:
**7,244 current pins / 7,172 copied files**, plus compressed graph.
Selected source SHA-256:
`8faed8bbd37c9e9cae6c7c289f94ef9d4ca1c91f74b3901d5fb4da6167a0f538`.
Production ELF SHA-256:
`348e94d4f9e73b256bbd948940ce1133f6609dd6456cd86c7dcea8684dbbbbce`.

Review: Codex owns implementation and validation; **zero Claude calls**.
Shared machine/FP/runtime fixtures are reused under content pins; task suites
are fresh. Unchanged neighbor payloads do not warrant repeating unrelated
historical suites. No push, host edit/build/launch or parked-candidate changes.
Keep the full 90% goal active and audit the next ordinary Game routine.
