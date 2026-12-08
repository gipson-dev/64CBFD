# Radial-motion emitter C match - 2026-12-08

`func_151BC370` now replaces its zero-return placeholder in
`conker/src/game/generated_1E73B0.c`. All **132 words / 528 bytes** match, with
the original **144-byte frame**: **112 words emit directly** and **20 checked
replacement rows** restore independent load and arithmetic scheduling. There
are no inserted or omitted words. The other **56 owner functions**, all data
pools and all **332 previous owner guards** remain fixed.

The production recount is **4,912 / 5,527 (88.87%)**, Game **4,239 / 4,854
(87.33%)**, Init **492 / 492**, Debugger **181 / 181**, with **zero address
drift** and **615** still different. The present 90% threshold is **4,975**;
**63 more** matches are needed. Conversion rows and the denominator do not
change. The wider goal remains active.

## Behavior and interface

VA `151BC370..151BC580`, ROM `1E9820..1E9A30`. The recovered interface is
`s32(f32, f32, f32, f32, f32, f32, u8 *)`: position, motion delta and a state
pointer. It creates a random radial direction, adjusts it by the motion delta
and mutable clock scale, then submits three vectors, three floats and eleven
complete integer words to `func_151A26EC`. The integer provider result is
returned unchanged. The actual retail provider explicitly returns zero; the
tests also inject arbitrary integer results to qualify the forwarding contract.

The root has no direct JAL reference. Its sole aligned pointer is slot 4 of
the **seven-entry** `D_80089AFC` table, ROM `22E5CC` / VA `80089B0C`.
`D_80089B18` is the following separate predicate pointer, rather than an eighth
entry with the root's interface. The complete original 178-word invoker is
`func_151349D0`; it passes the first two floats in FP12/FP14, the next two in
GP6/GP7, and the remaining two plus the pointer on the stack. Root GP2 may
flow through the parent return and is preserved. The parent overwrites FP0.

Explicit local declarations preserve the integer RNG's `s32` result and the
floating RNG's `f32` result. The initial private implicit-float-RNG probe was
rejected, not adopted. `func_150ADA20` remains its existing exact handwritten
64-bit RNG implementation and receives no C conversion credit. The polar
provider is `void(s16,s16,f32,vertex *)`. The emitter's byte/halfword loads do
not by themselves prove narrow formal types: all eleven outgoing integer
words are retained, including `-1`, 203 and the two unsigned state bytes.
The recovered expressions preserve unsigned modulo 65/201, all rounded float
steps, the **124.0f** multiplier, and the late reads after the final RNG calls.
All six constant/clock declarations remain mutable; no shared header changes.

## Qualification

| Gate | Result and limits |
| --- | --- |
| Universal schedule | The only changed block is words 36..56. Both streams contain the same instruction multiset. Uninterpreted FP result and ordered FCSR-effect terms prove all five arithmetic primitives identical in order, every FP register and touched memory equal, and all live GP state equal. Only dead AT may differ. Five binding layouts include signed HI/LO carries and aliased clock/scale globals. Eight effective instruction controls fail. The domain is ordinary completed execution with a private O32 frame and valid incoming homes; raw precise fault or FP-trap prefixes are not equated. |
| Guest/reference | 512 cases / 1,536 original/raw/normalized runs, visiting all 132 words in each stream. All seventeen emitter argument words, three copied vectors, provider public-memory snapshots, complete public/private memory, integer results and saved GP/FP agree with the independent semantic model. Position representations include signed zeros, infinities and NaN payloads without arithmetic. Arithmetic fixtures are bounded finite single precision/RNE. Mutable providers and byte aliases are explicit models. |
| Native SDK32 | 512 cases at each of O0/O2/O3, 1,536 runs. Separate typed caller, LTO, strict aliasing, trapping UBSan, actual SDK `vertex` size/offsets, and matching SSE argument/return ABI. Every provider transcript and final public byte agrees. Four compiled wrong implementations alter angle masking, modulo, float multiplier and state offset; all produce different transcripts. Native replay uses separate state backing; aliases are covered by the guest and symbolic gates. |
| Complete original parent | 256 cases / 768 runs exercise all 178 parent words, all 132 child words, 226 child entries and 21 distinct child integer results. Every child entrance is independently reference-checked. The live parent frame and saved FP20..FP31/GP state remain intact. Predicate, release, null callback and repeated emissions are covered with explicit bounded provider contracts. |
| Guards/rebases | All twenty rows have expected-word, expected-relocation, removed-row and mutated-source-word controls, plus a duplicate row: 81 effective controls. Sixteen independent GNU links cover four layouts and signed HI/LO carries. The complete normalized owner equals the independently assembled original substitution. |
| Fault boundaries | 106 complete original/normalized access-cut pairs compare the full machine state, including PC, delay origin, memory, registers, observations and access counts. Literal normalized/original instructions are identical. No raw compiler fault-prefix or gameplay/hardware claim is made. |

