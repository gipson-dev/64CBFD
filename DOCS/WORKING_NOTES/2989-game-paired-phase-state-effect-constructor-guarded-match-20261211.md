# Paired phase-state effect constructor guarded match - 2026-12-11

`func_15108850` matches all **153 words / frame256**: **136 direct C words
and 17 derived expected-word guards**, with no insertions, omissions or
alignment tail. The production recount is **4,950 / 5,527 (89.56%)** total
and **4,277 / 4,854 (88.11%)** Game. Init remains 492/492 and Debugger
181/181; address drift is zero and 577 converted functions still differ.
**25 more** matches reach the current 4,975-function threshold for 90%.
The conversion rows are unchanged. The preceding
[camera-relative bone update hold](2988-game-camera-relative-bone-update-private-recovery-and-signed-zero-hold-20261211.md)
remains private and receives no matching credit.

## Recovered source and interface

Owner `conker/src/game/generated_135D00.c` retains its ten other functions.
Original assembly remains in `conker/asm/135D00.s`. VA
`15108850..15108AB4` corresponds to ROM `135D00..135F64`; the original
612-byte body SHA-256 is
`578cf2181966896d76ada56875b4d19c8466b60a2b2afea399cb3f9fe408fe33`.

The recovered API is `void func_15108850(s32 sourceWord)`. The complete
nine-word original caller `func_15009870` forwards its first word and ignores
the result. Its only direct retail call is at ROM `36D2C`; the aligned retail
function-pointer census has no entries. An explicit declaration is added in
`conker/src/game_36680.c`. Both actual five-stage caller-owner recipes prove
all 82 raw functions, bindings and pools unchanged, and its complete padded
object remains byte-identical to the frozen baseline.

The constructor creates assets 427 and 428 with separate 60-byte descriptors
and 36-byte phase states. Both requests use mode1, extra-size36, priority255
and context1. Their descriptor selectors distinguish the two callbacks.
Each state initializes four positive-zero floats, scale226, lookup index999,
tag255, countdown-1 and active1. The retained state and descriptor bytes are
left untouched, as required by the original copies.

After the first successful allocation, the constructor copies its state to
`created + *(u32 *)(created + 0x50) + 0xF8`. It then requests a child through
the actual six-byte `Header` API: type2, selector8, lifetime300, subtype19,
extra-size4, priority255 and context1. A successful child receives the
linked owner word at +0x18. The owner word and header occupy one meaningful
scratch aggregate, preserving the original provider-visible owner-prefix
lifetime. The second effect is attempted independently of either earlier
allocation result and receives its own state on success.

Canonical factory, child and SDK `memcpy` declarations are used, including
`size_t`. Source comments describe the constructor and retained bytes.
The selected complete owner source SHA-256 is
`bd7addec2c3d01aa359357c17668151fb717fb139a05b2479495970a553c3942`.
No shared header, compiler profile, Make recipe or layout changes.

## Closed normalization

The actual O2/g3/mips2/o32 source emits 153 words and frame256. The 17 guards
derive only a bijective initialization schedule and two commutative `addu`
operand orders. They swap independent constant/stack-store work, move the
linked-owner store across disjoint header/outgoing/incoming-home accesses,
and preserve the six helper-call positions and their three named bindings.
Both the owner word and priority are ready before the child call executes.
All floating-point words, stack addresses, saved roles and retained bytes
remain fixed. The 159 previous owner guards and the whole prior CSV remain
an exact prefix. The independent original assembly agrees with every
derived word and relocation.

Both complete owner padders equal an independent original-function
substitution. Sixteen real GNU rebased links qualify all three JAL bindings;
HI/LO carry cases do not apply to this root. Both padders reject all
34 stale-word checks and two stale-relocation checks. Wrong replacements,
placeholders and stale raw-body/binding inputs are effective controls.

## Execution evidence and fixture corrections

- Actual SDK32 compilation qualifies 47 width/layout/API pins and rejects
  118 incompatible IDO/native cases. The descriptors are 60 bytes, state36,
  header6 and linked scratch aggregate12.
