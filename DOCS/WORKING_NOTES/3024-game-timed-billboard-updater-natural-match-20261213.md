# Timed billboard updater natural match

Date: 2026-12-13. Consumer baseline `3ade3cbbfa05aae49fd113474d27be7f7f1265cb`;
tools baseline `0cc0233f58bec1c457fa1602a4326398ac796f8d`.

`func_15149838` replaces its zero-return placeholder with a recovered timed
billboard updater. All **151 words / 604 bytes**, VA **0x15149838..0x15149A94**,
ROM **0x176CE8..0x176F44**, emit naturally with the original **40-byte frame**.
There are no new guards, insertions, omissions, alignment or compiler-profile
changes. All **35 raw and padded neighbors**, **159 existing owner guards**,
shared headers, Makefile and original assembly remain fixed. Owner:
`conker/src/game/generated_176A00.c`.

Fresh production recount: **4,984 / 5,527 (90.18%)** total, **4,311 / 4,854
(88.81%)** Game, Init 492/492 and Debugger 181/181. Address drift is zero;
543 functions remain different. Conversion rows and denominators stay fixed.
The active 95% threshold is 5,251: **267 further matches** are needed.

## Recovered state and behavior

The private `TimedBillboardTargets15149838` view covers the 0x50-byte state
block at actor+0x110. Width, height and signed integer value have independent
signed halfword timers/periods, targets and float interpolation factors. Its
unused fields stay explicitly retained. The constructor also initializes the
tail; this partial view does not claim types for every retained byte.

Each timer subtracts the current signed global tick using wrapping word
arithmetic, stores the low halfword, then tests that stored signed value.
Expiration resets the timer from unsigned RNG modulo the sign-extended
period. Integer RNG calls are explicit statements before the subsequent live
period/range reads. Width chooses a uniform target between its lower/upper
values. Height uses a second integer draw's low two bits to choose either
the lower-to-middle or middle-to-upper interval. Each extent approaches its
target by its own factor. Float RNG expressions preserve retail's actual
late bound reads; effectful native controls check that order.

The integer target uses an inclusive unsigned wrapping span. Updating the
current signed value converts both signed words separately to float, takes
their difference, multiplies its factor, truncates toward zero, then adds
with explicit wrapping arithmetic. These conversions are not replaced by
integer subtraction. If signed actor life+0x1C is below five, the original
five-argument byte-state setter receives category+0x70, nextKind+0x158,
channel+0x72 and identity+0x73. The root then writes life300, clears flag bit0
from the late flag word and returns one.

The original 186-word constructor is pinned but its production C remains a
null-return placeholder. The 18/25-word handwritten RNG routines and shared
64-bit seed are pinned; tests use bounded RNG contracts, not a claim about
their complete hardware behavior. The sole aligned callback literal is
ROM0x22E854 in the unchanged 176-byte table at D_80089D60, index13. No aligned
direct JAL/tail-J entry appears; arbitrary computed pointers are not ruled out.

## Complete owner and existing pool dependency

The recovered declaration order and combined float expressions emit all 151
instructions and canonical bindings exactly. Explicitly separating the
integer draw from its modulo strengthens source sequencing without changing
any emitted word. Independent original assembly substitution produces the
same complete padded object; the layout padder independently agrees on every
function payload and binding. All 35 other source bodies remain unchanged.

The existing fail-closed `check_radial_burst_1514ab5c_pool.py` pins every raw
function identity in this 36-function owner, not only its pool user. Its
manifest advances **only func_15149838's identity**. All other JSON fields,
35 identities, checker code, 28 retail literal bytes plus four alignment
bytes, and exclusive pool ownership by func_1514AB5C remain fixed. The old
context rejects the new root; the derived new context passes; target and
neighbor corruptions fail. No checker relaxation or owner exclusion is used.

The private actual Make uses an independent tools shadow containing only
that context advance. Ordinary production uses the tracked updated manifest
and unchanged checker. Prior N376 radial-burst semantic receipts are reused
under unchanged burst/pool/caller fingerprints; its old whole-owner fixture
is not called a fresh pass for this new root context. Current full-owner
checks and both actual six-stage builds are fresh.

## Focused qualification

- **Guest:** 1,484 vectors / 4,452 original, raw and padded runs compare an
  independent reference, complete machine/actor state, helper snapshots and
  FCSR. All eight expiration combinations, all 256 identity/next-kind bytes,
  four rounding modes, sticky flags, late global/bound reads and a guest-only
  global/actor alias are included. All 147 normally reachable words execute.
