# Note 2812: Radial oscillation emitter match

Accepted 2026-12-01. `func_15159C08` in
`conker/src/game/generated_185560.c` replaces its zero-return placeholder
with a complete radial oscillation emitter. The installed routine matches
all **325 retail words** in its original **400-byte frame**. Semantic C
emits 323 words with the stock O2/g3/mips2/o32 profile. **34 expected-word
and relocation guards** bind the verified literals, preserve proved
scheduling and branch displacements, and insert two retail NOP slots.
There are no omitted words or compiler-profile changes.

Production is **4,787 / 5,525 (86.64%) total**, Game **4,114 / 4,852 (84.79%)**.
Init remains 492/492; Debugger remains 181/181. Conversion rows are unchanged.
There is zero address drift and 738 functions still differ. **186 more**
matches reach the 90% threshold, 4,973/5,525.

## ABI and behavior

Retail VA `15159C08..1515A11C`, prepared `1870B8..1875CC`, 1,300 bytes;
SHA-256 `cc623fdc5ac0c4dfa912b08ccfc684039bc73aa1d07ada9536bd70c14adf4cf5`.
The recovered ABI is `void func_15159C08(struct260 *record)`. It is registered
at **D_8008A4E8[25]**, VA8008A54C/prepared22F00C. There are no direct Game
JAL callers. The authentic 45-word `func_15149264` dispatcher calls it with
the record pointer and ignores its return; the existing callback table
declaration already has the correct ABI. No caller edits earn extra credit.

The emitter payload starts at record+28hex. It contains position, direction,
lifetime, radius, two rotation angles, accumulator, base rate and random rate.
The 3,000-unit distance gate uses the current view's camera position. A failed
gate returns before any random draw or state update. Otherwise one float draw
updates the accumulator by `(baseRate + draw * randomRate) * D_800BE9A4`.
Both threshold checks are strictly **greater than one**: exactly one is retained.
Each iteration drains one even if allocation fails. Position and the full-circle
constant are snapshotted once before the loop; mutable state and random draws
retain their original read order.

Each iteration chooses radial coordinates using sin/cos, constructs the original
rotation matrix from the two emitter angles, and transforms the radial point.
It derives velocity, duration, capped lifetime, count, two independent option
bits, an unsigned-modulo channel, shared scales, oscillator velocities, radii,
phase and rate. There are **five integer and nine float draws per iteration**,
plus the float draw before the loop. The connected real-RNG screen verifies
the corresponding 1+14*n seed advances. Grouped binary32 arithmetic, signed
halfword truncations, unsigned remainders and the option-bit reset are preserved.

`func_151303BC(&request, 2, 36)` routes through the original factory/core.
The core allocates 204 bytes and copies the entire 112-byte request to record+10.
On success the emitter copies the existing 36-byte `MotionPayload1515A11C`
to child+A8; failure skips this copy. Request flags200005, kindC01, style2F,
alpha255, options1205 and variants5/5/12/-1 retain their original widths.

Request word5C and tail64..6F are deliberately **left untouched**. All 112
request bytes escape through the original copy; the guest checks arbitrary
seeded values at the exact physical addresses, including those 16 bytes.
The request, payload and matrix are at entrySP-116, entrySP-152 and
entrySP-240 respectively. Native C checks the 96 initialized request bytes,
all payload bytes and state/output sentinels; it assigns no portable values
to the indeterminate 16 bytes. This is a native semantic boundary, not an
exclusion from object or full-image comparison.

## Scheduling and literal proof

Expanding the raw body with two NOP stutters and retargeting its control edges
leaves **310 identical words**. Symbolic execution proves equal per-address
initialization events and equal register/memory results across the two reordered
initialization windows. The remaining change commutes the payload-rate store
with a call to the same float RNG: both streams store before the helper enters.
The raw return link differs internally until the next JAL, with no intervening
read. The connected helper screen confirms the real RNG does not expose it.
Raw equivalence is qualified for ordinary disjoint state, readonly constants
and a private stack; no raw fault-prefix or timing equivalence is claimed.
The guarded complete instruction stream is identical to original assembly.

Eight compiler literals occupy exactly 32 bytes:
`40C90FDB 3A83126F 3C23D70A 45CE2000 45162000 3DCCCCCD 3E19999A 3E19999A`.
They equal prepared24AE84..24AEA4 and bind to D_800A63C4..D_800A63E0.
The new pool gate pins the complete compact owner text, all 37 function extents
and bodies, every text relocation and all 16 literal reference sites before
discarding the compact pool. Every literal, target/neighbor code and a binding
have effective corruption controls. No alignment bytes are silently discarded.

The Makefile adds this gate immediately before the generated owner padder.
Its expanded six-command recipe is checked against all five unchanged stock
commands plus the new gate. All **36 owner neighbors**, padded pools,
historical guards and protected GameData remain unchanged.

## Validation and evidence boundaries

- 864 guest executions check an independent emitter/request/payload model,
  including gate rejection, strict boundary, repeated emissions and allocation
  failure. Four semantic and four scheduling controls are effective.
- 657 SDK32 C executions pass at O0/O2/O3 with UBSan, strict aliasing and no
  inlining; six deliberately wrong C variants fail.
- 384 connected helper executions and 384 registered-dispatcher executions
  use original distance, camera, matrix, point, RNG, factory and copy instructions.
  Only four trigonometric entrypoints use explicit bounded providers. The
  handwritten matrix trig leaves preserve argument homes; the matrix retains
  its pointer in outgoing slot+8. Those provider ABI details are checked.
- Both complete padders equal an independent original-ASM substitution in
  every owner-object byte. Two stale expected-word controls fail closed.
- Actual Make replays explain every compact metadata byte, including all 40
  source timestamp records. Sixteen GNU links cover four moved placements,
  literal bindings and HI16/LO16 carry boundaries.
- The independent original-ASM and actual-C full images are identical with
  **zero exclusions**, no image growth or address drift. All 1,124 changed bytes
  are explained: 1,029 target-code bytes and 95 derived symbol/string bytes.
  The sole definition-size change is 12 to1,300 bytes; six symbol positions
  and the string permutation are derived from the original-ASM link.

Protected GameData remains exact across 189,088 bytes and 720 owners, SHA-256
`0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.
Production Make and recount match the independent ELF prediction:
`ae1c8492dcfd16399396d14585775d73e8da339e59caebc105cadf69913f1db3`.

The shared tools check and fresh primary/isolated-copy suites pass before and
after installation. Fifteen task files are pinned; tools commit before consumer.
Unchanged broad-suite receipts are reused explicitly, not presented as fresh.
The dirty real tools sibling and all private banks are preserved. Frozen
inputs, predictions, 62 independent qualification copies, root-closure receipts,
graph retention audits and committed replays remain under ignored
`conker/build/game-radial-oscillation-emitter-15159c08-n162-private/`.

Graphify retains all old IDs and reconciles all 31 current C definitions and
six unchanged GLOBAL_ASM entries in this owner. It is a scoped update, not a
full-corpus extraction. The root README changes only aggregate match rows.
No host edits, builds or launches were made; Release remains frozen. These
retail results do not establish visible gameplay or host-port acceptance.
Next qualify `func_1515AB88` in the same owner: its 258-word retail slot uses
a 272-byte frame, an accumulator-driven 40-byte paired oscillator payload and
the same RNG/factory family. It remains a zero-return placeholder. The other
remaining C placeholder in this owner is `func_151582C8` (177 words). Neither
earns credit from this audit. The 90% goal remains active.
