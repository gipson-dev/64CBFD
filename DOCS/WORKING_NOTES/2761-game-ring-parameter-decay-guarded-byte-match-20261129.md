# Ring parameter decay guarded byte match - 2026-11-29

Accepted production is **4,741 / 5,528 (85.76%) total**, **4,068 / 4,855
(83.79%) Game**, Init **492/492**, Debugger **181/181**, zero drift and **787
different**. One exact C function is added. Conversion rows and denominators
are unchanged; **235 more** reach 90% at **4,976 / 5,528**. The goal stays
active. Tools commit `678aa27ddf870469983a8e34b6147cf3b2d4cefa` preceded source installation.

`func_1515C534` in `conker/src/game_1897A0.c` replaces its zero-return
placeholder with semantic callback dispatch, lifetime limiting and repeated
parameter decay. The slot is **112 words / 448 bytes**, VA
`0x1515C534..0x1515C6F4`, ROM `0x1899E4..0x189BA4`. The historical function
symbol is retained; local names and comments describe recovered behavior
without claiming an original C spelling.

The function caches the owner's parameter pointer, then optionally calls the
signed selector at payload+0x39 through `D_8008B084`. `-1` disables the call.
Its two formal arguments are the owner and cached payload. A zero callback
result skips both updates and returns zero; every other full-word result,
including a high-bit-only value, returns one. Post-callback lifetime reads
are fresh, while the parameter pointer stays cached even if the callback
changes the owner's pointer.

Flag 4 applies only when the signed 16-bit lifetime is below the signed
limit threshold. It multiplies lifetime by the signed 16-bit scale, compares
the signed product against the unsigned byte limit, and narrows to a byte
only when storing. For example, a product of -1 can replace limit 20 with
255; a saturating or unsigned comparison would change the original behavior.
The signed16 product fits s32, so no signed-overflow assumption is required.

Flag 8, its signed lifetime threshold and the zero stop byte gate decay.
The cached tick word from `D_800BE9E4` is treated as **u32 bits**. Each step
multiplies the current binary32 value by its factor. The original peeled
prefix and four-way unrolled loop preserve repeated loads, stores and FP
rounding. For n=4q+r, the prefix performs r operations and a nonzero bulk
performs 1+4(q-1)+3=4q. Pinned counters/branch targets and polynomial
coefficients establish the count relation for all unsigned32 patterns.
Billions of concrete iterations are not executed as a test.

The first complete semantic source emits **112 words and the original
32-byte frame**, with **99 words matching directly**. The only differences
are a closed V0/V1/A0 allocation cycle in the lifetime-limit region.
**13 expected-word guards** close that cycle. All branches, callback setup,
FP instructions/operands, relocations and physical homes emit directly.
There are no insertions, omissions, relocation guards, FP rewrites or profile
changes. Saved payload is at SP+28, owner home at entry SP, and RA at SP+20.

A compositional live-state bisimulation proves all **109 control-flow
edges / 93 packets**, including both back edges and all 112 words. It
compares own physical memory accesses and write histories, exact ordered FP
operations/environment, callback target/two pointers, saved state, all final
FPR/HI/LO/FCSR values and s32 result. Eleven effective mutations reject wrong
offsets, signed width, roles, multiply inputs/MFLO, byte store, callback
payload, factor, peel/bulk decrement and zero result. The observer excludes
unpassed volatile GPR scratch state. Raw literal scratch fault/return parity
is not claimed; projected words are literally retail.

The sole aligned literal pointer is ROM `0x22ED1C` / VA `0x8008A25C`, index
**8 of `D_8008A23C`**. The complete original **100-word / 32-byte-frame
`func_15147740`** dispatches it at `0x15147820` and reads full V0 at
`0x1514782C` before deciding whether to retire the effect. The existing
`s32 (*[])(u8 *)` declaration is compatible; no shared header or outer caller
edit is needed. No aligned original direct JAL occurs. The inner table is
`func_1515CF9C, func_1515D030, 0`; their source/ABI and prior guards are unchanged.

Per complete preinstall selected-tools-root replay:

