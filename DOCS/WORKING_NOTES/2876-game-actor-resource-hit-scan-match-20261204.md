# Actor resource hit scan match - 2026-12-04

`func_151BECB8` replaces its zero-return placeholder in
`conker/src/game/generated_1E73B0.c` with a complete semantic `s32(u8 *)`
resource callback. The selected C emits **119 words / 476 bytes** and the
original **176-byte frame** under the unchanged O2/g3 profile. **102 words**
match at their original indices; **17 relocation-aware expected-word guards**
normalize seven independent setup/setter scheduling words and a closed V0/V1
byte-switch allocation. There are no insertions, omissions, branch rewrites,
frame relocation, floating-operation rewrites or compiler-profile changes.

Fresh production totals are **4,851 / 5,525 (87.80%)**, Game **4,178 / 4,852
(86.11%)**, Init 492/492, Debugger 181/181, zero address drift and 674 different.
**122 more** matches are needed for the active 90% threshold of 4,973.
Only this function earns matching credit. Conversion inventory rows stay fixed.

The retained original is VA **151BECB8..151BEE94**, ROM **1EC168..1EC344**
in `conker/asm/1E73B0.s`, qualified against the prepared US ROM. The bounded
original Game census finds no direct incoming or external interior edge.
Its aligned entry literal at ROM **22F854**, VA **8008AD94**, is slot **1**
of the typed `s32 (*D_8008AD90[])(u8 *)` resource callback table. The full
84-word dispatcher `func_151572D0` consumes zero to expire the resource.

The callback scans all **26 records**, stride **812 / 0x32C**, from
`D_800CC2D0` to exclusive `D_800D1548`. The original predicate requires a
non-255 byte at actor+127, a nonzero first word and a non-255 byte at +4.
The bounds helper gathers position, radius and height, including its signed
16-bit dimensions and Y adjustment. The leaf subtracts owner volume position
at +124/+128/+12C, obtains ordered Euclidean distance, and tests
`distance - radius < 43.0f`. Unordered NaN comparisons reject hits.

Each hit submits, in order, the actor slot/tag setter, sound **0x511** with
32000/64/0/0, selector dispatch, volume-position effect and nine-lane effect
factory. Factory mode maps byte1->1, byte2->2, every other byte->0. Owner
fields remain callback-live: the fixed volume and position addresses do not
cache their contents. A hit changes the final result to zero while the scan
continues over every remaining actor; no hit returns one.

Local typed views retain the existing 812-byte actor-array type and recover
a 308-byte owner prefix with volume scalar at +120, position at +124 and tag
at +130. The SDK `struct17` supplies three floats. The raw physical homes
match retail: delta at SP+128/+132/+136, gathered position +140/+144/+148,
height +152 and radius +156. All eight address-escaped output floats remain
live for provider mutations; the independent model checks their final words.

Three existing zero-return providers receive **ABI-only typed signatures**:
`func_151BEEE0` becomes `void *(f32, struct17 *, s32, u8, u8, u8, s32, u8, s32)`,
`func_151BF0C8` becomes `s32(struct17 *)`, and `func_151BF340` becomes
`s32(u8, s32)`. They remain explicitly commented placeholders. Their only
emitted changes are incoming argument-home store prefixes: **3->7**, **3->4**
and **3->5 words**. Independent references prepend those literal stores to
the frozen old three-word stubs. They receive **zero matching credit**;
their actual provider behavior is not reconstructed by this change.

The complete mixed owner has **45 C definitions and 12 GLOBAL_ASM references**.
All **53 other raw and padded payloads**, bindings, literal pools and other
allocated sections remain fixed. Both complete generic/generated padders
equal independent original-target plus ABI-prefix substitution, including
complete metadata. Existing guard bytes are preserved as an exact prefix;
only the 17 new rows are appended. Stale-word and stale-binding controls
fail closed in both padders. Sixteen GNU links test all symbols across four
entry groups and HI16/LO16 carry seams, retaining the actor-table extent.

The symbolic proof covers all **256 byte-mode values**, arbitrary other
register/public values and the complete opening/setter schedules. It checks
external branch entries, identical public reads and factory arguments, and
the closed temporary-role permutation. Neither V0 nor V1 is read by the
remaining argument-setup bridge before the factory. Seven deliberately wrong
semantic variants are rejected independently of normalized-word equality.

