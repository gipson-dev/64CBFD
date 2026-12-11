# Directional callback emitter match - 2026-12-11

`func_150E68B0` replaces the zero-return placeholder in
`conker/src/game/generated_113D60.c`. The complete routine is **181 words /
724 bytes**, VA `0x150E68B0..0x150E6B84`, ROM `0x113D60..0x114034`, with
the original **168-byte frame** and no alignment tail. **179 words emit
directly from C; two checked guards exchange the operands of EQ.S.**
There are no inserted or omitted words, frame changes, branch changes,
arithmetic replacements, pointer-home guards or algorithm guards.

Normal-production recount is **4,944 / 5,527 (89.45%)** total and
**4,271 / 4,854 (87.99%)** Game. Init remains 492/492 and Debugger181/181,
with zero address drift and583 functions still different. **31 more**
verified matches reach the current90% threshold of4,975/5,527. Conversion
rows, function counts and denominators are unchanged. Only this previously
unfinished function earns a new match.

## Source and actual interfaces

The local API is `void(struct127 *actor, s32 unusedSelector,
void *unusedRecord, u8 index)`. The original historical return declaration
is not proved. The complete observed dispatcher `func_150A25D4` ignores V0;
its declaration now agrees with the recovered body. Both unused incoming
words are retained in the signature, and the fourth argument uses its low
byte. The dispatcher obtains that byte at record+0x1B, passes actor,
selector and record in the first three slots, and skips this call only
when the full selector word equals255. No universal computed-caller proof
is claimed; the aligned retail census finds one literal JAL and no pointer.

The three real callback tables are preserved:

| Table | Entries | Actual C interface |
| --- | ---: | --- |
| `D_80088A20` | 3 | `void(f32 *)` |
| `D_80088A2C` | 2 | `void(f32 *, u8 *)` |
| `D_80088A34` | 2 | `void(s32, s32, f32 *, f32 *)` |

The origin forwarder `func_150E6ED8` now names its actual point parameter
as `f32 *`. All seven recovered callback definitions can be installed in
their typed tables without function-pointer casts. The two initial basis
callback slots are unused SDK `s32` words; the source explicitly converts
the two point pointers to those O32 words. The callbacks themselves retain
their existing declarations. All28 neighboring machine bodies, bindings
and pools remain unchanged; none earns additional matching credit.

The factory declaration now returns its actual SDK `struct260 *`, matching
the complete `func_151491F4` C definition. The existing `func_150E7994`
consumer explicitly converts that pointer to its byte view. Including the
SDK `string.h` supplies the real `memcpy` prototype. These type refinements
emit the same instructions in every existing owner neighbor. The
dispatcher declaration is the only change in `generated_CDE80.c`; its
complete28-function padded object is byte-identical to the frozen object.
Shared headers, compiler profiles and Makefile remain unchanged.

## Recovered behavior

The routine rejects a null actor or the combined global byte state1/9,
then samples the float RNG and compares it strictly with the selected
descriptor probability. NaNs reject. `D_800A1190` contains **four16-byte
descriptor records**. The preliminary22-row diagnostic was a byte survey,
not a recovered array bound; following bytes belong to callback ranges.
Each descriptor has signed callback bytes at4/5/6, signed halfword sizes
at8/10, and a kind byte at12.

The initial origin sentinel rejects before any point callback. The target
callback runs first, using the actor; the origin selector is read again
after that callback, because it can change. Missing selectors clear the
corresponding point. Their ordered component subtraction forms the
direction. Only X/Z decide whether it is nonzero; a vertical-only direction
does not emit. The basis selector is likewise read after the origin call.
The basis callback can mutate the live points and descriptor.

The source uses a union with real float-array and three-float position
views, avoiding pointer arithmetic across separate struct members. It
preserves three later RNG draws, the0.15/0.2 parameter calculation, the
origin snapshot timing, the radius expression `(sample*100+150)*0.1`, and
the signed16-bit lifetime conversion from `sample*70+30`. Size/kind fields
are loaded at their original boundaries. The eight factory arguments are
`(lifetime,-1,15,1,11,68,255,1)`. A nonnull result receives the complete
68-byte payload at+0x28 through the real `memcpy` call.

The payload has eight basis floats, three parameter floats, a three-float
position, one scale float, two signed halfwords and one kind byte. The
default basis initializes only the first six floats. Basis words6/7 are
defined when the actual basis callback supplies them; the final three
padding bytes remain unspecified in portable C. The source does not zero
these bytes to manufacture a match. Guest checks retain their seeded
private bytes, while native checks compare only defined members.

## Matching and qualification

Declaring the used result pointer before the point locals recovers every
retail local home naturally. Integer-zero predicates recover the separate
retail zero register and181-word shape. The float-zero form has180 words;
the double-zero form has184. Neither rejected shape is installed, and no
dummy local or hand-inserted instruction is used.

| Root offset | Raw C word | Retail word | Change |
| --- | --- | --- | --- |
| `0x13C` | `0x46006032` | `0x460C0032` | exchange EQ.S F12/F0 |
| `0x158` | `0x46086032` | `0x460C4032` | exchange EQ.S F12/F8 |

