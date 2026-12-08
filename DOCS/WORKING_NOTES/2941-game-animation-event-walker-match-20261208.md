# Animation-event walker C match - 2026-12-08

`func_1506AD30` is adopted as complete semantic C in `conker/src/game_981E0.c`.
All **145 words / 580 bytes** match the retail routine, with its **80-byte
frame**. **83 words emit directly** and **62 expected-word replacements** close
the proved allocation, scheduling and equivalent payload-transfer differences.
There are no inserted or omitted words. All 327 owner neighbors, pools and
425 prior owner guards remain fixed.

The production recount is **4,911 / 5,527 (88.85%)**, Game **4,238 / 4,854
(87.31%)**, Init **492 / 492**, Debugger **181 / 181**, with **zero address
drift**, 616 different functions and **64 more** to the current 90% threshold
of 4,975. Conversion rows and the denominator do not change. The wider goal
remains active; the root README receives aggregate table updates only.

## Recovered behavior and declarations

The original slot is VA `1506AD30..1506AF74`, ROM `981E0..98424`. The routine
walks twelve-byte animation commands from actor offset `0x1C4`, using the byte
cursor at `0x138`, a floating frame limit and optional command filtering. It
copies the event's raw payload to `D_800D1580` and the same representation to
`D_800D1874`, dispatches a nonzero command through `D_800863FC`, and reloads
state after a callback. A changed sequence at state offset `0x28` replaces the
limit from state offset `0x08`; otherwise the byte cursor increments and wraps.
The live floating result comes from `D_800D1878`. Actor type 4 returns zero
before the ordinary global resets. The original 900-frame barrier can continue
looping indefinitely; no artificial exit or bounds check is introduced.

The recovered interface is `f32(struct127 *, f32, u8)`. Reaching definitions
prove the mode is zero or one at all four original call sites. The initial 19
words match, including the complete incoming GP6 home and internal byte mask.
Guest cases also cover every low mode byte with high incoming GP6 words, and
the typed native caller explicitly converts to `u8`.

The event payload has an actual raw-word/floating union. Two SDK anonymous
unions preserve existing fields and sizes while adding `actor.animationFrame`
at `0xB4` and `state.animation.sequence` at `0x28`. Actor/state sizes remain
812/64 bytes. The timeline's previous-frame store uses the new floating member.
Both semantic C callers, `generated_A9260.c` and `generated_B21B0.c`, use the
recovered declaration and retain identical complete padded objects.

The original interface receipt's "only current semantic C caller" wording was
incorrect: the timeline owner is also C. The second-caller qualification and
complete-caller corpus supersede that claim. The previous checkpoint is
[Note 2940](2940-game-animation-event-walker-private-qualification-20261208.md).

The first callback region has 165 inspected slots, six null slots and 156
distinct code entries, including the unused index-zero no-op. The following
non-code word and next table are not treated as part of that same registered
population. Conservative original-code analysis covers 587 routines, 16 switch
tables and nine opaque frontiers. Four explicit normal-O32 provider cuts and
the typed nested dispatcher establish the zero-argument callback interface for
that population. This is a stated ABI contract, not a claim about arbitrary
custom helpers, hardware or gameplay execution.

## Qualification

| Gate | Result and limits |
| --- | --- |
| Universal transformation | An inductive cutpoint bisimulation checks 112 partition pairs across four binding layouts, including both loops, all 144 reachable words, independently audited live GP/FP inputs and the RA epilogue cut. Fifteen effective instruction/alias controls fail as intended. Public aliases are arbitrary within fault-free aligned accesses and the ordinary O32 private-frame contract; FP operations use shared ordered primitives and ambient FCSR tokens. |
| Guest/reference | 926 cases and 2,778 original/raw/normalized executions. Public bytes, pre-callback observations, exact result bits and saved GP/FP agree. All 144 reachable original words execute; unreachable word 111 remains present. Callback effects are explicit adversarial void-provider contracts. |
| Native SDK32 | 926 cases at O0/O2/O3, 2,778 executions, separate typed caller, LTO type checks, strict aliasing and trapping UBSan. Complete callback/public transcripts have independently checked CRC32/Adler32 and final bytes are directly compared. Five compiled wrong implementations produce owned exit-42 failures. |
| Native return ABI | The retained x87 probe quiets `7FA54321` to `7FE54321`; that one result-bit change exactly explains both transcript hashes. `-msseregparm` on both native caller and callee preserves the bits. Production guest O32 flags are unchanged. |
| Complete original callers | The 479-word `1505B9C4`, 287-word `1507BDB0` and 184-word `15085430` execute 1,536 cases / 4,608 original/raw/normalized-child runs. The corpus reaches all four call sites, including both timeline sites and zero/nonzero live FP0 results. Every child entry independently checks public state, callback observations, result bits, saved GP/FP and the parent's live private frame. Eight effective controls include dropping the live FP0 continuation and corrupting the caller frame. |
| Connected caller limits | Placement retains the previously qualified literal camera/query/queue/event closure. Other parent services are bounded normal-O32 register-boundary models. Numeric parent arithmetic uses finite single precision/RNE. The root's NaN payload and return-bit cases are qualified separately. |
| Guards and relocations | All 62 rows have expected-word, expected-relocation, removed-row and source-word controls, plus a duplicate-row control: 249 effective controls. Sixteen GNU links cover four layouts/eight data symbols and signed HI/LO carries. No insertion or omission is used. |
| Access/nonreturning boundaries | 203 complete original/normalized access-cut pairs agree in full machine state across three cases, up to 90 accesses. Fifteen executions cover five nonreturning 900-or-higher/infinity prefixes. Raw C fault-prefix equivalence and arbitrary termination are not claimed. |

