# Cash resource and label constructor C match - 2026-12-09

`func_151D6BFC` in [`generated_203E20.c`](../../conker/src/game/generated_203E20.c)
now matches all **153 body/slot words**, frame **168**, without an alignment
tail. Semantic C replaces its three-word zero-return stub. Its recovered API
is **`void (u8 *actor, u8 channel, s32 owner)`**. It creates the model resource
and an attached cash label whose amount comes from the live status and script
state. Existing function names and observed callback roles are retained;
unknown record bytes are described without invented behavior.

Fresh production is **4,924 / 5,527 (89.09%)**, Game **4,251 / 4,854 (87.58%)**,
Init **492 /492**, Debugger **181 /181**, with zero address drift and **603**
different functions. The current 90% threshold remains **4,975**, leaving
**51 more accepted matches**. The final **27 absolute-C symbols / progress-span
inventory audit** and documented deferrals remain open. Parent and provider
execution adds no separate matching credit.

## Records, APIs and ordering

The **88-byte model descriptor** carries signed tick/draw callback selectors,
resource165, lifetime150, two color records, the live actor identity, the
12-byte position constant, and fade8/rate31. Its retained bytes stay unnamed
padding or unobserved storage. The visibility word at +80 is not initialized;
the selected flags0x27 leave its visibility-pointer gate disabled. The real
resource constructor `func_15157010` copies the 88-byte descriptor.

The second local object is a **20-byte composite**: the retail four-byte
terminated string **"500"**, followed by a **16-byte label payload** holding
actor/identity, amount, and the two fade halfwords. The string is reread after
the model call. The actor identity is captured again at that point, before
the status getter and script lookup. The actual script helper returns `u16 *`;
the root converts it to a byte view for the observed state at +100.

The script state increments modulo32. State255 adds100 modulo32; state0 and
a missing script clear the amount. Other signed states below3 multiply modulo32
and divide the **signed low word** by3. Explicit unsigned arithmetic preserves
retail wraparound without signed C overflow. Successful text allocation copies
the captured16-byte payload through the actual `memcpy` provider.

The real text factory retains **source/start/next pointers** into the private
text object. Their identity and contents are qualified while the root frame
is live. This match preserves the retail lifetime behavior; it does not claim
that later use of an expired frame is safe or prove later gameplay acceptance.
The portable text domain is the actual terminated four-byte script word.

## Compiler relation and focused qualification

Raw O2/g3/MIPS2/o32 C emits **152 words /frame160**, with **51 retail words
at the same indices**. **84 expected-word and relocation-aware guard rows**
close the integer initializer allocation/schedule, private frame and object
displacements, branch destinations and commuted unsigned multiply. One
independent timing no-op is inserted; no instruction is omitted. A symbolic
**47-word initializer region** and **seven-word schedule region** agree in
every GP/FP value and written byte at their closed exits. Every other word is
accounted for by the explicit stack/control/product/no-op map. No fake local
padding, opaque replacement body, shared header or compiler-profile change
is introduced.

The additional v38 check frees the actor-pointer word and its live identity
byte as well; both closed regions still agree for arbitrary disjoint actor
addresses. This strengthens the proof without changing production or tools.

The model88 keeps **entrySP-88**. The raw20-byte text object at **entrySP-108**
maps to retail **entrySP-112**. This is a private object correspondence, not
literal raw stack-byte identity. Both full owner padders equal independent
original substitution; **six neighboring bodies, all106 prior owner guards,
relocations and pools remain fixed**. Final API/comment clarification changes
none of the seven raw function payloads or relocations.

- **Guest-v19:** 132 cases /396 executions cover all153 root words. All five
  original direct providers are connected: 109/68/15/73/11 retained words,
  with86/24/15/73/11 visited. Original and normalized full modeled states,
  bytes and traces agree. Raw defined outputs/calls agree after the proved
  object map, including the actual retained text pointers. Only the raw
  semantic comparison excludes undefined payload/child-descriptor padding.
  Actor/status/string mutations, all allocation outcomes and signed32
  increment/product/division boundaries are exercised. Nested allocator,
  search, text scan, matrix/setup services remain bounded.