Both compare words are unrelocated. Ordered equality and the signaling-NaN
invalid predicate are symmetric under exchanging these operands. The
general bit-pattern proof and324 FP-class representative pairs accompany
the object gate. All other179 words and every relocation are identical.
This is not a claim of measured hardware FCSR or gameplay acceptance.

- Both complete generated and generic padders match the independent
  original-root substitution byte for byte across all29 owner functions.
  All170 existing owner guards remain intact; eight altered expected-word
  or relocation guards reject across the two routes.
- Actual SDK validation has **38 pins and40 effective ABI/layout rejects**
  under IDO and native32. SDK words remain32-bit `long`, not `int`.
- **1,224 guest cases /3,672 executions** reach all181 words, including
  all256 gate/mode/low-index bytes and256 mutation combinations. Invalid
  table indices are sparse guest-only rejected-threshold probes.
- **253 fired access-cut sets** and the complete final original/raw/padded
  memories, GPRs, FPRs, HI/LO, calls and observations agree without private
  memory exclusions. The observers retain and mutate only published objects.
- The complete original110-word dispatcher runs **2,016 connected cases /
  6,048 executions**, with all181 root words reached and156 fired access-cut
  sets. Its selected/skip paths cover31 caller words; other dispatcher
  branches are not claimed as newly executed semantics. Its original
  eleven-entry jump table and O32 argument placement are retained.
- **967 SDK32 C cases at O0/O2/O3** pass with strict aliasing, LTO and all
  configured UBSan checks.252 invalid-array probes and five invalid
  float-to-s16 cases remain guest-only. All17 wrong C bodies return the
  ordinary discriminator code11, including stale selectors, wrong callback
  choices, zero gate, scales, headers, late snapshot, count and output pointer.
  Actor addresses alternate; actor/output canaries are checked. No expired
  stack pointer is read after return. Native padding remains unspecified.
- Four fresh **seven-test** runs qualify embedded tools and an owned sibling
  namespace before/after installation. The real dirty tools sibling is
  preserved, including all358 recorded states. Shared checks pass in both
  namespaces;10,377 unchanged helpers/fixtures are freshly fingerprinted.
  Unchanged broader suites are explicitly reused, not called fresh tests.

The helpers are bounded typed observers, not deep execution of every
callback, factory implementation or hardware path. Every complete current
callback body, RNG and factory wrapper is nevertheless pinned to literal
retail bytes in the interface inventory.

## Production and evidence

The private actual-Make gate recompiles both affected owners with their
real five-stage recipes. Normal production subsequently runs all704
ordinary IDO invocations with unchanged profiles and no force-old
overrides. The independent original-root link, complete image predictor
and actual production ELF agree. All1,455 objects are audited; the other
5,947 named functions retain bytes, addresses and extents. All189,088
protected data bytes across720 owners, original assembly, headers,
conversion rows and the complete linker map remain unchanged.

There are638 changed ELF bytes:556 in the target slot and82 explicitly
accounted metadata bytes, including eight symbol permutations. ELF growth
is zero. Four unrelated image corruptions reject, with no audit exclusions.
Ordinary Make is ready after the production run and again after commits.

The earlier mixed raw/padded-pool assertion and raw caller `.rodata`
binding diagnostic are retained. Qualification compares raw pools with
raw pools and padded pools with the frozen padded owner, and compares
the complete linked caller with retail. The origin observer was corrected
to avoid reading its unwritten output. The dispatcher fixture counts root
provider calls separately from its own root call. Packaged runs exposed
the omitted-ROM fixture path and a stale prerequisite filename; both failed
runs, package sources and seals remain preserved, followed by fresh runs.
These are fixture corrections, not production-algorithm changes.

The private bank is independently read back before installation. The
final checkpoint retains its hashes, all original inputs, source/API
evidence, the image proof, fresh namespace receipts and graph hook process
completion. Graphify is queried before recovery; the scoped refresh retains
all101,413 previous graph IDs and all33 N327 interior annotations, without
claiming a full-corpus re-extraction.

Lossless storage maintenance preserves paths, hashes, sizes, timestamps,
modes, candidates, failed probes, compiler contexts and frozen banks.
The N336 completed replay trees were archived with complete independent
readback. This stage additionally compressed13 unshared closed ELF outputs,
53 closed-output files and330 old top-level outputs, with measured storage
reductions20,103,000 /99,549,145 /216,013,932 bytes. No source, baseline,
context or bank is deleted. Live free-space measurements are recorded in
the cleanup receipts, separately from these per-file reductions.

Artifacts are in `conker/build/game-next-function-150e68b0-n337-private/`.
The selected source is `candidate-v16.c`, guards `proposed-guards-v17.csv`,
and the portable qualification is
`tools.tests.test_game_directional_callback_emitter_150e68b0_match`.
See `task-seal-v35.json`, `private-bank-v33.json`, production/recount,
the four v37 namespace receipts and the final committed checkpoint.
The root README changes only its two aggregate matching rows.

Next qualify ordinary Game **`func_150C79BC`** (181-word retail window,
`generated_F4D20`). Note2437 already qualifies a28-word caller window
inside it, not the complete unrecovered routine. N330 `func_1519D454` and
N332 `func_151219D0` remain private, uninstalled and uncredited. Other
recorded holds and the closed final27 audit remain intact. Host Release
and saves are untouched. Codex is the sole writer; zero Claude calls.
The goal stays **active**.
