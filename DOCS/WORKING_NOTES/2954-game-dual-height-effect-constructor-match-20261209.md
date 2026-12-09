# Dual height-effect constructor C match - 2026-12-09

`func_151D69B4` in [`generated_203E20.c`](../../conker/src/game/generated_203E20.c)
now matches all **146 body/slot words**, frame **224**, without an alignment
tail. Its complete semantic C replaces the three-word zero-return stub.
The recovered API is `void (EffectPosition151D69B4 *, HeightActor71820 *)`.
The complete original caller passes its source in S1 and actor in S0;
conservative GP/FP liveness proves it ignores all volatile return values.
No caller, shared header, provider body or compiler profile is changed.

Fresh production is **4,923 / 5,527 (89.07%)**, Game **4,250 / 4,854 (87.56%)**,
Init **492 / 492**, Debugger **181 / 181**. Address drift is zero; **604**
functions still differ. The current 90% threshold is **4,975**, leaving
**52 accepted matches**. The final **27 absolute-C symbols / progress-span
inventory audit** and documented deferrals remain open. Original parent or
provider execution adds no separate C matching credit.

## Records and live ordering

The first source view describes only the observed signed halfwords at
**+16/+18/+20**. The second pointer goes unchanged to the already recovered
**actor height-result builder `func_1504715C`**. Its **36-byte height record**
contains a height, nine signed vertex coordinates, metadata, flags/state
and an entity value; both padding fields are preserved. This is the actual
meaning of the helper previously called a matrix helper provisionally in
Note2953. That note's wording is corrected; immutable N311 banks retain
their historical labels and explicitly bounded services. This naming
correction changes neither N311 matching credit nor its tested body.

The first effect uses an **eight-byte angular header + 68-byte localized
settings record**, a real **76-byte composite**, with constants and seven
backed float globals recovered from retail. It submits channel255/extra1
to `func_15153F18`. The second uses an **eight-byte header + 64-byte band
settings record**, a **72-byte composite**, through `func_15150178` with
the same channel and extra word. Both calls share the identical height
pointer. The position is reread after the first emitter; the second pair
of float globals is read after that call as well. Provider mutation tests
make those live reads observable. Existing provider word/pointer APIs and
the actual u8 channel API are preserved.

## Compiler correspondence and qualification

Raw O2/g3/MIPS2/o32 C is **147 words / frame232**, with **43 literal retail
words at the same indices**. A closed **96-row expected-word/binding ledger**
normalizes the compiler's private address spill and scheduling: one redundant
spill is omitted, its reload is rematerialized, and private frame/local
displacements and independent instructions are restored. There are **zero
insertions, GP renames or FP renames**. All **282 register dependency edges**
in the straight-line regions are preserved; the lowered complete instruction
multiset equals retail. Every other instruction occurs once. No fake local
padding, alternate compiler profile or opaque replacement body is added.

All three record addresses relative to entry SP stay identical in raw and
retail code: band72 at **entry-184**, localized76 at **entry-112**, height36
at **entry-36**. The private saved-register lifetimes and outgoing O32 word
region are separately checked. Both complete generated/generic owner padders
equal independent original substitution, with **six neighbors, ten prior
guard rows, relocations and pools preserved**.

- **Guest-v11:** 136 cases /408 executions, all146 root words, independent
  descriptor/height values, seeded guest padding, signed16 extremes, mutable
  source/globals, guest-only overlap probes and full original/normalized
  states. The original89-word height builder and168/162-word emitter bodies
  are connected; 88/162/157 provider words are visited, with254 bounded
  factory observations. Unvisited provider words remain retained. RNG,
  vector and factory services stay explicitly bounded.
- **Native-v13:** 110 cases at each of O0/O2/O3, **330 executions**; exact
  candidate and actual height-builder C, separate caller/provider translation
  units, actual SDK32 layouts, LTO, strict aliasing and trapping UBSan.
  Context identities, payload+8 and both channel/extra words are asserted.
  Undefined padding is not read; incompatible overlaps stay guest-only.
- **Controls-v14 / objects-v15:** eight compiled semantic negatives complete
  normally and fail the independent reference. All576 guard controls,
  20 GNU links across four layouts/ten symbols with HI/LO carry seams, and
  401 complete original/normalized access cuts pass. These cuts do not
  claim portable C fault semantics.
- **Caller-v17:** the complete276-word `func_15119FC0` runs19 cases /57
  executions; every one of its12 root entries per stream is reference-checked
  on return. It visits251/276 parent words; all25 unvisited indices are
  retained and listed in the receipt. Finite in-range AreaOracle conversions
  restore control state. Other parent services are bounded. The parent's
  unfinished C body remains unchanged and uncredited.

Retained fixture failures did not change candidate C: the original height
copy needed the existing big-endian partial-word decoder; the freestanding
native entry needed proper stack alignment for O2 `movaps`; and the caller
adapter needed default-zero `Counter` state. No compile error or signal is
counted as a successful negative control. No general FCSR/invalid conversion,
full transitive effect, gameplay or hardware acceptance is claimed.

## Production and custody

Baseline consumer **9e262b28**, tools **57a090ee**. Actual isolated and
production Make each invoke IDO once with the unchanged three-stage owner
recipe. All **1,454 link inputs /1,455 recorded objects**, **5,947 other named
functions**, **189,088 protected bytes /720 owners**, conversion rows and
denominator are audited. Exactly **505 ELF bytes** change: **467 code bytes
and38 metadata bytes**, including **four named-symbol permutations**, each
closed by exact definition/string accounting. There is zero image growth or
exclusion. Existing duplicate Make recipe diagnostics remain.

ELF SHA256:
`950b77b555d156a582b7f8ef4f25421615e07c1c8c9693c6ca63f61e67cc1fc2`.
Padded owner SHA256:
`e386c049303bd6c7f70dcc052d0c3eb622f25115714abe56ced7698eac5c4b26`.

The task `game_dual_height_effect_151d69b4_match` uses
`CBFD_DUAL_HEIGHT_EFFECT_151D69B4_OUT`. All eight focused tests pass freshly
before/after installation in the embedded and owned sibling namespaces.
Both shared smokes pass; **10,097 unchanged helper/fixture files** are freshly
hashed and prior unchanged broad suites explicitly reused. The real dirty
sibling's exact status and358 file hashes remain intact. Host Release is
untouched; routine work uses zero Claude calls. Tools commit before consumer,
without pushing. Full-corpus Graphify re-extraction is not claimed; the scoped
reconciliation retains all prior IDs and neighbor annotations. Independent
banks and final seals retain baselines, source, originals and receipts.
Root README receives only its two aggregate progress-row changes.

Next: **`func_151D6BFC`**, adjacent owner `generated_203E20`. Its complete
original slot is captured in `next-lead-v26.json`; the three-word C stub is
unchanged and uncredited. Recover its API, original caller/provider boundary
and compiler correspondence in a fresh packet. Preserve the quaternion and
inherited-SP-4 holds and finish the final symbol/span inventory audit.
