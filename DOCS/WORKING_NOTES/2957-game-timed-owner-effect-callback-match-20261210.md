# Timed owner effect callback C match - 2026-12-10

`func_150BDF0C` in [`generated_EB340.c`](../../conker/src/game/generated_EB340.c)
now matches all **145 body/slot words**, frame **240**, with no alignment tail.
Complete C replaces its three-word zero-return placeholder. The recovered API
is **`void (u8 *record)`**. Original address-based names are preserved, with
comments and wire types describing the measured behavior.

Fresh production is **4,926 / 5,527 (89.13%)**, Game **4,253 / 4,854 (87.62%)**,
Init **492 / 492**, Debugger **181 / 181**, zero address drift and **601** still
different. The current 90% threshold is **4,975**, leaving **49 accepted
matches**. The final **27 absolute-C symbols / progress-span inventory audit**,
quaternion hold and inherited-SP-4 deferral remain open. Only this callback
receives new matching credit.

## Recovered callback and record contract

The constructor `func_150BDE90` registers update index **0x4F** and allocates an
eight-byte owner context at record **+0x28**. That context stores the owner
pointer at +0 and a signed timer at +4. The complete 31-word constructor and
49-word generic factory are captured and checked unchanged; this is an
interface proof, without a claim that the complete constructor path executes
in the new tests.

The root subtracts live `D_800BE9E4` from the signed timer, retains the low
16 bits, and emits only when the signed result is negative. Explicit unsigned
subtraction in C preserves wrap without signed integer overflow. On emission:

1. Three actual float-RNG calls produce a two-dimensional center and extents:
   `x = random * 270 - 135`, `y = -120`, `extentX = random * 10 + 3`,
   `extentY = random * 17 + 9`.
2. An 88-byte configuration sets resource 0xAB, lifetime1000, flags0x31,
   fixed effect parameters, and one color byte to **unsigned RNG %156 +100**.
   The owner pointer and owner byte +0x23D are read after this integer call.
3. The second 88-byte local payload captures that owner and two zero bytes.
   A fourth float-RNG call precedes both live rate-global reads:
   `rate = random * D_800A0000 + D_800A0004`.
4. `func_1515548C(config,10,NULL,0,88,record[12],0)` allocates the child.
   Its original selected path calls the bounded allocator with
   **(0x57,0,200,1,selector,1)**, copies the configuration to child+16 and
   stores callback10 at child+104. A successful root copies its payload to
   child+112. The NULL pair skips the overlap provider.
5. A final integer-RNG call resets the same context timer to
   **unsigned RNG %151 +25**, including allocation failure.

The configuration has **82 assigned bytes**; the payload has **10 assigned
bytes** (owner pointer, bytes12/13, and rate at16). Their remaining copied
bytes retain incoming stack contents. Native tests observe assigned fields
only. Literal original/normalized guest states include all copied bytes.
Neither actual factory nor copy retains either private source address.

The actual **98-entry** table `D_8008A4E8` contains this callback only at index
79, VA8008A624 / ROM22F0E4. There are no literal direct JAL callers. The full
45-word `func_15149264` parent executes its update call through that original
table, generic-lifetime decrement, expiry callback, cancellation and expiry
reset routes. Fail-closed CFG analysis checks 21 post-update words: root V0,
V1 and the context T0 scratch are not read before replacement, a conforming
call, or the parent's void return. Native uses an explicit `struct260 *`
adapter to the root's byte pointer, avoiding incompatible function-pointer
calls. Eleven SDK layout assertions and eight effective type/layout rejects
pass under both IDO and native32.

## Complete source and instruction relation

The selected semantic C emits **142 words / frame232**. At equal indices,
68 words match retail directly. The explicit index map accounts for all
142 raw and145 retail words: **102 mapped words are unchanged**, and
40 change for the private frame/layout and owner-context relation.

**42 expected-word/binding rows** restore the retail form. Three inserted
instructions materialize `record+40` in V1, save it to the real context home,
and reload it into T0. Owner loads and the final timer store use that same
address. The frame grows eight bytes; the configuration moves from entry-88
to entry-92 and the payload from entry-176 to entry-184. Every remaining
changed word is classified, including the crossing branch. There are **zero
omissions** and **no floating-operation or operand-order changes**.

The two changed context regions are also executed symbolically with arbitrary
GP and FP bits. The proof compares each config/payload write under the
explicit disjoint object map, the zero-argument RNG call protocol, unsigned
division HI/LO and the final timer address. The additional context home is
private and is never passed to a child.

Both owner padders produce the same full object as an independent original
assembly substitution. All **seven neighbors in both primary and secondary
objects**, persistent pools and **10 prior owner guards** remain unchanged.
The existing **four-stage / two-IDO** recipe is retained: normal O2/g3 MIPS2
o32, the existing `-Wo,-no_const_in_reg` secondary compile, the unchanged
`func_150BE2E8` secondary-function selection, padding and assembly. Every
secondary runtime section is audited; it is not excluded as an unused object.
The only raw register-mask change is the demonstrated new T5 use; symbols,
string tables, text extents and zero gaps are accounted in full.

