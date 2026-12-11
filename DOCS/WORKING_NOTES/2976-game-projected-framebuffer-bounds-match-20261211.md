# Working Note 2976 - Projected framebuffer bounds match

Date: 2026-12-11. Task: N333. Function: `func_150CE200`.

Selected source SHA-256: `ed089f3ee665105009cda1303cb9b30a37a13b6250f59e72861aeef81202ad8c`.

## Result and accepted progress

The zero-return placeholder in `conker/src/game/generated_FB600.c` is replaced
by a complete projected framebuffer-bounds callback. Its entire 148-word slot
at `0x150CE200..0x150CE450` (ROM `0xFB6B0..0xFB900`) is byte-exact after 14
expected-word and relocation guards. Semantic C emits 134 words directly.
Both versions retain the 80-byte frame, saved return-address lifetime, local
homes, two helper calls, floating-point expressions and memory operations.
No words are inserted or omitted, and no frame or algorithm replacement is
used. The four other owner functions remain unchanged.

Normal production Make and a recount of its actual ELF accept **4,940 / 5,527
(89.38%) total**, **4,267 / 4,854 (87.91%) Game**, Init 492/492 and Debugger
181/181. Address drift is zero; 587 converted functions still differ. Another
**35 matches** reach the current 90% threshold of 4,975. Conversion rows and
denominators are unchanged. The final 27 inventory/layout audit stays closed.

## Recovered behavior and actual interfaces

The callback has the real interface `s32 func_150CE200(u8 *record)`. Its
payload starts at `record + 0x18`, inside the existing 0x8F0-byte
`LargeOwnerPayloadFB600`. The recovered layout names the four signed bounds,
two projected coordinates and existing horizontal/vertical source maps.
It preserves the factory's complete allocation/copy extent and the separate
renderer layout. Actual SDK `struct127` supplies a signed 32-bit state at
offset 0, identity byte at `+0x3B`, and `struct255 *` matrix storage at
`+0x1D4`; the relevant matrix begins 0xD00 bytes into that backing allocation.
The partial SDK `struct255` declaration is not enlarged.

Inactive owners or an identity mismatch return zero. A missing matrix or
failed projection clears only enabled bit 0 and returns one. Otherwise,
the retained point `(0, -49, -2)` is transformed into an array/`struct17`
union, then projected using the low byte of `D_80082FA4`. The real helper
contracts are `void(f32 *, f32 *, u8 *)` and
`s32(struct17 *, f32 *, f32 *, f32 *, f32 *, volatile u8)`.

Owner-space radii multiplied by reciprocal depth produce four truncating
signed bounds. The callback converts those integers back to float for its
original rejection/clipping comparisons. An off-screen rectangle keeps its
four computed bounds but clears bit 0. Accepted rectangles clip to
`[0, 291] x [0, 215]`, set bit 0 and return one. Other flag bits remain intact.

The actual two-slot registry is `D_8008B0D0`; slot 1 points to this callback
at ROM `0x22FB94`. No literal JAL targets the root. The complete 41-word
`func_1515FFEC` dispatcher, including callback selection, signed timer wrap,
expiry and retirement on callback result zero, is executed in caller tests.
Computed callers are not excluded from the interface audit.

## Guard, literal and complete-image evidence

Two identity-load words exchange dead T8/T9 roles before an unchanged equality
comparison. Nine words normalize a closed radius/projected-coordinate load
schedule and the same ordered floating-point multiplication trees. Three
words restore the success flag/return schedule around an unchanged branch.
Symbolic proofs compare completed registers, read/write multisets and ordered
FP expression trees for the relevant blocks.

The compiler produces one 291.0f literal and 12 zero alignment bytes. A new
mandatory `check_framebuffer_bounds_150ce200_pool.py` gate verifies all 16
bytes, section flags, every owner function/extent/body, the complete relocation
map and exactly two root literal references before padding. The two original
references bind to retained `D_800A0800`; padded pools stay fixed. The original
linked `.game_data` has writable merged flags; this work does not infer ELF
read-only protection for that retained word. Both padders reject 28 changed
expected words in total. Another four padder relocation corruptions, 16
literal/alignment corruptions and four pool-relocation/ownership corruptions
are rejected. Sixteen independent GNU links check rebasing across boundaries.
All 16 prior owner guards remain unchanged.

Actual isolated Make runs the normal preprocessor, IDO, postprocessor,
mandatory literal gate, padder and assembler, then links all 1,455 recorded
objects. An independent original-assembly substitution and byte-for-byte ELF
prediction agree with that result. Only 425 code bytes and two symbol-size
metadata bytes change; there is no image growth, symbol permutation or image
exclusion. All 5,947 other named functions, four owner neighbors and 189,088
protected data bytes remain fixed.

## Semantic and native qualification

- The real SDK body/layout contracts pass 39 pins and 36 effective ABI/layout
  rejection controls. SDK `s32`/`u32` remain long/unsigned long, not int.
- Root guest tests execute original, raw C and padded C across 2,580 cases
  (7,740 executions), reaching 145 of 148 words. All 256 flag, identity and
  selector bytes, signed states, projection results, clipping boundaries,
  legal helper mutations and special FP patterns are covered. The three
  unreachable duplicate loads remain literal. Complete RAM, private frame,
  calls and results agree; original/padded access-cut state agrees at 96
  fired cuts.
- Actual dispatcher tests cover 624 cases / 1,872 executions, all 41 caller
  words and 58 fired caller access cuts, with complete caller/child memory
  comparison. Other registry callbacks and retirement are explicit observers.