- **5,607 guest executions**, 1,869 cases on original/raw/projected streams,
  cover all 112 leaf words and 61 reachable original callback words. Cases
  include signed16 extremes, byte-limit narrowing, every count 0 through 20,
  four rounding modes, finite/signed-zero/subnormal/extreme bit patterns,
  callback result boundaries, fresh lifetime and cached-payload mutations,
  and both original providers. An independent scalar bit model checks memory,
  FP order/status, two formal arguments and result. Original/raw physical
  memory and access order agree; projected complete literal state agrees.
- **84 access-cut triples** compare physical memory/access prefixes and
  projected full state. Raw volatile scratch observations remain excluded.
- **5,607 SDK32 executions**, 1,869 at each O0/O2/O3, use typed owner/point/
  payload backing, a separate caller TU, strict aliasing, LTO and trapping
  UBSan. All **412 canonical public bytes**, arguments, callback count and
  result agree. Every old live field and new field offset is checked. Actual
  unchanged removal C and a safe typed/memcpy append hook run; the original
  append is independently connected in guest tests. Four complete behavioral
  controls reject wrong signed comparison, fresh payload, result and FP step.
- **4,608 complete original-parent executions**, 1,536 per stream, cover
  second selector 8, disabled/invalid selectors, expiry and 32-bit results.
  The first selector is zero; third dispatch is disabled or minus-one.
  Three mutations change retirement. The retirement helper stays opaque;
  other parent selectors and additional parent matching credit are excluded.
- **16 actual GNU links** span four entry/data placements across HI16/LO16
  seams. Both padders reject stale expected words/bindings and unexpected
  guarded relocations while retaining existing bindings.

Both complete-owner padders agree, preserving all seven other raw/padded
functions, pools, exports and prior guard bytes. The shared structs now name
previously opaque fields. All seven neighbor source bodies remain identical;
old live field types/offsets and all emitted neighbor words stay unchanged.
Prior accepted N106 receipts are pinned and explicitly reused, not called
fresh checks. This includes the previous ring-motion updater.

Actual GNU Make runs the unchanged three-command recipe with no new compiler
diagnostics. Independently assembling the original target into the unchanged
owner yields the same full object and ELF. The exact image prediction covers
all **329 changed bytes**: **307 target code bytes and 22 metadata bytes**.
Metadata comprises two target-size bytes, eight symbol-table serialization
bytes and twelve string-table bytes. The explicit adjacent serialization
swap is `func_1501FFE8` / `func_151D9960`; their named addresses and extents
are unchanged. Target size changes from 12 to 448. There are **zero excluded
bytes/sections** and all **189,088 protected Game-data bytes / 720 owners**
remain exact.

Primary and independent tools roots each pass seven fresh preinstall checks
(**14 total**). After production installation, each passes two focused fresh
checks (**4 total**): actual production ELF/object executions against the
model (**3,738 executions per root**, with two effective mutations), plus
explicit fingerprinted reuse of eight immutable qualified reports. Selected
source, raw/padded objects, guards, cases, models, drivers and fixtures must
still match their qualified hashes. This scopes repeated work while retaining
source/ABI, guest/native, padder/Make, strict image, production and recount
gates. Reused reports are not fresh runs. The packet has **21 files / 48
qualified snapshots**; imports/data reads are closed over the selected root.
The actual dirty tools sibling is preserved.

No Claude calls were needed for this routine match. Host applicability is
sampled read-only; active host selection remains unverified, with no host
edit/build/launch and Release frozen. Masked SSE bit tests are not hardware
R4300 NaN/denormal/unmasked-trap acceptance.

Production Make, actual ELF recount, all-input/changed-object audits and the
two-root installed checks establish acceptance. Scoped AST graph refresh
retains every incoming ID and proof/classification field after actual hook
writers terminate; it is not full-corpus extraction. Local commits, immutable
bank and next-target evidence are in
`conker/build/game-ring-parameter-decay-1515c534-private/`. Root README changes
only two aggregate rows; five short indexes link here. Commits remain local.
Keep `func_1514EECC` parked and preserve mixed-boundary handoffs.
