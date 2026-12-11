# Region transition and moving-piece callback match - 2026-12-11

`func_150C79BC` replaces the zero-return placeholder in
`conker/src/game/generated_F4D20.c`. Its complete **181-word /724-byte**
window is `0x150C79BC..0x150C7C90`, ROM `0xF4E6C..0xF5140`, with the
original **96-byte frame**, RA/S0/S1 saves and no alignment tail.
**90 words emit directly from semantic C;91 relocation-aware expected-word
guards preserve closed temporary roles, a private word home and independent
instruction schedules.** This is a guarded match, not a direct compiler match.

Production recount: **4,945 /5,527 (89.47%)** total, Game **4,272 /4,854
(88.01%)**, Init492/492 and Debugger181/181. Address drift remains zero,
582 C functions still differ, and **30 more** verified matches reach the
current90% threshold of4,975/5,527. Conversion rows and denominators stay fixed.

## Actual interface and behavior

The recovered API is `void func_150C79BC(s32 view)`. It occupies index8 of
the actual28-word `D_8008CD04` table. The complete43-word dispatcher
`func_151749F8` reads a byte selector from `D_800B0DF0+0xB`, forwards its
second full SDK word and ignores V0. The aligned ROM census finds no literal
JAL and one pointer at ROM0x2317E4. This is the observed computed provider;
it is not a universal proof about every possible computed caller.

`view` selects a0x9A0-byte `struct108` through `D_800DBFF0`. The callback
truncates the floats at2F8/2FC/300. Its horizontal offsets are X+2418 and
Z-1775. Height subtraction and the low32-bit sum of their unsigned squares
are explicitly modular; the comparisons interpret the resulting word as
signed. This preserves wrap behavior without signed C overflow.

The outer region requires signed `(Y-2500)>=-199` and squared sum<1440000.
On entering with a clear `D_800887F4`, it calls `func_1000D96C(95,15,6)` and
`func_1000DE1C(16,4)`, sets the flag and rereads Y. On leaving with a set
flag, it calls `func_1000D96C(15,95,4)` and `(16,0,3)`, clears the flag and
rereads Y. The pointer is reloaded after both helpers, using the saved
view offset. X/Z retain their original snapshots even if helpers replace
the context pointer or mutate coordinates. Helper names and signatures
come from their existing Init C definitions; no stronger effect name is inferred.

The later gate requires signed `(Y-1583)<0`, squared sum<810000 and the
low16 bits of a fresh random draw<8192. A second unsigned draw modulo900
sets radius; the third supplies one angle byte to the existing trig helpers.
Their results are scaled in single precision, offset by the actual constants
`D_800A04D0=-2418` /`D_800A04D4=1775` and truncated. A fourth draw produces
variant0/1 from its low16 bits times2 scaled by1/65536.

The eleven constructor arguments are `(variant,(s16)X,1583,(s16)Z,
7,1200,37,10,30,3,8)`. Its actual interface uses byte variant, signed-halfword
coordinates, signed-byte vertical speed, unsigned-halfword lifetime/mode,
three byte ranges and a full SDK signed-word category. Note2437 qualifies
the constructor; this stage freshly checks its131 literal linked words and
the complete callback-to-constructor argument boundary. Its internals are
not represented as newly executed provider semantics.

## Matching boundary and verification

Every normalized instruction derives from exactly one C-emitted instruction.
The bijective permutation hoists only the outside flag-address LUI and
reschedules two pairs of argument constants around their branch/JAL delay
slots. Four branch displacements follow that permutation. Closed GPR roles
and the nonescaping SP+0x40 word are mapped to retail SP+0x44; the angle
byte stays atSP+0x4B. The word first holds the view offset and later radius.
Frame, saves, outgoing ABI homes, all arithmetic constants, access widths,
helper choices and ordered FP calculations remain present. No words are
inserted or omitted, and no replacement algorithm is supplied by guards.

- **60 symbolic paths** compare arbitrary scalar expressions, every public
  store, branch predicate, helper argument, FP operation and saved register.
  Complete private memory agrees under the explicit unescaped-word home
  permutation. Opaque helpers may change all external objects and outgoing
  argument homes. All181 words are structurally compared;16 instruction
  corruptions reject. Raw dead GPRs, literal private bytes and raw fault
  prefixes are not claimed identical.
