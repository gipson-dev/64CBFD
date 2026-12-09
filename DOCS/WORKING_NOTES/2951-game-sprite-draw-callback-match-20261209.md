# Sprite draw callback C match - 2026-12-09

`func_15169A48` is recovered in `conker/src/game/generated_196DB0.c` as
`Gfx *(Gfx *, void *, s16)`, matching its actual indirect callback interface.
Its **135-word body and three alignment words** occupy VA `15169A48..15169C70`,
ROM `196EF8..197120`. The complete **138-word slot is byte-exact**. Semantic C
naturally emits **135 words and the original 104-byte frame**, with
**104 direct words** and **31** closed normalization rows.

Production is **4,920 / 5,527 (89.02%)**, Game **4,247 / 4,854 (87.49%)**,
Init **492 / 492**, Debugger **181 / 181**. There is **zero address drift**,
with **607** still different. The current 90% threshold is **4,975**,
requiring **55 more** accepted matches. Conversion rows and the denominator
remain fixed. The goal and final **27 absolute-C symbols / progress-span
inventory audit** remain open.

## Recovered behavior and actual objects

The callback returns the incoming display-list cursor when either signed
fixed scale is zero. Otherwise it initializes a dirty byte, selects the
combiner, and appends the SDK primitive-color command from the four RGBA
bytes. The optional texture binding derives its signed offset with
`(textureOffsetX * 4) >> 5` and submits the original nine arguments.
Flags are reread after that mutable call. Border and horizontal/vertical
flip bits form the primitive's three-bit flag word. The optional primitive
depth command uses depth `0x795A`.

The render-state helper receives the current `D_800D2C9C` word, optional
depth-mode bit `0x100000`, fixed mask `0x2CA0`, and both selected table
words combined with bit 4. The final primitive receives the complete cursor,
texture source, signed scales converted to float, float center coordinates,
unsigned source extents, saved draw flags, signed texture offsets and
`phase >> 8`. Its **complete returned pointer** is forwarded.

The original constructor proves a **76-byte record**: kind `0x5E`,
allocation `0x4C` and a `0x3C`-byte copy at offset `0x10`. The texture
source is an actual **12-byte object**; `Gfx` is eight bytes. The measured
fields are signed scales at `0x38/0x3A`, unsigned source width/height at
`0x3C/0x3E`, signed texture offsets at `0x34/0x36` and float centers at
`0x2C/0x30`. These names follow the complete original primitive's fixed
scale division and tile-count use. Both selected translation units define
the texture-source structure with identical member types and names.

The unique original callback pointer is at ROM `0x231288`, in
`D_8008B4A8` descriptor 94: row `0x8008C7C0`, draw slot `+8`.
The complete original dispatcher invokes that slot through both paths.

`D_800D2C9C` is an absolute runtime global without an allocated ELF
backing section. Its initialization is not inferred as zero. Native checks
use the initial 28-row table domain; guest checks cover all 256 byte indices.
Unused input holes, caller-stack inputs and incoming-home mutations are
guest-only probes. Numeric private dirty-byte addresses are canonicalized
natively only after checking that both helpers receive the same pointer.

## Related provider declaration repair

`func_1509629C` in `conker/src/game/generated_C1D70.c` now has the
correct pointer return and twelve-argument prototype, including four
`f32` arguments. **Its body is still a non-matching zero-return
placeholder and receives no matching credit.** This repair prevents the
new caller from using an incompatible or default-promoted interface.

With the existing IDO/g3 profile, the proper declaration emits four
argument-home stores before the original three-word zero-return body.
The stub therefore grows from **three to seven words**. The complete
image audit explicitly accounts for that change; it is not excluded or
described as a restored primitive. Its **18 neighboring functions**,
raw/padded pools and **110 existing guard rows** remain fixed. The root
owner's **three neighbors** also remain fixed. No header, Makefile,
compiler profile or shared helper changes are needed.

## Matching and execution evidence

The normalization retains every source instruction once. Twelve schedule
positions, temporary GP lifetimes and two associative bitwise-OR sites
recover the retail layout. The independent private flag store moves
before table reads; the input, table and private stack objects are disjoint.
The dirty byte remains at `SP+0x5F` and the saved flags at `SP+0x60`.
There are no instruction insertions, omissions, stack-object moves or
padding statements. Raw precise fault-prefix equality is not claimed.
Original and normalized streams are literally identical and compare
complete state at access cuts.