- Original, raw C and normalized guest execution pass 528 cases each, with
  all 153 original words reached. All 10,344 public bytes, helper arguments,
  complete descriptor/header/copy packets and before/after observations are
  compared. The normalized routine also agrees in complete CPU/RAM/private
  stack/trace state. All 260 access-prefix cuts fire and agree. An otherwise
  publicly invisible saved-F20/F21 defect is rejected.
- The complete nine-word original caller passes 528 connected cases across
  all three bodies; all nine words are reached. Its 141 complete access cuts
  and an effective wrong-forwarding control pass. Guest-only incoming-word
  home aliasing is relative to the actual parent frame.
- Native32 O0/O2/O3 each pass 512 cases against vectors from original MIPS,
  with strict aliasing, UBSan and float-cast traps; O2/O3 also use LTO and
  fatal LTO type mismatches. All retained bytes remain checked. Only typed
  scalar endianness and real pointer tokens are canonicalized. Eight broken
  C variants and two broken caller variants are rejected.

The stopped native15 O2 fixture inlined both the caller and constructor
into the stack-prefill function, leaving their already-allocated retained
bytes outside its fill range. Native16 preserves the actual caller ABI
boundary after prefill with a harness-only `noinline,noclone` attribute;
the selected C and its MIPS profile are unchanged. All three corrected
profiles pass. The original failure and its symbol inventory are retained.
The saved-FP negative control likewise needed to catch the shared oracle's
existing fail-closed assertion before checking its public equality.

Early caller scripts stopped on a missing frozen ROM copy and incorrect
JAL indexing/region reconstruction. The corrected check uses the pinned
retail input and actual call at parent word3. A completed parallel Make was
audited by command multiset after its original ordered-list assertion
rejected harmless scheduling order; the completed build was not repeated.
The caller owner was already in the normal guard dependency plan, so the
fresh production plan remains 704 IDOs. Stopped probes remain banked.

## Build, full image and adoption

The private ordinary build executes both affected owners' complete recipes.
Its image equals the independently linked original substitution and strict
whole-image prediction. All 1,455 recorded objects are audited; the other
1,454 are byte-identical. All 5,947 other named functions retain their
addresses, extents and bytes. All 189,088 protected bytes across 720 owners
match. The only 475 changed ELF bytes are 473 target code bytes and two
symbol-size bytes. There is no image growth, symbol permutation or exclusion.
Five deliberately undeclared image corruptions are rejected.

The seven-role focused suite completes before and after installation in
the embedded tools namespace and an independent sibling overlay. All 358
real sibling dirty states remain intact. The initial pre-install runs passed
all six other roles; the packaged caller role then passed freshly after its
ROM lookup was corrected to the pinned retail input outside the source-only
compiler context. Those six results are explicitly reused under unchanged
model/source/tool fingerprints. Both post-install suites run all seven roles
freshly. Shared tools checks pass in both
namespaces; 10,450 unchanged helper/fixture fingerprints support explicit
reuse of prior broad suites. The private evidence bank is independently
read back before source replacement. All reachable output hardlinks are
detached before ordinary production Make.

The actual normal production build executes all 704 planned IDOs without
force-old overrides, equals the independently predicted image, and leaves
ordinary Make ready with zero additional IDOs. All original inputs and
recorded objects are reconciled. The accepted ELF SHA-256 is
`689fda398088936f902f011b746f11bd32fc1fa8bd85131865ccc67c35fc351e`.
Detailed receipts and stopped probes reside in the ignored
`conker/build/game-next-function-15108850-n345-private/` evidence bank.

Claude calls: **0**; the source, ABI and fixture questions were settled by
local measurements. Factory/child/copy providers are bounded observers;
this does not establish their deep implementation, hardware FCSR behavior
or gameplay acceptance. The legacy `64CBFDOGL` scene stub and configuration
were inspected read-only: their provenance consumes ROM words, so an
automatic decomp-C source patch is not applicable. Host files, saves and
the frozen Release were untouched.

Documentation remains in this note and concise DOCS indexes. Root README
changes only two aggregate rows. Graphify receives its ordinary AST-only
update attempt and a separately qualified scoped retention refresh; this
is not a full-corpus extraction claim. Local tools commit precedes the
consumer pin commit; nothing is pushed. The wider matching goal stays
active, with N330/N332/N339/N344 private and uncredited and the final27
assembly inventory closed.
