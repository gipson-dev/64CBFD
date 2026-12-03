# 2850 - Actor death/state dispatch reconstruction and guarded match

Accepted 2026-12-03. `func_15053430`, owner `game_77AD0`,
VA `0x15053430..0x150535F4`, prepared image `0x808E0..0x80AA4`.
The retail routine occupies113 words /452 bytes with a56-byte frame.
Baseline consumer `73238fa723a6d0430e0291b821561c5854cfa3b1`, tools
`c27fbd34696fcde5a00a1a9b40149959cea3bf83`.

## Recovered behavior and ABI

The four-word typed zero-return placeholder is replaced with a complete
`s32 func_15053430(struct127 *actor)` body. The caller `func_150535F4` dispatches
it from a zero-health gate. Actor/state meanings beyond the measured field
operations remain inferred; the original address name is retained.

Actor ID255 takes the direct `func_15060F28(actor,1)` path and returns1.
Other valid actor IDs read definition flags through `D_800D1C90[id]`. A nonzero
byte at0x10E below240 requests helper mode9 and returns0. Otherwise flag0x20
may emit a coordinate effect at truncated x, truncated y+50, truncated z,
scale0.5, selector255, category0. Flag4 calls `func_1507D754` and retains its
result while preserving the captured definition flags across providers.

The remaining priority is flag2 (state42), flag0x80 (helper argument1200),
flag1, then flag0x40 (write1250 to the signed halfword table and call the actor
helper). The halfword table pointer and actor slot byte0x13F are read after
the preceding providers. A query result1 dispatches `func_150536D0`; result0
uses `func_15060F28`. Other query results return success without that final
helper. These ordinary completion paths return1.

The real812-byte SDK actor and existing compatible s32/actor-pointer caller
declarations are retained. Eight SDK offset/width pins include the definition
flag at offset0x28. Native table accesses use valid IDs0..186 or sentinel255;
unchecked invalid retail IDs are not added to the native C domain. Shared
headers, compiler profile, caller bodies and every other placeholder are fixed.

## Exact retail output and explicit compiler-layout restoration

**This is guard-assisted matching, not raw-C byte identity.** The selected
semantic C emits111 words/frame56. A read-only owned CFE/UOPT capture shows
that CFE emits the trailing fallback zero return and UOPT removes it. Both
producers and the driver complete; all58 owner bodies/bindings and pools are
identical between the traced and normal compile. Source-line, exit-tree,
scalar-ID and alternate profile experiments are preserved in the private bank.
One packet-only Claude review supplied hypotheses; its distinct return forms
were compiled locally and did not solve the tail. No advisory claim substitutes
for measured evidence, and no second writer or repository tool access was used.

Nine relocation-aware expected-word rows restore only this measured layout:
seven adjust existing unconditional return-branch displacements by two words;
two guarded insertions retain the original return branch and unreachable zero
result. The containing compiled words and their empty relocation lists must
match before either insertion applies. Existing `insert_after` support is
documented in [the contributor guide](../CONTRIBUTING.md#generated-slice-bss-ownership).
No padder or matcher rules change.

All111 semantic C words survive in order, with **zero omissions**. The inserted
branch executes the existing result-one word in its delay slot; the inserted
zero result has no reachable predecessor. The branch-delay-aware CFG map
distinguishes instruction locations from entry to that two-instruction return
step. Raw public state and access traces agree under ordinary returning o32
providers; raw instruction count, PC reflection and timing are not claimed
equal. The four restored streams are literal retail, including all113 words,
named bindings, frame, delays and the unreachable zero at index107.

Both complete padders, ten actual before/selected mixed-owner recipe stages,
and independent frozen-before-C plus original-ASM substitution produce the same
padded owner. All57 neighbors and raw/padded pools remain fixed. All18 guarded
word corruptions and18 unexpected-binding corruptions are rejected;204
unguarded word corruptions,26 binding corruptions and four insertion-value
corruptions remain visible. Twenty-five real GNU links and50 rebased guest
executions cover original addresses plus independently moved calls/globals at
low16 values0,0x7FF8,0x8000,0xFFF8.

## Execution and boundary evidence

The base guest corpus runs1160 cases across five streams (5800 executions),
visits all112 reachable retail words and all111 raw C words, and checks35
fault-prefix quintuples. Every flag byte, four rounding modes, provider changes,
volatile register/FPR clobbers, frames, memory and helper-boundary projections
are included. The four literal streams also agree on PCs and branch delays.

Native32 with the actual SDK, strict aliasing, trapping UBSan and explicit
float-cast-overflow checks passes1139 defined-domain cases at O0/O2/O3 (3417
executions), plus1139 separate-TU LTO cases. Twenty-one guest cases with invalid
native float-to-signed32 casts are excluded from the native corpus; all casts
that execute natively are finite and in range, including rounded y+50. Ten
source controls must return comparison exit42, and a wrong callback arity must
fail LTO type checking. Crashes and sanitizer traps receive no matching credit.
The arithmetic test backend is masked SSE binary32/truncation, not R4300
exception, trap, denormal or NaN-payload emulation. Literal MIPS identity is the
exact hardware instruction evidence.

An additional corpus uncouples mutations from flag bits:512 cases cover both
halfword tables at every256 slot index, and32 cover effect/query provider changes.
The expanded corpus passes8520 guest executions,5049 native executions and1683
separate-TU LTO cases per replay. Its original base cases retain all effective
native controls. Both pre-install tools roots rerun after this coverage change.

Three original JAL/delay windows run75 nested executions. Their actual incoming
actor registers are S1, A0 and A2; the latter is not assumed to be S0. Both
return0 and return1 reach the real call boundaries correctly. The entry ABI CFG
visits125 states, proves the saved incoming S0 is replaced by A0 then restored,
and identifies only index107 as unreachable. Whole unrelated parent functions
and transitive provider implementations are not claimed qualified.

## Production acceptance and continuation

The independent original-ASM reference, selected Make link, full-image predictor
and actual production ELF agree:
`d3147a1a2ba6f1d51fc1b4c4ada9894bacc7b64b7ca3be0b841743fd21920048`.
All340 changed bytes are accounted for:338 target code bytes and two extent
bytes (16 to452). There are no metadata permutations or comparison exclusions.
All5948 other named functions and189088 protected Game data bytes across720
owners remain fixed. Actual Make rebuilds one owner with its unchanged five-stage
recipe. All712 pinned production objects and remaining inputs are audited.
The complete guard history is unchanged apart from the nine appended target
rows; shared timestamps are suppressed only after that content isolation and
the Makefile/header/layout hashes are proved. Conversion rows remain fixed.

Shared tools-check and primary/isolated sibling pre-install and installed
replays pass. The real dirty sibling checkout remains untouched. The private
packet records retained-ID scoped Graphify reconciliation, tools-first local
commits, committed-bank replays and six drift controls as those gates close.
This is scoped AST reconciliation, not a full-corpus graph extraction.

Actual production recount: **4825/5525 (87.33%) total**, Game **4152/4852
(85.57%)**, Init492/492, Debugger181/181, zero drift and700 different.
**148 more** are needed for4973/5525 and90%. The root README changes only the
two matching aggregate rows. Next inspect `func_1516295C` and its13-argument
factory interface after this committed checkpoint closes. The90% goal stays
active. No push or host build/launch; Release, saves, held candidates and every
original private bank remain preserved.