## Shared header, complete image and production

An isolated consumer copy first reproduces the frozen baseline ELF exactly.
Actual Make then executes **714 compiler invocations across all 698 C owners**,
including every GLOBAL_ASM postprocessing path and mixed compiler profile.
Of the other 697 owners, **688 complete objects are byte-identical**. Nine have
changes only in nonallocated `.mdebug` data: every other section payload,
function, relocation and data pool is identical. All ELF bytes, section
properties and ECOFF table ranges/padding are accounted for. The existing
linker script explicitly discards unselected sections. No object is excluded
from this audit and no debug exception is added to the whole-image gate.

The first build attempt exposed omitted assembly inputs in the private copy.
Those inputs were independently captured, 296 completed owners were retained,
and the remaining 402 owners completed successfully. The failed compressed
diagnostic is preserved. A separate unlinked Make prerequisite is frozen
explicitly; all 1,454 actual link inputs are independently audited. The initial
independent reference link also exposed GNU ld's input-basename file symbol;
using the production basename closes that fixture difference without ignoring
symbol or string tables. Failed probes are retained, not counted as passes.

The candidate and independently assembled original substitution produce the
**identical complete ELF**. The independent full-byte prediction accounts for
**414 changed bytes: 412 target-code bytes and two function-size bytes**, with
zero exclusions, zero growth and no named-symbol permutation. All **5,947 other
named functions**, their addresses/extents, all conversion rows and **189,088
protected Game-data bytes** stay fixed.

Final source tidying removes redundant includes and improves comments/guard
descriptions. A separate token comparison proves that all C tokens and all
non-note guard columns remain unchanged. Production runs the normal Make
preprocess/IDO/postprocess/pad/assemble stages for the three changed C owners,
then links and regenerates progress. All 1,454 production link inputs are
hashed; only the declared seven inputs differ. Production exactly equals the
independent prediction:

`37be11fe7c9ff969f99d1722dc3ebc40a9574307b5ce06ee16f5a263f9a42b93`

All eight focused checks pass freshly in both embedded and owned-overlay tools
namespaces before and after installation. Shared tools smoke checks also pass
in both namespaces. The 698-owner build/image receipts are explicitly reused
by the focused replay after fingerprint checks; unchanged shared padder suites
are reused by their frozen helper/fixture identities, not described as fresh.

## Preservation, graph and continuation

`conker/build/game-next-function-1506ad30-n298-private` retains the successful
and failed probes. The earlier immutable bank's 1,561 independent pairs remain
verified. A new bank adds **211 independent pairs / 48,052,646 logical bytes**,
including the new symbolic/caller/header/image evidence and tools sources.
Its manifest SHA-256 is `cacbc0015870d19e66a7656b18a67ef93193780b08c67b6aac669920fa3b2e32`; its manifest and seal are independently
copied. The initial N298 and sealed N297/N296/N295 banks remain intact.

Lossless compaction of 831 closed replay/bank files preserves every logical
hash and deletes nothing. The measured C: free-space increase during that step
is 229,433,344 bytes; free space may subsequently vary with active builds.
The real tools sibling's HEAD, dirty status and recorded dependency/extra-state
hashes remain unchanged. Its qualified namespace is an owned overlay. No
Claude call, remote push, host build or host launch occurs. The sibling host
has no usable source checkout and its Release checkpoint remains frozen.

Graph maintenance uses scoped AST reconciliation of the three owners, SDK
header and 18 task Python files, retaining all 97,678 prior IDs and existing
neighbor/provider annotations. It is not a full-corpus extraction. Continue
from the committed production checkpoint by qualifying the next ordinary Game
candidate. Keep parked `1502C408`/`15008BF0`, baseline-only `1510D404`, the
coupled decoder ABI, N269 rounding, 27 absolute-stub classifications and the
progress-span final audit open before final 90% acceptance.

Replay with a fresh owned child of the prepared task bank:

```sh
CBFD_ANIMATION_EVENT_WALKER_1506AD30_OUT="$PWD/conker/build/game-next-function-1506ad30-n298-private/fresh-replay" \
python3 -B -m unittest tools.tests.test_game_animation_event_walker_1506ad30_match -v
```

The local frozen inputs and toolchain are required; private ROM/compiler/build
inputs and raw receipts are not added to Git. Tools are committed before the
consumer pin/source/documentation checkpoint. The wider 90% goal stays active.
