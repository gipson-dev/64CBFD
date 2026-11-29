# Ring motion update guarded byte match - 2026-11-29

Accepted production is **4,740 / 5,528 (85.75%) total**, **4,067 / 4,855
(83.77%) Game**, Init **492/492**, Debugger **181/181**, zero drift and **788
different**. One exact C function is added; conversion rows and denominators
are unchanged. **236 more** reach 90% at **4,976 / 5,528**. The goal remains
active. Tools commit `6a162b488afb2b65022286d5f93a27add56e493f` preceded source installation.

`func_1515C388` in `conker/src/game_1897A0.c` replaces the false zero-return
placeholder with semantic ring-point integration, optional callback dispatch
and current-position publication. The original slot is **107 words / 428
bytes**, VA `0x1515C388..0x1515C534`, ROM `0x189838..0x1899E4`. Its historical
symbol is retained. Typed local layouts and comments describe recovered
behavior without claiming an original source name or historical C spelling.

When the signed count is nonzero, retain the original unused pre-integration
tail-position snapshot and walk from the signed tail to the freshly read
signed head, wrapping at the unsigned capacity. Each 16-byte point receives
X/Z velocity times the repeated global delta-time reads. Y uses its current
vertical velocity plus half the acceleration times delta-time squared; its
vertical velocity then receives acceleration times delta-time. The emitted
FP operation order and every operand are directly original.

The optional signed callback index uses `-1` as its disabled value. The
callback receives **two pointers**, the owner and its cached parameter block.
Afterward, a positive fresh signed count publishes XYZ from the **cached
point buffer and fresh tail**. Otherwise, three positive-zero floats are
stored. Only a callback result equal to zero makes this function return zero;
all other 32-bit callback results, including high-bit-only values, return one.

The unchanged retail compiler profile emits **107 words and a 64-byte frame**,
with **86 words matching directly**. The pre-integration XYZ snapshot remains
at SP+40, saved point buffer at SP+52, RA at SP+20, and incoming owner home at
entry SP. **21 expected-word guards**, including two HI16 relocation moves,
normalize closed integer-register roles, one untrapped ADDU operand order and
the optional-callback setup schedule. There are no insertions, omissions,
frame changes, FP rewrites, or private-home relocations. Original unreachable
word 96 remains present and is not fabricated as padding.

A universal symbolic live-state CFG bisimulation covers **92 packets / 99
edges**, including the ring back edge. It preserves every own physical memory
access, ordered FP operation/operand/environment, callback target and two
formal pointers, saved state, all final FPRs/HI/LO/FCSR and the s32 result.
Ten effective mutations reject changed offsets, roles, stride, trapping ADD,
FP operand order, payload forwarding, pointer home, post-callback cursor and
zero-result production. The standard callback ABI excludes observers of
unpassed volatile scratch registers. Raw literal volatile-GPR fault/return
state identity is not claimed. Projected instructions are literally retail.

The sole original literal pointer occurs at ROM `0x22ECE0` / VA `0x8008A220`,
index **8** of `D_8008A200`. The complete original **100-word / 32-byte-frame
`func_15147740`** dispatches it and reads the full V0 result to decide whether
to retire the effect. Its existing C declaration `s32 (*[])(u8 *)` is already
compatible; no caller source or header change is required. No aligned direct
JAL to this leaf occurs in the pinned original Game code.

The inner table `D_8008B080` has original entries `0, func_1515CF9C,
func_1515D030, 0`. Intermediate data labels do not delimit these entries.
The append callback takes the parameter pointer and reads its initial Y
velocity; the removal callback retains an unused second formal home. The
latter now spells that argument `s8 *unusedPayload`, matching the actual
two-pointer ABI. All **22 raw and padded words remain unchanged**, with no
new guards or additional matching credit. The append callback's prior four
guard rows and insertion remain byte-for-byte untouched.

Per complete selected-tools-root replay:

- **22,485 guest executions** cover 7,495 cases on original, raw and projected
  streams: capacities 1 through 6 with all cursor pairs, signed-count
  boundaries, finite high-capacity paths, both original callbacks, four
  rounding modes, signed zero/subnormal/extreme finite bit patterns, and opaque
  callbacks that change the pointers, count, tail, point data, parameters and
  delta time. All **106 reachable leaf words and 61 reachable original
  callback words** execute. The removal callback's original unreachable
  `0x1515D078` word remains retained. An independent scalar bit model checks
  public memory, exact FP order, callback arguments, and result. Raw physical
  memory and access order agree; projected complete literal state agrees.
- **176 access-cut triples** compare original, raw and projected physical
  memory/access prefixes. Projected full register/FP state is literal; raw
  unpassed scratch registers remain outside the observer.
- **4,008 SDK32 executions**, 1,336 each at O0/O2/O3, use typed owner, point
  and parameter objects, a separate caller TU, strict aliasing, LTO and
  trapping UBSan. All **4,380 canonical public bytes**, callback count, both
  formal pointers and result agree. The actual pointer-corrected removal C
  callback executes; the native append hook uses safe typed/memcpy backing
  and is separately checked against the original guest append. Four effective
  controls reject wrong acceleration, fresh instead of cached buffer, zero
  result handling and velocity update. A rejected earlier wrap mutation
  entered an invalid-ring loop and was terminated; it is not a passing test.
- **3,072 complete original-parent executions**, 1,024 per stream, cover
  selector 8, disabled/invalid selectors, lifetime expiry and full-word
  callback results. Three mutations change the retirement decision. Second
  dispatch is disabled and the third is disabled or minus-one on these paths.
  The retirement helper remains opaque; other parent selector cases are not
  claimed. No parent matching credit is added.
- **16 actual GNU links** cover four entry/data placements across HI16/LO16
  carry seams. Both complete padders reject stale words/bindings and unexpected
  guarded relocations while retaining existing bindings.

Both complete-owner padders produce identical objects. All **seven other
raw/padded functions**, pools, exports, addresses and prior guard history are
unchanged. Actual GNU Make runs the unchanged three-command generation recipe
without new diagnostics. Independently assembling the original leaf into the
unchanged owner produces the same whole object and complete ELF. The strict
whole-image prediction accounts for all **306 changed bytes**: **304 target
code bytes plus two symbol-size bytes**, from 12 to 428. There are **zero
exclusions**, no symbol reorder or other named-definition/extent changes, and
all **189,088 protected Game data bytes across 720 owners** remain exact.

Primary and independently isolated tools roots each run seven fresh tests
before installation and seven afterward: **14 preinstall plus 14 installed**.
The packet contains **18 files and 45 qualified snapshots**. Imports and
dynamic tool data reads are closed over the selected root. The independent
copy uses frozen dependencies, copied task files and a verified empty package
shim; the real dirty sibling is untouched. No Claude calls were needed for
this routine qualification. No host edit, build or launch occurs;
`64CBFDOGL` Release stays frozen. Concrete masked SSE binary32 tests do not
claim hardware R4300 NaN, denormal or unmasked-trap acceptance, nor arbitrary
invalid-ring termination.

Production Make, exact ELF recount, full input/changed-object audits and both
installed replays establish acceptance. Graphify receives scoped AST/current
definition validation with all incoming IDs and prior qualification metadata
retained, after observed detached hook writers terminate. This is not a
full-corpus extraction. Local commits, replay receipts, graph evidence and
the next frozen bank are retained under
`conker/build/game-ring-motion-update-1515c388-private/`. Root README edits are
limited to two aggregate rows; five indexes link here. Commits remain local.
Keep `func_1514EECC` parked and preserve existing mixed-boundary handoffs.
