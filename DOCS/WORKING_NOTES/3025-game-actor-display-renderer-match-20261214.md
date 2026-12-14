# Actor display renderer match and explicit callback returns

Date: 2026-12-14. Consumer baseline `a1c4c305159f8264b8816516d2121fb6a42f2d6c`;
tools baseline `60838e05aa0ecdcc5fddf48aeace013bad706ba3`.

`func_15132B80` replaces its zero-return placeholder with the actor display
renderer. Its complete **151 words / 604 bytes** match, VA
**0x15132B80..0x15132DDC**, ROM **0x160030..0x16028C**, with the original
**112-byte frame**. Semantic C emits **82 words directly**; **69 derived,
relocation-aware expected-word guards** normalize compiler register allocation
and two independent opening moves. There are no inserted, omitted or alignment
words. This is a guarded match, not a natural instruction-for-instruction C match.
Owner: `conker/src/game/generated_15F680.c`.

Fresh production recount: **4,985 / 5,527 (90.19%)** total, **4,312 / 4,854
(88.83%)** Game, Init 492/492 and Debugger 181/181. Address drift is zero;
542 functions remain different. Conversion rows and denominators stay fixed.
The active 95% threshold is 5,251: **266 further matches** are needed.

## Recovered source and interfaces

The root uses the actual dispatcher signature `Gfx *(Gfx *, void *, s16)`.
The actor view retains every unknown byte through its 0x180-byte extent and
names only recovered fields. The final display-list lookup reuses the existing
constructor's `ExtendedResourceNode15F680 *` field at actor+0x8C, its `resource`
member and the resource's `data` member. This preserves all three original
loads and avoids interpreting an allocated node as a pointer-to-pointer object.
The lighting descriptor agrees member-for-member with the actual provider.

Visibility requires flag0x200000 and flag0x40000, with flag0x20000 clear. The
renderer selects segment8 from alpha, optionally dispatches the signed callback
byte (with -1 sentinel), then submits environment and geometry state. It reloads
flags after effectful calls. Optional lighting receives all nine original
arguments, including the signed view and late extra word. The late global matrix
page selects the actor matrix; the late resource chain supplies the final
display list. It returns the advanced graphics cursor.

The three actual callbacks `func_15133E84`, `func_15133EB8` and `func_15133FD8`
now explicitly return `Gfx *` and accept a graphics cursor as their first
argument. The first two explicitly return the texture helper result; the loop
callback returns its advanced cursor. Their raw instruction bodies remain
identical (13, 13 and 35 words). The final callback's three existing allocation
guards remain unchanged. These repairs remove source-level missing returns and
integer/pointer API mismatches; they earn no additional matching credit.

## Complete owner, guards and linked image

All **30 raw and padded neighbors**, all **four GLOBAL_ASM providers**, every
existing guard row (including **175 owner rows**), literal pools, shared header
files, original assembly, Makefile and compiler profile stay fixed. The source
adds the existing `structs.h` include. Both the generated and layout padders
agree on every function payload and binding. Independent original assembly
substitution produces the same complete padded object as the recovered C.

Guard derivation keeps entry/exit saves and every stack home fixed. It exchanges
the two saved roles only over their live body interval, closes a nine-register
scratch cycle over the late graphics interval, adjusts the short-lived A1
temporary, and exchanges the two independent opening moves. It changes no
opcode, immediate, access width, branch, delay-slot effect or symbol binding.
Six allocation controls reject changes outside that derivation. GNU links at
four independent carry layouts prove normalization commutes with relocation.

Private and ordinary production Make each execute one IDO compile through the
unchanged five-stage route, including both assembly-processor stages. All
**1,455 objects** are audited: **1,454 other whole objects** and **5,947 other
named functions** stay fixed. The complete linked image equals an independent
original-substitution link and a byte-for-byte prediction: **484 changed bytes,
466 code and 18 metadata**, **four closed symbol permutations**, zero growth or
exclusions. Five predictor controls reject undeclared image changes. All
**189,088 protected bytes / 720 owners** remain exact. Ordinary Make is ready
with zero further compiler invocations.

The global CSV receives only the target's 69 appended rows, with every old byte
an exact prefix. Installation retains the CSV's original timestamp after this
scope proof; the fresh source forces its sole owner. This explicitly reuses
unchanged guard applicability for other objects, avoiding hundreds of unrelated
compiles. There are no force-old arguments in ordinary production Make.

## Focused qualification and limits

