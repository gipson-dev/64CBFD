# Nearby-leaf visibility collector guarded match

`func_1518652C` is recovered in `conker/src/game/generated_1B1600.c` with
its proper six-argument `s32` API. The retail interval is VA
`1518652C..15186794`, ROM `1B39DC..1B3C44`: **154 words / 616 bytes**, with
an **880-byte frame** and no alignment tail. Selected C SHA-256:
`fd0e7848e3cfce70baacaaf23fc0e881212777e433a3fd730a71dd3b17dfeabb`.

The production recount is **4,953 / 5,527 (89.61%)**, Game **4,280 / 4,854
(88.17%)**, Init **492/492**, Debugger **181/181**, zero address drift and
574 different converted functions. **22 more** matches reach the current
90% threshold. Only this collector earns new matching credit.

The routine selects context zero and obtains up to sixteen nearby leaf
pointers. Zero leaves return zero. Otherwise it clears a 187-word visibility
bitset and consumes the leaf streams in reverse order, starting at byte 14.
A zero byte terminates a stream. A high-bit token loads a 15-bit absolute
index; other unsigned bytes add relative deltas. Indices below `0x1760`
qualify, with the optional global filter requiring table byte 1. The routine
sets the corresponding bit and tracks the unsigned maximum index.

It copies the active database base, publishes the bitset end, stores wrapped
32-bit X/Z query bounds and calls the existing handwritten output helper
while the bitset is alive. The signed output count is the returned cursor
difference divided by the actual 20-byte `ClipVertex` size. The recovered
vertex prefix pins XYZ, three halfwords and the two retained bytes.
Unresolved names remain address based; the comments describe observed roles.

The raw semantic C is **152 words / frame 880**, with **23 literal same-slot
word agreements**. This is a **guarded match**, using **110 relocation-aware
expected-word rows, two short-token phi insertions and no omissions**.
Those figures describe different stages and must not be added as a direct-C
word percentage. The complete prior CSV prefix and twelve prior owner guard
rows are unchanged. No placeholder or whole assembly body is substituted.

The structural stage retains the 152 raw instruction rows. It splits two
speculative short-token additions into `AT=token` delay slots and actual
short-path additions; long tokens overwrite the index before use and the
domain gate overwrites AT before reading it. It moves an existing reverse
cursor decrement to the loop head, redirects empty streams to the latch,
and closes the filtered delay slot. It also moves existing final bitset
argument preparation and maps four closed maximum-scalar spill accesses
from `SP+3C` to `SP+34`. Escaped arrays and saved-register homes stay fixed.
The resulting 154-word schedule has 78 literal agreements before allocation.

A separate must-equality CFG analysis proves the **transformed 154-word
program versus retail**, with fixed operators, shifts, immediates and named
bindings. It covers **165 states, 357 checks to fixed point and all 154
instruction nodes**, including branch-likely nullification, delay slots,
loops, HI/LO, memory addresses/store values and the four helper boundaries.
Seventy-six register fields are rebound only after that proof. Saved GPRs,
GP, SP, FP and RA must also agree at every helper boundary. Root code has no
FPR instructions. Opaque paired provider effects assume the independently
checked arities **1, 4, 2, 4** and common ABI state. Five effective static
controls reject predicate, output argument, store, operator and binding errors.

This all-path allocation proof does **not** prove raw-152 to transformed-154
equivalence. The structural argument has explicit role/liveness checks and
the bounded semantic evidence below. Portable C behavior for aliases into
the function's private frame, arbitrary malformed streams and deep provider
rendering is not claimed. The literal padded routine is independently
identical to retail, including all private state in the tested machine cases.

The focused evidence includes:

- Actual SDK layout/API checks: **22 pins and 92 effective IDO/native rejects**,
  covering all six root lanes, four provider APIs, 20-byte vertices, their
  seven fields/alignment, 64-byte leaf pointer array and 748-byte bitset.
- Guest semantic comparison: **1,280 cases / 2,560 executions**, reaching all
  154 retail and 152 raw words. All **11,489 public bytes**, ordered calls,
  before/after provider snapshots, live bitsets and saved GPR/FPR/SP agree.
  Independent decoding covers all 187 words, all 256 flag values, all sixteen
  leaf slots, reverse order, token boundaries, provider mutations, wrapped
  bounds and signed cursor counts.
- Literal original-versus-padded comparison: **437 fired access-prefix cuts**,
  four complete machine runs and **twelve private frame aliases**. Full CPU,
  RAM and traces agree. A bad saved-S0 control is rejected.
- Native C: **512 cases each at O0/O2/O3**, two typed translation units,
  strict aliasing, UBSan traps, O2/O3 LTO and fatal type mismatch checking.
  All live public snapshots and all 748 bitset bytes compare byte for byte.
  Exact vectors use 32 complete bases, 2,368 delta blobs and 44 mask blobs;
  no retained byte is masked. Twelve semantic C controls fail effectively.
