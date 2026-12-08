# Actor placement matched - 2026-12-08

`func_15085430` now matches its complete **184-word / 736-byte** retail slot,
with the original **128-byte frame**. Total **4,910 / 5,527 (88.84%)**;
Game **4,237 / 4,854 (87.29%)**; Init **492 / 492** and Debugger **181 / 181**.
There are **617 different functions, zero address drift, and 65 more matches**
to the current 90% threshold of 4,975. The wider goal remains active.

## Recovered behavior and interface

The former three-word zero-return placeholder in
`conker/src/game/generated_B21B0.c` is a complete semantic C routine. It queries
placement, installs and restores the current actor/slot context around the actor
update, converts three signed coordinates, initializes position and heading
state, refreshes linked state, handles multiplayer flags, updates an optional
camera and dispatches event 4. The SDK actor is 812 bytes and has 26 slots;
the linked record is 428 bytes. Local vector and event types document the
12-byte position and eight-byte packet. The packet has five defined bytes;
the remaining three padding bytes have no invented portable-C contract.

The API is `void(struct127 *actor, s32 setupMode, s32 flag)`. Complete original
GP/FP liveness proves that all volatile return values are dead at the three
original JAL callers: `func_150054C4`, `func_1507D1D8`, and `func_15172D28`.
Their lengths are 213, 200 and 22 words. Both C caller declarations are repaired;
the byte-pointer wrapper explicitly casts its actor pointer. All functions,
relocations, pools and complete padded objects of **both companion owners**
remain identical. No dependent object is excluded from the image audit.

The placement provider `func_15084D70` remains unfinished and uncredited.
Its original 11-argument boundary ends with a nullable **word-output pointer**.
Explicit SDK casts preserve the promoted types of the existing legacy
declaration. Giving its zero-return stub a full definition prototype generated
four argument-home stores and changed a neighbor, so that experiment was rejected.
The provider body remains its original three-word placeholder. Geometry,
allocation, node traversal and transitive gameplay are bounded-service
boundaries rather than newly recovered behavior.

## Exact code and qualification

**148 words emit directly from the selected C; 36 relocation-aware expected-word
guards normalize the proved register allocation and late Y-load/store schedule.**
There are no insertions, omissions, profile changes or shared-tool changes.
The actual generated padder uses `asm/B21B0.s` and `jtbl_8009D970`.
All seven other raw and padded functions, all pools, the prior six owner guards
and the complete existing guard-ledger prefix remain fixed. The full padded
owner equals an independently assembled original-target substitution.

| Gate | Measured evidence |
| --- | --- |
| SDK32 layout and ABI | 25 actor fields, five linked-record fields, vector size 12, event size 8 / identity offset 4. Complete root and all three caller interfaces, original incoming flag home, and the existing 12-word void event wrapper are qualified. |
| Symbolic transfer | 28,672 whole-function pairs: all 256 heading bytes, 28 branch partitions and four independent symbol layouts. Actor index is symbolic across 0-25; signed coordinates, moving byte, full setup/flag/context words and nonselecting public bytes remain symbolic. Opaque providers have fresh public effects and volatile results. Calls, public/private state, saved registers and ordered FP primitives agree. Five effective controls are caught. Raw fault timing and arbitrary packet-padding equivalence are not claimed. |
| Guest/reference | 512 cases / 1,536 original, raw and normalized executions. All 183 feasible root words, 145 camera words, 34 query-wrapper words, 41 queue words and 12 event-wrapper words execute. All 26 actor slots, four actual camera input records, all heading/moving bytes and all 16 selected copied Y bit patterns are explicitly asserted. Adversarial public, link, private-output and identity changes test reload order. The second-wrap delay at `0x150855F4` is infeasible for the full u8 heading domain. |
| Native SDK32 | 512 cases at O0/O2/O3: 1,536 executions with a separately typed caller, LTO type checks, strict aliasing, trapping UBSan, SSE arithmetic and no contraction. Actual existing camera, query, queue and event C bodies execute. Anonymous untyped mappings preserve public addresses; an endian schema covers all used typed fields. CRC32 and Adler32 check complete call/snapshot transcripts, twelve private vector bytes and five event bytes. All 33,973 final public bytes/case are also directly compared. Physical native stack addresses are canonicalized rather than equated to the MIPS frame. Numeric operations use finite single/RNE; NaN payloads are only copied. |
| Native negatives | Eleven compiled controls produce owned exit-42 mismatch reports: coordinate sign/component, context restore, heading wrap/offset, state truncation, actor stride, late Y reload, event identity/opcode and private vector contents. A failed test-fixture declaration/header probe and an unused-variable control compile are preserved separately; unexplained crashes are not accepted as negatives. |
| Complete original callers | 768 cases / 1,536 full original/normalized caller executions. Root entrances are independently checked against the complete reference; calls, private live parent frames, saved GP/FP and continuations agree. Three effective GP/delay/home controls are caught. A separate 256-case / 512-execution replay forces all 256 signed mode bytes through the complete 200-word respawn caller and all 26 actor slots. It corrects the earlier broad corpus's overbroad mode-coverage label. Caller provider implementations remain explicit bounded models. Dead GP/FP/HILO/RA results are poisoned before continuation. |
| Guards, rebases and accesses | 145 effective guard controls through the actual generated padder, including expected words, relocations, missing rows, changed source words and duplicate rows. Twenty GNU links test four independent layouts for five data and six call symbols, including signed HI/LO carries. Three cases give 509 complete original/normalized access-prefix pairs, with a maximum of 239 accesses; the literal child/query/queue/event closure is included. Raw fault-prefix parity is explicitly not claimed. |
| Whole image | Actual Make compiles all three owners with nine compile/pad/assemble stages. All 1,454 frozen link inputs, an independent baseline and an original-code substitution are checked. The complete ELF prediction is exact: **585 changed bytes = 583 target code + two symbol-size metadata bytes**, zero growth/exclusions or symbol permutations. All 5,947 other named functions and 189,088 protected bytes remain fixed. Both companion objects and every conversion/progress row are unchanged. |