- **Native-v21:** 132 cases at each O0/O2/O3, **396 executions**, with the
  exact final root and all five actual C providers, plus five actual string
  helpers. Root, providers and caller compile as separate SDK32 units with
  LTO, strict aliasing and trapping UBSan. Only provider definition names
  are changed for observation wrappers. Three legacy diagnostic categories
  are disabled in the provider unit only: return-type, int-conversion and
  incompatible-pointer-types. The actual slot0/field6 getter domain is used.
  Allocated objects use an untyped `brk` arena. Undefined padding is not
  compared, and retained private text pointers are observed only before the
  root returns.
- **Controls-v22 / objects-v24:** nine normally compiled semantic negatives
  are effective without shape-only rejection. **504 guard controls**, **20 GNU
  links**, four layouts/seven named symbols, signed HI/LO carry seams and
  **1,032 original/normalized access-cut pairs** pass, maximum452 accesses.
  These are emitted-word/fault-prefix checks, not portable C fault semantics.
- **Caller-v23:** the complete **2,146-word original `func_15097A8C`** and its
  142-entry primary/six-entry nested tables run **21 cases /63 executions**.
  Command120, nested selector4 reaches the root16 times per stream. Bounds,
  null lookup, sibling effects and ignored root results are checked. **54
  parent words** are visited; the other2,092 remain retained. Out-of-range
  nested selectors take the retail success return without creating children.
  Parent lookup and two sibling handlers remain bounded; parent C remains
  unfinished and uncredited.

Retained fixture corrections include a four-byte record-padding offset in
the raw semantic observer, the actual nested switch route, its success return,
and the parent's O32 phase versus the child's entry frame. No candidate body
change was needed for those observer corrections. The source-type screen
does not claim that alternative private layouts matched. No general FCSR,
arbitrary unterminated text, later lifetime, hardware or gameplay claim is made.

## Production, tools and custody

Baseline consumer **03503253**, tools **de9c96ea**. Actual isolated and
production Make each invoke IDO once using the unchanged three-stage recipe.
All **1,454 link inputs /1,455 recorded objects**, **5,947 other named functions**,
**189,088 protected bytes /720 owners**, conversion rows and denominator are
audited. Exactly **452 ELF bytes** change: **450 code bytes and two symbol-size
bytes**, with **zero symbol permutations**, image growth or exclusions. The
independent original-substitution link and complete prediction agree. Existing
duplicate Make recipe diagnostics remain.

ELF SHA256:
`6e5c761e556319439638689e74347c6ac3307a415ca74c2eea7954d18d735149`.
Padded owner SHA256:
`8cb3e581d6a7896ea74578e3b0f825c268468d59f7ac8d46ffabec2c8177f8c3`.

The task **`game_cash_label_constructor_151d6bfc_match`** uses
`CBFD_CASH_LABEL_CONSTRUCTOR_151D6BFC_OUT`. All eight focused tests pass freshly
before/after installation in the embedded and owned sibling namespaces.
Both shared smokes pass; **10,109 unchanged helper/fixture files** are freshly
hashed, with unchanged broad-suite receipts explicitly reused. The real dirty
sibling's status and358 file hashes remain intact. Host Release is untouched;
routine Claude calls remain zero. Tools commit before the consumer, without
pushing. The scoped Graphify reconciliation retains prior IDs and neighbor
annotations; no full-corpus re-extraction is claimed. Independent banks and
final seals retain original bytes, baseline, sources and receipts. Root README
receives only two aggregate-row changes.

Authorized old-build cleanup retires only generated products with independently
rehashed retained copies. N313 receipts retain the path/hash proofs, including
37 duplicate replay vector files,410 older banked binary copies and247 larger
old replay binaries. Baselines,
banks, current candidates, ROM and saves remain protected.

Next: **`func_151C9BA0`** in `generated_1F4650`; its original146-word slot is
captured in `next-lead-v35.json`. The current three-word stub remains unchanged
and uncredited. Recover its complete API, callers/providers and compiler
relation in a fresh packet. Preserve the quaternion and inherited-SP-4 holds,
and complete the final symbol/span inventory audit before declaring the goal.