- The retained bitset-end pointer is observed during the final provider while
  the local object is alive. Final native serialization uses that captured
  token without evaluating a dangling C pointer. Guest RAM retains the
  literal pointer after return. This boundary is explicit, not a masked check.
- The only literal caller is the existing 711-word `func_15186794`.
  A connected **42-word call-and-consume window**, under its stated scene
  preconditions, passes **256 cases / 768 executions** with all 42 words
  reached. All six root lanes, matrix selection, output limit, finite actor
  truncations and the returned seventh argument to existing `func_151873E4`
  agree. Three caller controls fail. Complete parent semantics are not claimed;
  its entire original body remains unchanged in both owner audits.
- Both complete **32-function padders** equal independent original-assembly
  substitution. All 31 other raw/padded bodies, bindings and pools stay fixed.
  **Sixteen GNU rebased links** check thirteen bindings and signed-low carry;
  **220 stale-word, two binding and five emission/placeholder controls** reject.

The seven reusable roles pass freshly in the embedded tools namespace and an
independent sibling overlay, both before and after installation. Each replay
pins all frozen/live/compiler-context inputs, compiles both complete owners,
proves the static contract and regenerates native vectors. The actual private
Make and 1,455-object audit receipts are explicitly fingerprinted reuses in
the image role; its complete byte predictor runs fresh. Shared checks pass in
both namespaces, with **10,492 unchanged helper/fixture fingerprints** checked.
The real sibling's 358 dirty states remain untouched.

Private actual Make uses the existing three-stage, one-IDO owner recipe and
equals the independent padded reference. Normal production runs the complete
**704-IDO** dependency plan without force-old overrides or profile changes.
Ready dry and actual Make require zero additional IDOs. Progress conversion
rows remain unchanged. All **1,455 objects**, 5,947 other named functions,
**189,088 protected bytes / 720 data owners**, layouts, ASM, headers, symbols
and the complete linker map are audited. Other 1,454 objects are byte-identical.
The complete image delta is **539 bytes: 497 code and 42 metadata**, including
two closed symbol-order permutations, with zero growth and **zero exclusions**.
Five predictor controls reject unrelated header/code/data changes.

Production ELF SHA-256:
`19ed73466b8843c37e46b0c757ab3fe8d77f6beb6fa2f58568bbdbbb7dc12b6a`.
Both independent padded owner hashes:
`8c6a70a3592cacc20fb037d90662899ad4aa44a21debbdfff8a2247f471a57a2`.
The read-back private bank protects selected source, guards, stopped probes,
original inputs and evidence before installation. Final checkpoint receipts
record bank, tools/consumer commit, graph and all older frozen-input hashes.

Stopped fixture attempts remain preserved. Guest v23 placed its filter at
the stack address; v24 corrected the fixture address. Native v33 used one
generic pointer encoder where a valid one-past vertex pointer could equal
another object's start; v34 uses typed vertex/matrix/filter encoders and
retains the same exact vectors. Literal v32 reached the saved-register
negative control, whose expected assertion is handled in v35. Image v39's
last negative control tried a BSS cell through a PROGBITS accessor; v44 uses
an initialized data cell. None required a production-C change.

Codex owned all writes. Claude budget **2, attempted 2, completed 2**, each
through the verified existing claude.ai/firstParty Pro route, with tools and
MCP empty and zero tool calls. The first frame question prompted a lexical
scope screen that did not improve the fit; its claim that the selected base
formed before context was corrected to after context/before collection.
The final review supports only transformed154-versus-retail154 allocation
congruence. Its helper-contract concern was independently checked against
the original provider bodies and typed interfaces; saved boundary equalities
were strengthened and pass. Its raw structural-proof limitation is retained
explicitly above. Packet/response hashes and the disposition live with the
ignored receipts; no unresolved review finding is represented as proof.

The read-only sibling host audit finds a legacy, non-Git generated stub and
separate ROM/symbol configuration. Active-host provenance is unestablished;
no host patch, regeneration, build, save or frozen Release change is made.
No live hardware or gameplay acceptance is claimed.

Continue ordinary Game matching toward the remaining **22**. N330, N332,
N339 and N344 remain private and uncredited; the final 27 assembly inventory
stays closed. A useful next screen is the retained `func_1509E3DC` switch,
with original caller lanes and complete jump-table/provider qualification.

The final commit check caught trailing whitespace on one blank line in the
generated allocation-proof module. The stopped v48 package, seal and failed
commit logs are retained. Final package v68 removes that whitespace, with an
identical Python AST, and updates only the native fingerprinter's seal path.
All semantic role sources and C/compiler inputs remain byte-identical.
Fresh final-seal fingerprints, baseline/selected owner compiles, the complete
allocation proof and its controls pass in both namespaces. The full seven-role
pre/post suites described above are explicitly reused under those unchanged
semantic fingerprints after this bookkeeping repair; they are not called new
full-suite runs. The production build and complete image remain unchanged.
