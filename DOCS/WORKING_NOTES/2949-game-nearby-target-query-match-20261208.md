# Nearby target query C match - 2026-12-08

`func_1507FFD8` is recovered in `conker/src/game/generated_AC030.c` as
`s32 func_1507FFD8(NearbyActorAC030 *actor)`. Its **135-word / 540-byte
body** and **three retained alignment words** fill the original **138-word /
552-byte slot** at VA `1507FFD8..15080200`, ROM `0AD488..0AD6B0`.
The complete slot is byte-exact. Semantic C naturally emits **133 words**
and a **168-byte frame**. **66 expected-word/relocation guard rows** close
the allocation and scheduling relation to the original **135 words /
176-byte frame**, including **two required original F24 save/restore
instructions**. There are no omissions, C padding operations or new pools.

The actual production recount is **4,918 / 5,527 (88.98%)**, Game
**4,245 / 4,854 (87.45%)**, Init **492 / 492**, Debugger **181 / 181**.
There is **zero address drift**, with **609** still different. The current
90% threshold is **4,975**, requiring **57 more** accepted matches.
Conversion rows and the denominator stay fixed. The goal and final
**27 absolute-C symbols / progress-span inventory audit** remain open.

## Behavior and actual objects

The routine queries area type 4/subtype 5 at the actor's truncated XYZ
position. If null, it queries subtype 11 after reading the position again.
A nonnull result gates the search. It then snapshots the three group IDs
in `D_80086C50` and squared range in `D_8009BD04`. Retail IDs are 21, 22
and 23; range bits `49742400` represent 1,000,000.0f. Each group fetches
its current head from `D_800DCE50`, then follows the live link at offset 8.
Actor XYZ starts at 0x14 and node XYZ at 0x98. Strict single-precision
squared distance selects nearby nodes. The next link is reread after the
matrix query so service changes to it remain visible.

`func_15037698` receives the signed actor slot from unsigned address
subtraction and division by **0x32C**, two zeros, captured node coordinates,
a real **three-float output array**, limit 90.0f and two final zeros.
A nonzero result returns full `s32` 1; exhausting all groups returns 0.
Owner-local SDK32 declarations qualify actual extents: **812-byte actor**,
**164-byte node**, **12-byte groups** and **12-byte output array**. No C
overread or shared-header/profile change is used. A candidate that
reloaded the range after services was rejected for the wrong lifetime.

## Interface and closed instruction relation

The only direct caller is the complete original **289-word
`func_1507EFD0`**, in the same owner. Its JAL at `1507F364` loads the
current actor from `D_800D154C` in the delay slot. The result controls
sequence chunk 3 and the later sequence continuation. Current actor is
reloaded after the update service, including when that service changes
the global actor. The caller's unfinished C is unchanged and uncredited.
There are no unclassified direct JAL hits or aligned root-pointer literals.

All **133** raw instructions are retained once. A **22-word setup
permutation**, closed GP/FP mappings, private stack roles and a
known-nonzero shared zero-test gate account for normalization. Physical
GP save/restore registers stay fixed. The raw output and one-past group
cursor share a numeric address; retail separates their object roles.
The matrix provider takes coordinates by value and writes exactly the
12 output bytes without observing or retaining the private address.

Moving the live 90.0f limit from F22 to **F24** writes a further
callee-saved FP pair. Original `sdc1 F24` and `ldc1 F24` are required to
preserve incoming state and are the only two insertions. There are no
invented arithmetic operations, sinks or dummy locals. Generated/generic
runtime payloads and independent original-body substitution agree. All **15 raw
and padded neighbors**, pools and the **32-row prior owner guard prefix**
remain fixed; the owner now has **98** rows.

One packet-only Claude advisory completed in safe mode with tools,
MCP and skills disabled. Its FP-preservation observation was independently
confirmed. Its suggestion that node coordinates remain live after the
matrix call was corrected: they are consumed before that call. Writing
nonvolatile F24 still requires preserving its incoming value. Named
coordinate/invariant variants did not improve the natural 133 words;
a literal group initializer changed snapshot timing and added a pool,
so it was rejected. The advisory supplies no acceptance credit.

## Qualification and linked evidence