- **Boundaries:** 185 literal access cuts / 555 runs compare complete fault
  prefixes. All four retained BREAK7 words execute in 144 private zero-DIVU
  probes; 48 missing-BREAK controls fail. The explicit HI=dividend,
  LO=0xFFFFFFFF choice is a private test contract, not a VR4300 divide-by-zero
  result claim. Portable C division-by-zero/fault behavior is not claimed.
- **Connected originals:** 128 cases / 384 runs execute the actual table/JALR
  caller window and all 16 setter words. The complete 195-word parent is
  pinned; only its 14-word window (13 visited) is accepted. Sixteen settled
  paths through the pinned 88-word predecessor select callback13, followed
  by 48 root runs. The remaining predecessor paths and full parent are not
  newly qualified. Two changed-return controls expose the caller stop flag.
- **Native32:** 555 independently guest-checked vectors / 3,330 positive
  entries at O0, O2-LTO and O3-LTO across four translation units. Complete
  352-byte actor initial/final state and every helper snapshot, actual
  existing C setter, canaries, strict aliasing, UBSan, float-cast-overflow
  and fatal LTO type checks pass. Ten controls produce 30 effective failures,
  including early period/bound reads. Native vectors use the valid cast and
  nonzero-divisor domain, disjoint typed storage and round-to-nearest; guest
  alias, fault and alternate-FCSR acceptance remains separate.
- **Interfaces:** 12 independent GNU links at low halves0/0x7FFC/0x8000/
  0xFFF8 compare every byte/binding. Two SDK32 compiles are quiet; 78 concrete
  incorrect API, member-type, size/alignment and offset contracts are rejected.
- **Cold tools:** eight focused tests in each tools namespace regenerate six
  semantic roles, native vectors and two real IDO compilations per namespace.
  Private Make, scope and image receipts are explicitly reused under their
  hashes. Shared helpers/old fixtures remain fixed. The independent overlay
  preserves all 358 real sibling dirty states. Routine Claude calls: zero.

An initial normal vector admitted an inclusive span that wraps to zero;
the original DIVU witness moved it into the explicit trap domain. An older
float-conversion helper's RNE-only behavior was replaced in this private
oracle by the qualified four-rounding arithmetic path. An initial image
script's broad count replacement accidentally changed ENTRY to0x15149848;
the frozen slot assertion rejected it, and the corrected literal address
was rechecked in a fresh independent link. These were fixture corrections;
production C was not changed to hide failures. Failed probes are retained.

## Adoption, complete image and preservation

All 15,128 live inputs and 15,085 frozen copies are checked before adoption.
Private Make, independent original-substitution link and complete prediction
agree on **442 changed bytes: 440
code / 2 size metadata**. Symbol permutations,
image growth and exclusions are zero. All 1,455 objects, the other 1,454
complete objects, 5,947 other named functions and 189,088 protected bytes
across 720 owners are audited.

After independent archive readback and output detachment, ordinary production
Make performs one planned IDO invocation / six owner stages, with no forced
old targets, in **45.06 seconds**. The complete predicted
ELF, map and conversion rows agree; ready compiler work is zero. Source and
the sole pool-manifest identity are adopted together. Makefile bytes and
timestamp are unchanged.

Source SHA-256: `13f5504f6a86c712fff8ea4443867465fbfcfc5e0f0fad1256cfe21c7df8f540`.
Padded owner SHA-256: `42380f1df77a07355ed99e99c8d56b0dcc1f52df5d268aa01238a1b50e876a12`.
ELF SHA-256: `fdbaf96df051fad0faa0be54a46611269ae7d981a84f1ac14c54cf1fbfa9cd18`.
Read-back private bank SHA-256: `f854a0d86a523047e15d3e6b7d423d2e06a7453e4a162faea9e4c2c0a3239cbb`.

The final bank records production, tools, documentation and scoped graph
evidence. Every old graph ID and all 33 N327 annotations are retained;
full-corpus extraction is not claimed. Root README changes two aggregate
rows only. Host scene source is still a stub and active-build provenance is
unestablished; sampled source, frozen Release and saves are unchanged. All
seven private holds, C deferrals and the 27-function original ASM audit stay
open. Guest/model matching is not visible gameplay acceptance.

- [x] Qualify, bank, adopt and recount func_15149838.
- [x] Qualified `func_15132B80`; see [Note 3025](3025-game-actor-display-renderer-match-20261214.md). Active 95% continues.
- [ ] Continue private holds, C deferrals and the original ASM boundary audit.