Both independent public tools namespaces pass seven focused pre-install groups.
Their full image receipt is explicitly reused by exact input hashes and a fresh
complete-image prediction; a broad Make/link replay module remains available.
The complete private caller corpus is retained while the public suite replays
18 selected seeds through all three callers. The owned second namespace copies
478 identical sibling files and uses 4,598 immutable baseline fallbacks, leaving
the dirty real sibling untouched. Shared tools wrapper checks pass twice.
After installation, three interface/symbolic/guest groups pass in both
namespaces; native/caller/guard/rebase/image receipts are reused by exact source,
whole padded object and production ELF identity. The task is
`tools.tests.test_game_actor_placement_15085430_match`; it requires the retained
local baseline and a fresh owned output child. No Claude calls or remote push.

Production uses three C compiler invocations with the existing O2/g3/MIPS2/O32
profile and normal pad/assemble/link/progress stages. Final source SHA-256:
`97e6f104e3bec2825d31c9cc73fe2516d5ca7b0b34bc1db3928494446de7ea9a`;
guard ledger: `a8f1776880e3cc0bdb1ac3698d3b77157c740b3f9a699c46f84228aa8085abc0`;
padded owner: `d4c8ddf71b027f4e3eb461c1c09b475a34f4ed7a01152f7f4f6b5c0674bbf403`;
production ELF: `7558566a31b9a3b77c782690514038e3bbd5e0d93489039a2c299ef56989be80`.

## Preservation and continuation

All completed experiments, failed fixture probes and independent input banks
remain available in `conker/build/game-next-function-15085430-n297-private`.
The earlier guest corpus's correlated inputs and broad coverage labels are
superseded by explicit actor/view/heading/moving/Y-pattern assertions. The
public replay checkpoint dependency was removed without changing production.
The original 36-pair inventory bank and the sealed N296/N295 banks stay intact.

Graphify receives a scoped AST reconciliation retaining all **97,538** old IDs,
all target-owner neighbor qualifications and both ABI companion owners. It is
not a full-corpus extraction. The sibling host path has no source checkout;
no host source/build/launch changes occur and Release stays frozen.

Continue with `func_1506AD30` (145 words), the actor update called by this
placement routine, after freezing this accepted source/tools/ELF baseline.
Its complete original boundary is captured; its other callers and owner
still need qualification. Preserve parked 1502C408/15008BF0,
baseline-only cache 1510D404 (zero candidate compiles), the coupled decoder ABI,
N269 rounding, 27 absolute-stub classifications and progress-span inventory
questions for final acceptance. The wider 90% push remains open.

The earlier requested old-build cleanup is complete: 10,293 obsolete generated
outputs were SHA-verified in two compressed archives before removal, saving
1,461,313,864 allocated bytes net of the primary archives. Their independent
bank copies and protected source/receipt/current/frozen inputs remain available.
This is the prior cleanup, with no duplicate recovery attributed to this match.