- Native SDK32 tests pass 2,555 defined-C cases at each of `-O0`, `-O2`, and
  `-O3` with strict aliasing, LTO and every trap-UBSan check enabled. Two live
  record addresses alternate and both records' surrounding bytes are checked.
  All nine broken semantic variants must exit normally with assertion code
  11; no crash or sanitizer signal earns rejection credit. Twenty-five guest
  cases involving invalid float-to-signed conversion are excluded from the
  portable native corpus.
- Seven focused public tests pass freshly in both tools namespaces before
  and after installation. Shared tool checks pass in both namespaces, and
  10,324 unchanged shared helpers/fixtures are freshly fingerprinted. Prior
  unchanged broad suites are reused explicitly, not described as fresh runs.

Both projection helpers are typed observers in the root/caller tests. Their
actual retail bodies and source contracts are pinned and unchanged; this is
not execution of a complete game renderer or a gameplay/hardware claim.
Guest invalid conversion uses the explicitly stated nontrapping INT_MIN
model. Raw instruction fault prefixes, transient private registers, COP1
exceptions and hardware FCSR parity are not claimed. Original/padded literal
access-cut agreement is reported separately from raw semantic agreement.

## Native harness investigation and review disposition

The original singleton-record fixture passed O0 but trapped in optimized LTO
builds. Class-isolation diagnostics tied the path to object-size checking.
Compiler IR placed the trap at the projection mock's first point read after
constant-propagated specialization. Disabling LTO, IPA constant propagation,
or object-size checking was diagnostic only and was never accepted as a
passing gate. Small union controls passed, while pointer-check removal,
materialization, selector changes and exit-launcher changes did not settle
the singleton failure.

One focused, tool-free Claude advisory suggested dead-output/pointer-liveness
effects. Independent controls did not establish that explanation; no dummy
source operation or provider noinline attribute was adopted. The final
fixture uses varying live record addresses, retains every original assertion,
adds inactive-record protection, and passes the complete original compiler
and sanitizer flags. Both providers remain inline eligible. The failed
singleton evidence is retained; no general compiler defect or compiler fix is
claimed. A replay adapter's initially missing `.rodata` binding was also
corrected and its failed source/receipt retained. Neither issue changed the
selected decomp source or earned matching credit.

## Banking, documentation and next work

Baseline consumer: `a35ec9ead00b6b5376ca10137c481a1eead7231b`. Baseline tools/pin: `fba5a200bfecb138a4203d2bf7c340a18d1af8a1`.
The actual production plan uses all 704 ordinary IDO invocations without
forced-old targets. Every frozen input is checked before source replacement;
reachable output backings are detached to protect the frozen baselines.
Private bank `private-bank-v71.zip` has SHA-256
`3d33d815b91c6922fd7fe3c9353b4ec51520547c5e5a29ac333bb2f554845649`;
all 605 unique blobs / 894 file entries were independently read back.
The 2,006-file compiler context and original candidate/evidence remain in
place. Identical files in the completed N331 test copy were deduplicated
against verified frozen copies, reclaiming about 45 MB while retaining paths
and contents. No frozen baseline, compiler context, save or Release artifact
was removed or modified by that cleanup.

The 704-compiler build completed with the predicted ELF before C: filled
and prevented a subsequent readiness-log write. The failed controller is
retained without a synthesized success receipt. Recovery v80 checks the
completed compiler log against all 704 planned commands, verifies the actual
ELF and unchanged progress rows, reruns ordinary ready Make with zero new
compilers, and performs a fresh recount. Archive-first retirement of 32 closed
test trees preserves all 7,484 files / 302,503,680 logical bytes in independently
read-back banks. Failed or unqualified test groups are left untouched. The
six emergency archives were verified in the existing WSL tmpfs before removal
and copied/read back on C: afterward; the remaining archives were durable on
C: before removal. See `old-replay-retirement-v81.json`. Production source,
candidate originals, all frozen baselines and compiler contexts remain intact.

The root README changes only its two aggregate rows. This note and five
concise DOCS indexes contain the narrative. Graphify receives a scoped AST
refresh that retains all old IDs and all 33 N327 annotations. No forced shrink,
full-corpus re-extraction, dependency upgrade or provider switch is used.
The dirty real tools sibling's 358 recorded file states are preserved via a
separate test namespace. Tools are committed before the consumer pin; no
remote push is requested. The host sibling has no applicable source checkout
here, and its Release and saves stay untouched.

Key receipts under `conker/build/game-next-function-150ce200-n333-private/`:
`objects-v20`, `inventory-v21`, `interfaces-v22`, `guest-v24`, `caller-v34`,
`native-v57`, `guard-controls-v58`, `Make-v60`, `images-v62`, the four namespace
replays, `production-v80` and `production-audit-v81`.

- [x] Recover the complete callback and real SDK/callback contracts.
- [x] Qualify the closed guards, literal ownership, both padders and rebases.
- [x] Pass guest, actual dispatcher and defined native controls.
- [x] Bank evidence, adopt via normal Make and audit/recount its complete ELF.
- [x] Update aggregate README rows and detailed working documentation.
- [ ] Continue ordinary Game matching at `func_150EBC80`.
- [ ] Complete another 35 accepted matches for the current 90% target.

N332 `func_151219D0` and N330 `func_1519D454` remain private, uninstalled and
uncredited. Existing type/ABI deferrals and the final 27 audit remain intact.