The reused guest machine initially lacked NEG.S and the complete-parent test
needed SQRT.S. Private v24/v27 retain those failed harness probes; the focused
tools contain their qualified implementations. The first extracted assembly
object also lacked ELF function-type/extent annotations; v21 adds metadata
without changing any instruction. The initial dead-AT proof unnecessarily
required AT to differ even when globals alias; v23 accepts either dead value.
All failed probes remain retained separately from successful receipts.

## Actual Make, full image and production

An isolated consumer runs the normal preprocess, IDO, GLOBAL_ASM postprocess,
pad and assemble recipe for the complete owner, then the actual Make link and
progress rules. All **1,454 link inputs** are audited; **1,453 other objects**
are byte-identical. The candidate image exactly equals an independent link
using the original target assembly in the frozen owner. An independent full
byte prediction accounts for **512 changed bytes: 429 target-code bytes and
83 metadata bytes**, including **eight exact named-symbol permutations** and
the function-size update. Symbol and string tables are fully accounted for;
there are **zero exclusions** and **zero ELF growth**.

All **5,947 other named functions**, their bodies/addresses/extents, all progress
rows and **189,088 protected Game-data bytes** remain fixed. Production runs
the same one-owner Make recipe, links and recounts, then independently hashes
every recorded source/toolchain/build input, including 1,455 build objects
(1,454 linked objects and the unchanged unlinked `21D1B0.s.o` prerequisite).
The original private audit's 1,454 recorded-object assertion is retained as a
failed harness count; the read-only v35 continuation corrects this distinction
without reinstalling or rebuilding. Only the declared source, guard
ledger, owner object and ELF change. Production ELF SHA-256:

`e462ce08025b715cf2b69b79db9f4b3887a354d505a5e0230b0138aa103a1199`

All **seven focused checks** pass freshly in embedded and owned-overlay tools
namespaces both before and after installation. Shared tools smoke checks pass
in both namespaces. Unchanged shared padder suites are reused only through
their frozen source/fixture fingerprints; the focused replay rehashes its
frozen and allowed live inputs and recomputes the exact image prediction.
The earlier broad SDK build is not repeated because no SDK header changes.

Final tidying removes one trailing space from the proof module. Its Python
AST is identical; only the corresponding recorded source hash changes in the
tools manifest. Both namespaces rerun the complete scheduling proof. The
pre-tidying replay receipts remain valid by that exact AST/manifest comparison.

The new qualification bank contains **1,497 independent pairs / 187,718,124
logical bytes**, with every source/destination hash checked and the initial
60 pairs retained. Its manifest SHA-256 is
`c3b9e593b0e29af4bca3429b8ddb4ac19921803b07781eb9a6194182d7572ab7`.
Final formatting, commit and graph receipts are retained in the continuation
supplement rather than rewriting that immutable bank.

## Storage, preservation and continuation

The active evidence directory is
`conker/build/game-next-function-151bc370-n299-private`. Its frozen baseline,
initial independent 60-pair bank, successful/failed private probes and replay
receipts remain available. Older closed builds were compacted losslessly in
three recorded scopes: stored-size reductions total **1,159,625,427 bytes**.
Every logical hash is retained and **zero files are deleted**. The middle
scope has two command failures covering three deeply nested AST cache files;
their bytes are unchanged and they are not reported as successfully compressed.

The real dirty `64CBFD Tools` sibling is preserved. A separate owned overlay
qualifies its namespace using matching sibling files and frozen dependencies.
No Claude calls, remote push, host build or host launch occurs. The host has
no usable source checkout and its Release checkpoint remains frozen.

Graph maintenance reconciles the changed owner and ten task Python files
while retaining all **97,824 previous IDs**, unchanged neighbor annotations
and original assembly providers. This is a scoped AST reconciliation, not a
full-corpus re-extraction. Tools are committed before the consumer pin/source
and documentation checkpoint.

Continue ordinary Game qualification from this accepted checkpoint. Preserve
parked `1502C408`/`15008BF0`, baseline-only `1510D404`, the coupled decoder ABI,
N269 rounding, 27 absolute-stub classifications and the progress-span final
audit as open work before final 90% acceptance.

Replay with a fresh owned child of the prepared task bank:

```sh
CBFD_RADIAL_MOTION_EMITTER_151BC370_OUT="$PWD/conker/build/game-next-function-151bc370-n299-private/fresh-replay" \
python3 -B -m unittest tools.tests.test_game_radial_motion_emitter_151bc370_match -v
```

Private ROM/compiler/build inputs are required and remain outside Git.
The root README contains aggregate status rows only.
