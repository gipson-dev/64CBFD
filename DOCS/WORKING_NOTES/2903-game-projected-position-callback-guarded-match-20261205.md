# 2903 - Projected-position callback guarded match

Verified 2026-12-05. `func_15108E10` in `generated_135D00.c` replaces its
zero-return placeholder with the complete projected-position callback. Its
linked body matches all **123 words**, with the original **200-byte frame**.
The source compiles to 96 same-index words; 27 expected-word guards preserve a
proved instruction schedule and two closed FP register-allocation regions.
Every raw word has unique provenance. No words are inserted or omitted.

Production recount: **4,876 / 5,525 (88.25%)** total and **4,203 / 4,852
(86.62%)** Game, with zero address drift and 649 still different. Init remains
492/492 and Debugger 181/181. The 90% threshold is 4,973 accepted matches;
**97 more** are required. Conversion rows and their denominators are unchanged.

## Recovered behavior and ABI

The callback takes one owner pointer and returns `s32`. It captures the state
derived from the owner's model pointer and state offset. It builds a rotation
matrix, stores the current height, scales its nine rotation components by
`D_800A2494` (`0x3E20C49C`), and transforms the fixed `(0, -1108, 0)` point.
It then submits a 15-argument collision query. The first two float arguments
use **F12/F14**, as required by the actual provider's hard-float ABI.

On a zero query result, it copies the retained projected point to the output
position. It truncates each coordinate to signed 32 bits and writes its low
halfword to the current target node, reloading the target pointer before each
store. It reads the captured state's live mode to publish the target mode and
returns **one**. The state pointer remains captured even if a helper changes
the owner's model pointer; exposed matrix and projected buffers remain live
through the later query.

The complete aligned ROM census found no direct J/JAL entry references and
one pointer literal, ROM `0x22FBD0`, at `D_8008B0F0[8]` of 24 entries. The
41-word `func_151603FC` dispatcher calls it through JALR at `0x15160468`.
Its return value is observed: zero releases the owner; nonzero retains it.

The original rotation and point-transform providers have byte-exact current
slots. `func_150AC9C0` has a 617-word original body and remains a three-word
placeholder in the current image. Its original prologue and argument consumers
establish the ABI; target tests use a bounded provider contract. This change
does not restore that provider or claim complete collision gameplay.

## Source and object qualification

- The existing owner route has **three stages**: IDO, generated-object padding,
  and GNU assembly. The retail `-O2 -g3 -mips2 -o32` profile is unchanged. Both
  private baseline and selected routes were executed; production used one
  additional compiler invocation for this owner.
- Both generic and generated padders reproduce the independently assembled
  original function in the complete owner. All ten raw and padded neighbors
  are unchanged. This owner has eleven C definitions and no GLOBAL_ASM bodies.
- The 27 guards preserve 123 raw words through one commutative integer add,
  independent query-argument scheduling, and FP register transport. Branch and
  call locations and all five relocation identities stay fixed: three JALs
  and one HI16/LO16 pair. Four stale-word/binding controls fail closed across
  both padders. The existing guard-ledger prefix is preserved.
- Raw register-use metadata changes are explicitly accounted for: GPR bits
  add `t3/t4`, and the FPR mask adds `f14`, corresponding to actual new body
  definitions. Every other raw allocatable pool is fixed. All padded pools
  and padded register metadata remain unchanged. No pool is excluded from
  the audit and no rodata symbol is forced.
- The eight reserved automatic bytes keep the retail frame and exposed-buffer
  layout. The reconstructed local name is a compatibility choice, not a claim
  to have recovered an original unused-variable declaration.

## Behavioral and integration evidence

The closed symbolic comparison covers eight terminal segments across both
stack phases. It compares all 200 frame bytes plus 16 incoming bytes at helper
calls and return, ordered public accesses, arbitrary ABI-conforming helper
effects, retained private buffers, and FP value/status operations. Six wrong
state, height, subtraction, output, coordinate and mode controls are rejected.

