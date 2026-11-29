# Actor corner quad guarded byte match - 2026-11-29

Accepted production is **4,739 / 5,528 (85.73%) total**, **4,066 / 4,855
(83.75%) Game**, Init **492/492**, Debugger **181/181**, zero drift and **789
different**. This adds one exact C function. Conversion rows and denominators
remain unchanged. **237 more** reach 90% at **4,976 / 5,528**. The goal remains
active. Tools commit `16e7d60b62c324dbbedb38cb1cd08275cd8c480f` preceded consumer source installation.

`func_1506E2CC` in `conker/src/game_981E0.c` replaces the false zero-return
placeholder with a semantic four-corner transform and particle submission.
The original slot is **104 words / 416 bytes**, VA `0x1506E2CC..0x1506E46C`,
ROM `0x9B77C..0x9B91C`. Its historical symbol remains unchanged. Comments name
the algorithm and callback-visible lifetime boundaries without inventing an
original function name or historical C spelling.

When the current actor has a matrix, the function snapshots its height at
`+0x180`, transforms `(100,0,100)`, `(-100,0,100)`, `(-100,0,-100)` and
`(100,0,-100)`, and submits a true flat **12-float quad**. Each vertex uses the
snapshotted height and transformed X/Z. Actor and matrix pointers are read
again around callbacks. The final submission uses the current actor's X/Z,
mode 5, current XZ scale times 0.5, and arguments `0,4,4,255,0`. The addressable
Y output remains present even though its transformed value is unused. A local
union represents disjoint transform/origin scalar lifetimes; no type-punning
read or array flattening across struct members is needed.

The compiler produces **105 words** with the original **208-byte frame**,
physical quad at SP+132 and scalar outputs at SP+204/200/196. A source-derived
projection, constructed independently of retail words, closes a four-GPR
pointer allocation cycle, reschedules independent opening setup, promotes two
invariant quad addresses, and removes one redundant late global-address LUI.
The following load uses the already established FP global-slot address.
**32 expected-word guards**, including four relocation-aware rows and one
omission, yield all **104 original bound words**. There are no insertions,
private-frame relocations, FP operation/operand rewrites or profile changes.

Symbolic complete-leaf execution covers both the null gate and four-iteration
path over arbitrary incoming register/FP-environment terms and common ABI
callbacks. Helpers may mutate public memory, pointed outputs, argument homes,
volatile registers and FP status while preserving ABI-saved state. All own
final physical stack words, public state, final GPR/FPR/HI/LO/FCSR terms,
ordered FP operations and formal arguments agree. Eight effective controls
reject altered pointers, register roles, saved values, scaling operands and
targets. This value/pointer ABI excludes observers of unpassed saved-register
or physical return-address bytes. Raw scheduled fault prefixes and unmasked
hardware FP exceptions are not claimed equivalent. Normalized instructions
are literally original and receive separate complete boundary checks.

The sole aligned direct JAL is in the original **154-word `func_1506DE84`**.
Its pinned 14-entry table `jtbl_80099D54_game` reaches this leaf at subtype 11.
That parent occurs at index **249 / 0xF9** of `D_80086150`, whose installed
contract is `void (*[])(s32)`. The two original dispatchers physically forward
V0/F0 without explicit reads. The byte-selected bridge can select slot 249
while the independent subtype is 11. The word-selected bridge selecting 249
also gives the parent subtype 249, so that sequential route exits its `<14`
gate. These observations support the current void callback contract without
claiming that other computed routes are absent.

`func_1507B884` in `game_A28B0.c` now explicitly uses `void(s32)` with an
ignored generic opcode word, a typed saved actor pointer and the retail 32-bit
private saved-page word. This retires two pointer/integer diagnostic groups.
Its only additional raw instruction stores the unused parameter into entry
SP+0. One guarded omission removes that unread, unexposed home. Its full padded
owner is byte-identical to baseline, with all 210 other raw functions and pools
unchanged. Raw bridge executions may differ in that private incoming home and
the connected parent's physical saved callback return address. Normalized
bridge bytes, callback values, context restoration and complete returned
register state agree. This ABI cleanup adds **no separate matching credit**.
The original bridge has no aligned direct JAL and one literal pointer at
ROM `0x22B544` / VA `0x80086A84`, generic table index **589**. That entry equals
the frozen ELF. All 596 annotated words in its two contiguous data owners are
checked against the pinned original ROM; intermediate dlabels are not mistaken
for limits on the generic index calculation. See `bridge-outer-contract.json`.

