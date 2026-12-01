# Note 2811: Paired oscillation constructor direct match

Accepted 2026-12-01. `func_15159890` in
`conker/src/game/generated_185560.c` replaces its zero-return placeholder
with a complete randomized paired-oscillation effect constructor. All **200
retail words** emit directly from semantic C with the original **184-byte
frame** and **30 relocation sites**. There are **no new guards, insertions,
omissions or compiler-profile changes**. The stock O2/g3/mips2/o32 route is retained.

Production is **4,786 / 5,525 (86.62%) total**, Game **4,113 / 4,852 (84.77%)**.
Init492/492 and Debugger181/181 remain exact. Zero address drift,739different,
and **187 more** matches to4,973/5,525 for90%. Conversion rows are unchanged.

## Recovered ABI, request and payload

Retail VA15159890..15159BB0, prepared186D40..187060,800bytes;
SHA-256 `2665252d9aef81bc623f28792e192e1a404029ad7b090a16a02a079d05c8de2e`.
The function takes pointers to two three-float vectors and two unused32-bit
arguments. It snapshots position and velocity before calling providers.
It returns the allocated record pointer or null. The two unused incoming
argument homes are stored by retail; they are ordinary unused parameters,
not evidence of variadic arguments.

The112-byte request holds flags200005, kindC01, style2F, alpha255, lifetime30,
count8, zero fields and vector, copied position/velocity, randomized size and
channel, two shared scales, a final random scalar, option bits and variants
5/5/4/-1. Two independent random low bits select options40 and80 on base3207.
The three unsigned remainders are modulo25,101 and5. Their additions produce
size30..54, channel100..200 and oscillator velocities4..8.

The existing40-byte `OscillationPayload151596BC` type is reused. Its center
is a random float*20+49; maximumHeight4, heightScale0.25 and heightLimit1000
are retained. Both phase pairs start at zero. The first pair has signed-byte
velocities and radii using0.25 plus separately read D_800A63A8/63AC. The offset
pair has unsigned-byte velocities and radii using D_800A63B0/63B4 and63B8/63BC.
The request's final scalar is(random*254+108)*D_800A63C0. Every multiply/add
grouping, binary32 rounding step, center reload and constant read lifetime
is preserved, along with all eight integer and six float RNG calls in order.

`func_151303BC(&request,2,40)` routes through15130374/15130280. The original
core allocates type47 with208bytes, copies **all112 request bytes** to record+10,
and clears record+9C for the absent optional vector. On success the constructor
copies all40 payload bytes to record+A8 and returns the original allocation,
rather than memcpy's destination pointer. On failure it skips the payload copy.

The request's word5C and tail64..6F are **left untouched**, as in retail.
They account for16 escaping private stack bytes. No blanket initialization
was added. Their physical stack addresses, arbitrary seeded values and full
copy are checked in the guest ABI. Native C checks the96 initialized request
bytes and all40 payload bytes; it does not assign a portable value to
indeterminate padding. This native distinction is not an ELF audit exclusion.

## Caller and direct match

The sole direct JAL is15159BF0 in the22-word wrapper15159BB0. Its C return
is corrected to `u8 *` and its vector locals use real typed vector objects.
All22 emitted words and bindings remain unchanged; this source-only repair
earns no extra matching credit. The wrapper is registered at D_80089AFC[2],
VA80089B04/prepared22E5C4. Its authentic31-word caller window15134B78..15134BF4
selects the entry through JALR15134BEC. The float/stack argument ABI and pointer
return are qualified through the wrapper, target and original helpers.
The complete enclosing parent is not claimed recovered by this window test.

Ordinary local declarations recover the exact payload/request/spill layout.
Assigning the shared scale through `payload.center = request.scale0 =
request.scale1 = ...` recovers retail's final two independent store positions.
The final unmodified C output equals every raw retail instruction and binding,
including saved-register lifetimes, private writes and FP operation order.
The original ASM remains preserved. Zero Claude calls were needed.

## Fresh validation and adoption

Each isolated selected tools root runs the focused qualification:

- 512 differential guest executions over256cases, plus192 executions through
  the original RNG/allocation/copy helpers,192 through the original wrapper
  and helpers, and192 through the registered caller window. Complete guest
  state, all112/40 bytes, provider mutations, constant lifetimes, special copied
  float payloads, saved GPRs/FPRs, SP and pointer/null returns agree.
- 864 SDK32 C executions across O0/O2/O3 with UBSan, strict aliasing and no
  inlining, including96 executions of the repaired C wrapper. Six defective
  C variants fail. Four localized defective ISA variants and the wrong table
  slot are also effective controls.
- Both full-owner padders equal an independent original-ASM substitution.
  All36 raw/padded neighbors, pools and historical guards are unchanged.
  Five actual Make stages reproduce the padded owner; every raw compact
  metadata byte is predicted, including40 source-record timestamps.
- Sixteen actual GNU links cover four placements and all30 relocation sites,
  including14 HI16/LO16 sites and their carry boundaries.

The independent original-ASM and actual-C full links are byte-identical.
The complete before/after ELF is independently reconstructed with **zero
exclusions**:791changed bytes are628 target-code bytes and163 derived
symbol/string metadata bytes. One definition size changes from12 to800bytes;
the12 reordered symbol positions and string permutation are derived from
the independent original-ASM link. There is no ELF growth or address drift.
Protected GameData remains exact across189,088bytes and720owners, SHA-256
`0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Production Make and recount match the independently predicted ELF,
`06566cf3f13ef22d6f6b141024970155cda4da6d345823663595e33102e35963`.
The shared tools check passes. Twelve new task files are qualified in both
the primary tools root and an isolated fingerprinted twin. The dirty real
tools sibling is preserved. Tools are committed before consumer source/docs.
Unchanged broad-suite receipts are reused explicitly, not called fresh tests.

Frozen inputs, private candidates, full-image predictions, qualified copies,
closure receipts, graph audits and committed replays are retained in ignored
`conker/build/game-paired-oscillation-constructor-15159890-n161-private/`.
Graphify retains every old ID and reconciles the target and wrapper against
the current owner AST; this is a scoped refresh, not full-corpus extraction.
The root README changes only two aggregate match rows.

No host edits, builds or launches were performed; Release remains frozen.
Retail matching does not establish host/gameplay parity. Next qualify
`func_15159C08` from complete retail/caller evidence, preserving parked
candidates while continuing the active90% goal.