The raw compiler output qualifies the **C ABI result, callee-saved state,
ordered calls, public RAM and modeled FP state**. Arbitrary concrete callees
may preserve an unpassed volatile register: the retained-V1 probe exposes
**332 raw full-GPR differences** while the formal interface agrees. Full raw
volatile-return equality and interrupted scheduling prefixes are not claimed.
The normalized stream is literal retail, so its complete registers, RAM,
modeled FP state and access traces agree.

Guest qualification runs **1,584 cases / 4,752 executions** across retail,
raw and normalized streams. All119 leaf words execute. Connected original
helpers cover **14/19 predicate**, **40/41 bounds** and **12/12 distance**
words; compiler-unreachable helper words are not counted as executed. The
corpus covers all26 actor positions, six activation patterns, all9 factory
lanes, four rounding modes, signed zero, subnormals, infinities, quiet NaNs,
near-threshold distance overrides and mutations of owner fields, future
actors and escaped output floats. Another **1,019 access-cut pairs** and
**345 sparse-memory pairs** agree for retail/normalized instructions,
including **24 private-frame** and **228 public** locations.

The complete original resource dispatcher runs **1,536 cases / 4,608 executions**
and reaches all **84 words** through actual table slot1. It covers timer
bypass, hit expiry, no-hit update, secondary callback results, reloads and
fading. The independent reference uses actual connected leaf effects rather
than the old opaque first-callback mutation contract. Other first-table
callbacks are outside this qualification.

Native32 uses typed actor/owner objects, a separate caller TU with direct and
volatile `s32 (*)(u8 *)` calls, and separately typed provider contracts.
O0/O2/O3/LTO pass strict aliasing and trapping UBSan: **1,632 cases/profile /
6,528 executions** compare **21,497 public bytes**, all argument lanes,
pointed float snapshots, result and rounding context. Seven effective controls
reject wrong stride, threshold, mode, tag, result carry, early exit and a
cached selector. A conflicting return type is rejected by the frontend.
Ordered SSE helper primitives have closed input/output/clobber declarations.
Native FP status flags, signaling-NaN policy, R4300 traps/cycles and actual
provider implementations are not claimed by these contract tests.

Actual before/selected Make recipes execute all five mixed-owner stages,
one compiler invocation each. All57 raw payloads/bindings/pools/metadata
agree with their qualified objects; normalized pre-existing diagnostics stay
fixed. An independent baseline link reproduces the frozen ELF. Independent
original substitution and selected links equal the complete-image prediction
with **zero exclusions**: **413 changed bytes = 408 code + five symbol-size
bytes** across the target and the three ABI-only stubs. There are no symbol/
string-table permutations. The other **5,945 named functions**, all **712
production objects** apart from the declared owner, and **189,088 protected
data bytes / 720 owners** are audited. Production performs one pinned compile.

The public six-test suite replays freshly in the primary tools namespace and
an isolated overlay before installation, against installed production and
after commits. The first overlay exposed an omitted reused dispatcher oracle;
its exact committed bytes are now separately frozen and pinned in both roots.
The real dirty tools sibling is preserved. Shared project tools checks pass.
Documentation credits only after installed suites and full input audits pass.
The committed checkpoint also requires Git blob checks, frozen-bank rereads
and scoped Graphify AST reconciliation retaining all old IDs and neighbor
qualifications; this is not full-corpus graph extraction.

Evidence bank: `conker/build/game-actor-resource-hit-scan-151becb8-n228-private/`.
Starting commits: consumer **7e2e82cf17b05ffd16c5dc48299069eaabc92865**;
tools **3aaa1078d581b250e8a4deb3d7e6093111a32e6f**. Baseline preservation:
**7,254 current pins / 7,182 copied files**, compressed graph, and the separately
frozen dispatcher oracle. Selected source SHA-256:
`c68485545ea8124d95cae47f1fc8c12e655c45b63af334060f875867fffda69d`.
Production ELF SHA-256:
`d1c9144a39392ca792c63244843708e2c5be713a45592899c46d57875a75aad3`.

Codex implements and validates; **zero Claude calls**. Commits are tools first,
consumer second. No push, host edit/build/launch or parked-candidate change.
Keep the full 90% goal active and qualify the next ordinary Game routine.