Per complete selected-root qualification:

- **3,840 guest executions** cover 1,280 cases on original, raw and normalized
  leaf streams, four rounding modes, null/non-null gates and callback changes
  to actors, matrices, height, origin, scale, page and rounding mode. All 104
  target instructions and all **40 original matrix-helper instructions** run.
  A separate scalar formula checks full public bytes, corner order, cached
  height, fresh pointers, formal argument values and callback observations.
  Raw final physical memory/registers agree; ordered raw prefixes may differ.
- **1,536 SDK32 leaf executions**, 512 each at O0/O2/O3, use actual `struct127`
  objects, aligned float matrix backing, a true flat quad, separate caller TU,
  strict aliasing, LTO and trapping UBSan. All **1,773 canonical public bytes**
  and callback arguments agree. Another **256 typed void(s32) bridge cases per
  profile** cover every byte selector, null callbacks and context restoration.
  Five behavioral controls fail; a conflicting result type is rejected.
- **432 original caller-route executions** cover the complete parent and both
  table dispatchers, with connected/opaque matrix variants and context effects.
  Parent execution runs from entry to return through subtype 11 or the
  out-of-range gate; this does not cover all 14 parent cases. Its C placeholder
  remains unchanged and receives no matching credit.
- **298 normalized/original own-access cut pairs** and **109 sparse pairs**
  compare literal complete memory, registers, accesses, calls and modeled FP
  environment. Raw interrupted prefixes and R4300 MMU/trap parity are excluded.
- **16 actual GNU links** cover four entry/data placements around HI16/LO16
  carry seams. Both padder routes reject stale words/bindings and unexpected
  guarded relocations while retaining existing bindings.

The complete production padder preserves all **327 raw/padded neighbors**,
literal pools, exported definitions and the existing overflow allocation.
The alternate generated padder already rejects this complete owner's retained
`func_1506EE60` overflow span, before and after this change. Its isolated target
output agrees with the production padder on every word and relocation. This
is not represented as an alternate full-owner pass. Both before owners equal
the frozen objects; the callback's complete after object also equals baseline.

Actual GNU Make runs the unchanged five-command recipes for both owners.
Independently assembling the original leaf into the unchanged owner yields
the same whole object and full image. Independent linking uses the same object
basename because GNU emits a local file-name symbol for this owner. The strict
full-ELF prediction accounts for **all 315 changed bytes**: **313 target code
bytes and two symbol-size bytes**, 12 to 416. There are **zero exclusions**,
no symbol reorder, no other named-definition/address/extent changes, and all
**189,088 protected Game data bytes across 720 owners** remain exact. Production
Make, actual-ELF recount and all changed-object audits establish the aggregate.

Primary and independent tools roots each pass seven fresh tests before source
installation and seven afterward: **14 preinstall and 14 installed tests**.
The packet has 21 files and 59 qualified snapshots. Imports and dynamic tool
data reads must resolve to the selected root; the isolated root has independent
task copies and a verified empty package shim. The real dirty sibling remains
untouched. One bounded packet-only Claude Sonnet review completed with tools
disabled; its proposed source changes were independently tested. The existing
inline suggestion did not preserve the claimed word count and was rejected;
the required addressable Y output was retained. No second review was needed.

SSE masked binary32 supplies concrete test results. Structural FP-order proof
is separate. Particle implementation execution, hardware NaN payloads, denormal
acceptance and unmasked R4300 traps are not claimed. The host sample, if present,
is audited read-only; active host source selection remains unverified. No host
edit, build or launch occurs, and `64CBFDOGL` Release stays frozen.

Graphify is refreshed with scoped AST/current-definition validation and all
incoming IDs/qualification metadata retained. Actual detached hook writers are
observed terminal before retaining publication. This is not full-corpus graph
extraction. Local commits, replay receipts, graph evidence and the next frozen
bank live under `conker/build/game-actor-corner-quad-1506e2cc-private/`.
The root README changes only two aggregate rows; five indexes link here.
Commits remain local. Keep `func_1514EECC` parked and preserve the mixed-boundary
handoffs for `func_150AE280` / `func_150A6760`.