| Gate | Result |
| --- | --- |
| Complete relation | **135 words**, **10 symbol layouts**, **5,140 uninterpreted-data cases** and **135 effective word controls**. Public accesses, all other private accesses, legal call observations and final memory/GP/FP state agree. OR reassociation has an independent one-bit truth-table proof. |
| Guest/reference | **476 cases / 1,428 executions**, every reachable word, all 256 flags and table indices, mutable input/global/homes, saved GP/FP, all argument vectors and full cursors. **91** original/normalized complete-state access-cut pairs and eight effective semantic controls. |
| SDK32 native | **355 cases per O0/O2/O3 / 1,065 executions**, eight compiled controls, actual 76/12/8-byte objects, separate compatible signed-view callback, exact four provider signatures, LTO, strict aliasing, trapping UBSan and type-mismatch errors. Complete public bytes, dirty-pointer identity, arguments and returned cursors agree. |
| Original caller | **81 cases / 243 executions**, **78 root entries per stream**. The complete **348-word dispatcher** and **47-word range selector** execute through both real slot-8 call sites, both node rows, modes, pre/post stages, retained-next mutations, overflow/rollback and full continuations. Four effective controls. |
| Original providers | **86 cases / 258 executions** execute all four complete providers: combiner **103 words**, texture wrapper **30**, render state **34**, primitive **422**. Original selector **10** and source helper **29** are also connected. **200** lower tile-encoder calls and actual texture-rectangle commands are observed. Only the lower tile encoder remains bounded. |
| Guards and rebases | **31 rows / 156 effective controls**, **16 GNU links**, four layouts and six relocated symbols with independent signed HI/LO carries. Generated, generic and independent original-substitution root containers are byte-identical. |
| Affected owners | Three root-owner neighbors plus 18 provider-owner neighbors, raw/padded pools and the complete old guard prefix remain fixed. The provider's seven-word ABI-only placeholder matches an independently assembled reference. |
| Whole image | Actual two-owner Make and independent reference/prediction agree with **zero exclusions**, no growth and no symbol permutations. **1,454 linked inputs / 1,455 recorded objects**, including unlinked `21D1B0`; **1,453 other objects**, **5,946 other named functions**, and **189,088 protected bytes / 720 owners** remain fixed. |

Root word **15** and dispatcher word **224** are duplicate unreachable
fallthrough instructions; they are retained, with no execution claim.
The connected source helper's words **2/3** require a non-null output
pointer and are excluded by the actual constant-null calls.

The primitive's division checks at **96, 100-102, 112 and 116-118** are
excluded by the connected domain's positive tile dimensions 32/24, or
30/22 with borders. Its zero-clamp fallthroughs **336/337 and 360/361**
cannot be entered from this callback's signed16 scale domain: **131,070**
scale/flip pairs establish a minimum nonzero signed derivative magnitude
of 128. A negative clipped coordinate times a negative derivative is
positive within s32 and remains at least one after arithmetic shift by 7.
No full transitive graphics, hardware or gameplay acceptance is claimed.

## Production and custody

Actual Make recompiles exactly two owners with **two IDO invocations**
and their existing **3/3-stage** recipes. All frozen production inputs
are freshly fingerprinted. The full linked ELF changes by **424 bytes**:
**403 callback code bytes**, **18 ABI-placeholder code bytes**, and
**three symbol-size bytes**. Every byte is accounted for. Production ELF
SHA-256 is
`2ef7b3020345a246154c5c56cc779cf1add6c83faa8db292bfebc4a83c6009b8`.

All eight focused roles pass freshly in the embedded tools and the owned
sibling overlay before and after installation. Both shared smoke checks
pass, and **10,061** unchanged helper/fixture files are freshly hashed.
Prior unchanged broad suites are explicitly reused. The real dirty tools
sibling and its 358 recorded files/status are preserved. No Claude calls
were needed.

The detailed recovery stays here; the root README changes only aggregate
rows and its snapshot date. Scoped graph reconciliation retains all
**98,686 prior node IDs**, the 21 unchanged neighbor qualifications, and
the primitive's explicit unfinished status. It is not full-corpus
reextraction. Tools are committed before the consumer source, ledger,
documentation and exact tools pin. No push. Qualification and cleanup
receipts are independently banked; frozen inputs and recovery banks remain
available. The host Release checkpoint is untouched.

The next observed ordinary lead is `func_1516FE1C` in
`generated_19A8B0.c`: 134 body words, frame 256, original ROM
`19D2CC..19D4E4`, one direct call to `func_1516D99C`. It remains
uncredited pending a fresh freeze and complete qualification.
`func_15049CB8` remains parked and uncredited in Note 2946.