The independent concrete contract runs **680 cases / 2,040 executions** across
retail, raw C and padded streams. All 122 reachable words execute; word 115 is
an unreachable duplicate. Coverage includes four rounding modes, two stack
phases, hit and fallback paths, live pointer/height/mode/scale changes, retained
matrix/projected mutations, and signed conversion and low-halfword boundaries.
Normalized streams compare literal state and accesses. Raw C comparisons
preserve ABI-visible results without claiming caller-saved FP scratch identity.

Separate native SDK32 target, provider and typed-caller translation units run
**4,096 executions** through direct and volatile routes at O0/O2/O3/LTO.
Strict aliasing, trapping UBSan, LTO type checks, all four rounding modes,
complete public state, initialized private-buffer observations, all 15 query
arguments and FP status agree with the independent transcript. Providers read
private buffers only while those buffers are initialized and alive. Eight
wrong-source controls change the result. These tests cover valid disjoint
objects, finite binary32 inputs and signed-32 conversion results; they do not
claim hardware trap or NaN-payload equivalence.

The complete original dispatcher runs **128 scenarios / 608 executions**:
112 callback cases, eight expired-owner cases and eight skipped-callback
cases. Positive runs reach 40 of its 41 words; result controls reach all 41.
Poisoned zero results release the owner, while `0xFFFFFFFF` retains it. The
release provider remains bounded. All 122 reachable child words execute.

Literal retail/padded fault-prefix checks cover **189 cut pairs, 189 sparse
pairs and 24 invalid guest pointer/stack pairs** at 69 distinct access sites.
Twenty-two invalid pairs reach a fault. These checks do not claim invalid-C
or raw scheduled fault-PC equivalence. **Sixteen actual GNU links** cover the
global and three helper bindings across HI/LO carry and JAL address seams.

The independently linked original substitution and candidate both equal a
zero-exclusion, full-ELF prediction. Exactly **404 bytes** change: 364 code
bytes and 40 metadata bytes, including the 12-to-492-byte symbol extent and
four symbol/string permutation positions. All **5,948 other named functions**,
all **189,088 protected data bytes** and all **712 production objects** are
audited; only the intended owner object changes. There is no ELF growth.

Production ELF SHA-256:
`e55acf80867eec1de758c019627f0481f5aa9e999cedac91172a2f2b77bf6f70`.

## Replay, documentation and continuation

The twelve-file `game_projected_position_15108e10` packet includes the source
and ABI census, normalization provenance, symbolic proof, both padders, guest
and native contracts, complete dispatcher, literal prefixes and rebases.
Pre-installation and installed five-group suites pass in the embedded tools
namespace and an independently resolved frozen sibling overlay. The real
dirty `64CBFD Tools` checkout is read-only and preserved. The first packet
replays exposed a missing CSV import and an omitted standalone assembly size;
their failed fresh outputs are retained. Neither issue changed the selected C,
guards, behavioral contract or production prediction.

`make tools-check` passes. Commit tools before the consumer and its pin. The
retaining scoped Graphify refresh audits eleven C definitions, ten unchanged
neighbor annotations and eleven task Python files; every old graph ID is
retained. This is not a full-corpus extraction. Observe actual detached hook
writers to completion before final publication and audit.

The root README changes only its two aggregate matching rows. Details belong
here and in the linked DOCS indexes. Preserve all predecessor banks and seal a
new committed baseline plus an independent private-artifact bank. No remote
push or host-port edits/builds/launches are part of this match; the frozen
host Release stays untouched.

The next read-only lead is `func_15109120`, the same owner's 185-word body
within a 188-word layout slot.
Its source, ABI, helpers and behavior still need complete recovery and
qualification. It receives no matching credit from this checkpoint. The
75% intermediate goal is superseded by the active **90% total** target.