| Gate | Result |
| --- | --- |
| Complete relation | 133 raw to 135 original words, **eight symbol layouts**, **133 effective single-word controls**, 64 setup-role cases. Two required preservation insertions; zero omissions; three alignment words retained. |
| Guest/reference | **249 cases / 747 executions**, **717 reference provider calls**. Public RAM, pointer gates, full result, mutable group/range/head/next state and saved GP/FP agree. Incoming F20..F31 are seeded and preserved. |
| Access cuts | **208** original/normalized complete-state pairs. Missing-F24-save, missing-F24-restore and output/end-role collision controls are effective. |
| SDK32 native | **143 cases per O0/O2/O3 / 429 executions**. Separate typed caller/root, LTO, strict aliasing and trapping UBSan. Six compiled controls reject area-subtype, strict-range, threshold-lifetime, actor-stride, angle-limit and full-result defects. Actual extents and every defined public byte are checked. |
| Complete caller | **105 cases / 315 executions**, **74 root entries**, every reachable word of the complete 289-word caller. Two effective result/chunk controls. Countdown, timer, mode, level, input flags, key shifts and actor reload paths covered. |
| Connected providers | **144 cases / 432 executions**, complete original **72-word `func_150A3194`** and **122-word `func_15037698`**. Actual filters/query coordinates, pointer returns, null matrices, basis/source aliasing, strict angle bounds and exactly three output stores checked. Deeper services are explicit contracts. |
| Guards/rebases | **66 rows / 337 effective controls**, including six insertion-pair controls; **16 GNU links**, four layouts, six relocated symbols. Stale words, relocation changes and missing/wrong preservation instructions fail closed. |
| Full owner | All **15 other raw and padded functions**, named relocations, pools and prior guards fixed. The complete generated container equals independent original substitution. Generic text/functions/named relocations and all nonmetadata sections agree; it omits 19 original zero-size global assembly labels, with the exact symbol/string/relocation-index differences audited. Production retains these labels and uses the generated route. |
| Whole image | Actual Make, independent original substitution and full prediction agree with **zero exclusions** and no growth. **1,454 linked inputs / 1,455 recorded objects**, including unlinked `21D1B0`; 1,454 other objects and **5,947 other named functions** fixed. **406 target-code bytes + two symbol-size bytes** change; zero symbol permutations. All **189,088 protected data bytes / 720 owners** and conversion rows fixed. |

Coverage is separate for each original program, never a union of indices
from unequal lengths. Root indices **94, 98, 99, 100, 114** and caller
indices **33, 62, 121, 128, 133, 263** are unreachable fixed-divisor guards
or duplicate likely-branch fallthroughs. Area-provider index **55** is
likewise a duplicate load. Matrix-provider indices **10..17** belong to
the bypass path excluded by this root's zero argument. These words remain
in the complete literal proof; execution of them is not claimed.

Native cases use finite actor coordinates for defined float-to-integer
conversion. Invalid actor conversion, incoming-home mutation and
stack-actor cases are guest-only. Node NaNs/infinities and strict distance
boundaries are covered without integer conversion. Numeric observation or
retention of relocated private stack addresses, raw precise-fault
equivalence, deeper service implementations and transitive gameplay or
hardware acceptance are outside these contracts. Original and normalized
streams are literally identical and compare complete state.

The unchanged recipe is **IDO 5.3 O2/g3/mips2/o32**, **three stages / one
compiler invocation**, generated-owner padding and GNU assembly. Actual
production Make, complete input/object audit and actual-ELF recount pass.
SHA-256: `d2ed55bc6e26b68935929eb2b8b0213321726fe78fa9f30f7af75a3771973e7a`.

All eight focused roles pass freshly before and after installation in
embedded tools and an owned sibling overlay. Both shared smoke checks
pass; **10,037** unchanged helpers/fixtures are freshly fingerprinted.
Prior unchanged broad suites are explicitly reused. The real dirty tools
sibling's HEAD, status and checked files remain preserved. The expected
`64CBFDOGL` path has no Git/source checkout; host Release is untouched.

## Custody and continuation

The authorized build cleanup retains active candidates, baselines,
original windows, banks, private inputs and saves. Earlier verified passes
removed 3,940 terminal products and shared immutable backing for 631 old
image paths, releasing 1,051,591,560 stored bytes in addition to the earlier
compression pass. Independently copy shared old images before modifying
them. Free space is a point-in-time value.

Scoped Graphify reconciliation retains all **98,457 prior IDs** and 15
owner-neighbor annotations/qualifications; it is not full-corpus extraction.
Actual hook writers are observed through termination before publication.
Tools are committed before consumer source/docs/pin; no push. Receipts,
selected source, originals and frozen fingerprints are independently banked.

`func_15049CB8` stays parked and uncredited in Note 2946. The next ordinary
observed Game lead is **`func_1518CA80`**, requiring a fresh freeze and full
qualification. The final symbol/span inventory audit remains open.

Fresh replay with a new owned output child:

```sh
CBFD_SPATIAL_TARGET_1507FFD8_OUT="$PWD/conker/build/game-next-function-1507ffd8-n306-private/fresh-replay" \
python3 -B -m unittest tools.tests.test_game_spatial_target_1507ffd8_match -v
```