## Fresh execution and effective controls

- **Guest root:** 680 base cases plus four fired unsigned-boundary cases,
  **2,052 executions** of original/raw/normalized streams. All145 root words,
  all18 integer-RNG words, all25 float-RNG words and all11 memcpy words execute.
  The selected factory visits39 of54 words; the skipped overlap route is not
  claimed. Actual 64-bit seed transitions agree with an independent formula.
- **Guest parent:** **300 cases /900 executions**, visiting all45 original
  parent words. Original and normalized complete states and traces agree;
  raw C agrees on defined outputs and protocol despite its private layout.
- **Native32:** 860 base cases plus four unsigned witnesses per O0/O2/O3
  profile, **2,592 executions**. Separate SDK32 translation units contain the
  exact root, actual C factory and actual C parent. Strict aliasing, LTO,
  SSE float rounding and trapping UBSan pass. The 180 native parent cases
  use finite signed arithmetic; extreme tick cases remain guest-only there.
- **Semantic controls:** **14 ordinary C negatives** compile and fail explicit
  observable checks: zero-timer gate, tick direction, both unsigned moduli,
  resource, lifetime, color/timer ranges, selector, rate base, payload offset,
  flags, early owner capture and early rate-global capture. No signal-only or
  compiler-shape rejection counts as an effective negative.
- **Objects:** **252** expected-word, binding and missing-row controls through
  both padders; **20 GNU links**, four layouts, seven symbols and signed
  HI/LO carry seams. **536 access-cut pairs**, maximum441 accesses, compare
  complete original/normalized fault-prefix states and instruction/delay-slot
  identity. This does not assert portable C fault-order equivalence.

The first fixture accidentally placed an owner inside the interpreter's stack
projection. Native vector preparation exposed that omission. Those guest
receipts are superseded; both owner regions were moved to disjoint 0x70000 /
0x71000 ranges, the fixture now asserts disjointness, and both guest suites
were rerun successfully. The initial signed-color negative was ineffective
with the original seeds and was not credited. Independent seed searches found
fired fourth/sixth-call sign-bit witnesses, which passed guest/native checks
before inclusion in the final controls.

## Whole-image, tools and banking

Actual isolated Make, an independent original-owner substitution link and a
literal complete-ELF predictor agree. The **472 changed bytes** consist of
**442 code bytes** and **30 completely accounted metadata bytes**, including
four symbol-order permutations. There are **zero exclusions and zero ELF
growth**. All1,454 other objects,5,947 other named functions, conversion rows,
all addresses and the protected **189,088 bytes /720 owners** remain fixed.
Production reproduces the predicted ELF:

`0e184a97402ea125165a6b38eaad627f580843c1e15f41c3e4b5e37b2ea00313`

The public task consists of **18 canonical-LF files /10 tests**. Fresh runs in
embedded and owned second-tools namespaces, both before and after installation,
recompile both full owner profiles and repeat symbolic/section, guest, parent,
SDK32, semantic-negative, ABI, guard, rebase and access-cut checks. The complete
image predictor is recomputed; actual Make and its independent1,454-input link
are explicit pinned receipt reuse. Shared32-check smokes pass in both namespaces;
**10,133** unchanged helper/fixture hashes are fresh. Broader unchanged suites
are explicitly reused, not called fresh.

Run from the consumer root with a fresh output child:

```sh
CBFD_CONSUMER_ROOT="$PWD" \
CBFD_TIMED_OWNER_EFFECT_150BDF0C_OUT="$PWD/conker/build/game-next-function-150bdf0c-n315-private/new-replay" \
python3 -B -m unittest tools.tests.test_game_timed_owner_effect_150bdf0c_match -v
```

Private evidence is independently read back in `private-qualification-v23.zip`,
324 members, SHA256:

`8765166203117d7fea3b8050bbea35dd76c3c5fef3c91576f8ed293751578a5a`

The archive had completed before stale metadata filenames stopped its first
receipt writer. The finalizer revalidated that existing archive and wrote the
correct receipt without repeating the bank. Later qualification and final
checkpoint banks retain the production, replay, graph and commit evidence.

The real tools sibling's HEAD, dirty status and358 protected hashes are
preserved. The second namespace independently copies2,972 identical sibling
files and links7,334 frozen fallbacks read-only. Host `64CBFDOGL/.git` is absent;
no host build, launch or Release change is made. Root README receives aggregate
rows and verification date only. Tools are committed before the consumer pin;
no push is authorized or performed. Graphify records a scoped AST reconciliation
with retained old-node evidence, not a full-corpus re-extraction claim.

Next is the untouched **`func_151B6010`**, 145 words/frame176 in
`generated_1E34C0`. Its original bytes and placeholder are captured separately;
it receives **zero matching credit** until every qualification and production
gate passes. Continue the90% goal and retain the final inventory audit.