- Both complete generated/generic padders equal an independent original-root
  substitution across all seven owner functions. Six other bodies/bindings
  and pools are unchanged. All12 prior owner guards remain intact.
  **182 changed-word controls and six relocation controls** reject;16 GNU
  links across four layouts qualify all ten named bindings, including HI/LO carries.
- Actual SDK validation has **14 pins and52 effective rejects** under IDO
  and native32. SDK32 words are `long`, not `int`. The actual player stride,
  field offsets, table entry and provider declarations are checked.
- **730 guest cases /2,190 executions** compare original/raw/padded public
  bytes, helper calls and observations. All256 angle bytes and mutation masks,
  transition/base reloads, signed low-word square overflow, height wrap and
  RNG boundaries are covered. **177 words execute**; the four unsigned-float
  correction words144..147 are statically matched and structurally proved,
  because the masked low16*2 value cannot be negative.
- **83 fired access-cut sets** compare complete original/padded memories,
  GPRs, FPRs, HI/LO, calls and traces. No literal raw fault-prefix claim is made.
- The complete actual43-word dispatcher runs **1,460 connected scenarios /
  4,380 executions**, reaching all43 caller words with selected/skip paths.
  A wrong forwarded view argument rejects. Original/padded complete state
  agrees; raw public effects and all outer calls agree.
- **703 native cases at each of O0/O2/O3** pass with UBSan; O2/O3 also use
  strict aliasing and LTO. All19,712 context bytes, global fields, helper
  arguments and observations are checked. Nine wrong bodies reject through
  ordinary failure exits.27 invalid indices or float-to-word cases remain
  guest-only, as do deliberate incoming/outgoing home overwrites.
- Four fresh seven-test runs cover embedded tools and an owned sibling
  namespace before/after adoption. Shared checks pass in both namespaces;
  **10,388 unchanged helper/fixture hashes** are checked. The real sibling's
  358 recorded states stay intact. These are not hardware FCSR or gameplay tests.

## Image, artifacts and continuation

Actual isolated Make runs all five stages of the unchanged owner recipe.
The independent original-assembly link, explicit full-image prediction and
normal production ELF agree: SHA256
`b39e7a421a506be077fc40cb30680197eb3fe877e9906a81468938f688ab35bf`.
All1,455 objects are audited;1,454 stay byte-identical. All5,947 other named
function bodies/addresses/extents and all189,088 protected data bytes across
720 owners remain fixed. The strict image delta is581 bytes:563 code and
18 explicitly accounted metadata bytes, including four symbol permutations.
There are zero exclusions and zero ELF growth. Normal production Make uses
704 unchanged IDO profiles; the ready check needs zero additional compiles.

Private evidence lives in `conker/build/game-next-function-150c79bc-n338-private/`.
The selected source is `candidate-v22.c`, the ledger `proposed-guards-v26.csv`,
and the reusable suite `tools.tests.test_game_region_motion_callback_150c79bc_match`.
See `task-seal-v52.json`, the pre-install bank, production/audit receipts,
four v54 namespace runs and the final committed checkpoint. Failed fitting
and fixture probes remain retained. The stopped dispatcher probe repeatedly
read the whole ELF; its successor caches the unchanged table once. The
symbolic indexed-address helper and reserved `saved_f` fixture field were
corrected in fresh versions before passing qualification. Packaged replays
correct the two ROM fixture paths to the pinned consumer ROM; both failed
v44 runs and the old package remain preserved.

Graphify is queried before recovery and refreshed after source changes.
Scoped AST reconciliation retains all101,549 old IDs and all33 N327 interior
annotations; it is not a full-corpus extraction. The root README receives
only its two aggregate matching rows; detailed updates stay in this note.

Next qualify **`func_151B9690`**, an181-word Game window. N330 `func_1519D454`
and N332 `func_151219D0` remain private, uninstalled and uncredited. Other
recorded holds and the closed final27 inventory remain unchanged. Host
Release and saves are untouched. Codex is the sole writer; zero Claude calls.
The90% goal stays **active**; no push is made.