- Guest: **1,288 vectors / 3,864 original, raw and padded runs**, every root word
  visited. An independent reference compares complete memory, ordered accesses,
  physical helper arguments and helper snapshots. Original/padded complete
  machine states agree literally; raw caller-clobbered register identities are
  not claimed equal across the qualified allocation change.
- Boundaries: **132 literal access cuts / 396 runs** compare memory, traces,
  physical calls, PC/delay and SP; original/padded fault states agree completely.
  All 256 alpha, signed selector and matrix-page byte values are covered in the
  guest model. Invalid callbacks use an explicit virtual table bank. Portable
  C fault behavior or arbitrary invalid array indices are not claimed.
- Native32: **1,284 guest-checked vectors / 7,704 direct and indirect entries**,
  four translation units, O0/O2-LTO/O3-LTO, strict aliasing, UBSan and fatal LTO
  type checks. Complete 384-byte actors, 1,024-byte output buffers, helper
  snapshots and canaries agree with explicit pointer rebasing and no byte
  exclusions. Eight C controls fail in all three profiles. This domain uses
  valid callbacks, matrix slots0/1 and bounded providers; guest aliases and
  incoming stack-home mutation remain separate guest evidence.
- Actual dispatcher: its complete **348-word / 144-byte-frame** original and
  101-record descriptor table are pinned. The root occurs at actual columns
  **25 and 72**, both mode1. **1,152 cases / 3,456 runs** exercise the two real
  JALR windows (36 and 16 words, 35 and 15 visited), saved next-node handling,
  returned cursor and mode1 budget rollback. A secondary-window mode0 fixture
  is identified separately. Four controls and two wrong-u8-pointer API
  rejections are effective. Only these named windows are newly qualified;
  earlier complete-parent receipts are reused under fixed fingerprints.
- Actual callbacks: **768 cases / 2,304 original/raw/padded runs** visit all
  words of the three callbacks, followed by **4,608 native entries** through
  their actual repaired C in two translation units and three profiles. Full
  actor/output bytes and live loop-count changes agree; six C controls produce
  18 failures. The 59-word texture helper is pinned and bounded here, not
  newly qualified in full.
- Interfaces: **12 GNU links / four carry layouts**, two quiet SDK compilations
  of the root, all three callbacks and all three provider definitions, with
  **80 concrete API/member/offset rejection compilations**. Resource types and
  both first-member offsets are checked against the constructor's actual view.
- Both embedded and independent tools namespaces run **nine focused tests**,
  seven fresh roles and two fresh IDO compiles each. Post-install image/input
  checks are fresh; those cold semantic receipts are explicitly reused. Shared
  helpers and previous fixtures are fingerprinted, with prior broad suites
  identified as reused. No routine Claude call is used.

The first tools packet ran its controls at import time and then inherited the
model's `main`, causing a duplicate model execution. Its failed cold output and
all twelve packet files are retained in the earlier private folder. The new
packet gives controls their own explicit `main`. Before adoption, the draft's
`Gfx ***` resource view was replaced by the constructor's named types; fresh
qualification proves all 31 raw function bodies/bindings, the entire guard CSV
and the complete padded owner equal the earlier measured draft. Earlier
bounded source, SDK-layout and caller-fixture failures remain preserved too.

Source SHA-256: `2b58d6104caa67e76c40cfc3f102263aa8af55a7aafb16309e3d12ac158e0170`.
Padded owner SHA-256: `0aa759830240c9663b73524940260598e1c568a670de65c12d5b72e2cdaa594f`.
ELF SHA-256: `8ef37d5ba119d45f343bdbe2d49341ddaaf6c60860cf2981874181967b336f3b`.
Read-back private bank SHA-256: `a3b8aa0d1d4dd1282edafe0959758eb1de6c3046c8e41bb5d739e61c5e9d888f`.

Scoped Graphify refresh covers this owner and the task AST, retaining all
106,484 previous IDs and all 33 N327 annotations. The previous fail-closed full
update receipt is explicitly reused; full-corpus extraction is not claimed.
Root README receives aggregate rows and the verification date only. The real
sibling tools checkout's 358 dirty states, all seven private holds and sampled
host files remain fixed. The frozen host Release and saves are untouched;
guest/model results do not establish visible gameplay or GPU acceptance.

- [x] Qualify, bank, adopt and recount func_15132B80 and repair callback returns.
- [ ] Qualify the next ordinary Game function toward active 95%.
- [ ] Continue private holds, C deferrals and the original ASM boundary audit.
