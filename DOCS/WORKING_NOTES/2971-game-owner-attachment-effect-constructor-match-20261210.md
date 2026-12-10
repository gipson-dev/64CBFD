# Owner attachment-effect constructor matched - 2026-12-10

`func_1519D030` is recovered from its zero-return placeholder as a complete
semantic constructor. All **132 words** and the **200-byte frame** emit directly
from C. Its three call bindings and preset-table binding retain the original
relocations. The root uses no expected-word guards, inserts or omissions.

The actual production recount is **4,937 / 5,527 (89.33%)** total and
**4,264 / 4,854 (87.85%)** Game, with **zero address drift** and **590** different
converted functions. Init remains492/492 and Debugger181/181. The current90%
threshold is4,975, leaving **38** functions. Conversion counts and all four
progress CSV files are unchanged. Only this constructor earns new credit.

## Source and original contract

- Owner: `conker/src/game/generated_1CA420.c`; original `conker/asm/1CA420.s`.
- VA `0x1519D030..0x1519D240`; ROM `0x1CA4E0..0x1CA6F0`;132 words.
- API: `u8 *func_1519D030(u8 *owner, s32 presetIndex, s16 duration,
  u8 persistent, u8 channel, s32 context)`.
- Selected canonical source SHA-256:
  `0ae9d295b2f146e6f847291e1d1bb1c45404091f612a129144d6d1ff1977e424`.
- Complete padded owner SHA-256:
  `baeb5e8b1e1b4a879e7d862738ae787cd95f8f41c78524896d1aa2bd278d322d`.

The null-owner path returns before indexing the preset table. A live owner
selects a64-byte preset, snapshots owner position/identity, builds a96-byte
payload and a separate28-byte factory request, and optionally transforms the
attachment point. The request combines the persistent flag with flag values0x2 and0x4,
narrows the preset count to a byte, carries the signed duration, and requests
kind4. The actual11-argument factory receives payload96, entry stride36,
selectors3/3/3, channel and context. A successful allocation receives the
complete96-byte payload through its pointer at offset0x98; failure returnsNULL.

The shared local point type contains the actual three-element `f32` array.
Copies use compatible instances of that type. Owner scalar fields and the
matrix pointer use the actual SDK `struct127` members. `struct255` has size580;
the original matrix access still advances explicitly by64 bytes. The SDK's
opaque padding at0x2F0 is retained; no nonexistent `unk2F4` field is invented.
The list cell at0x2F4 uses the actual provider's `GameListNode *` type.

The local `memcpy` declaration now uses the actual SDK `size_t`, replacing its
incompatible `u32` declaration. Both types are32 bits here but differ in C
type. Both IDO and native32 reject the old signature against the actual copy
definition. The correction changes none of the23 raw function instruction or
relocation payloads. The native fixture executes the actual SDK byte-copy C
body with the corrected declaration.

## Existing caller and helper repair

The actual list lookup is
`s32 func_1514ED3C(GameListNode *, s32 key, GameListNode **)` and the actual link
provider is `s32 func_1514EC1C(s32 object, s32 ownerAddress, s16 key)`.
`func_1519E464` now declares and uses those interfaces: it explicitly converts
the record address to the32-bit key and calls the link provider with three
arguments. Retail word3 overwrites incomingA3 before any read; the previous
fourth argument was unsupported. Pointer-to-signed-word conversion follows
the prepared32-bit o32/native implementation, rather than claiming portable
pointer representation. The caller's existing67-word slot remains byte-exact.

The callback's guard block shrinks from28 rows to **12**: two words change its
private frame64 to56, eight change its retirement-byte or created-pointer
stack homes, and two change a closedT8/T9 identity comparison allocation.
The comparison branch and memory-read order are unchanged. Each preimage is
checked, and deliberate corruption of every one is rejected by both padders
(24 effective rejects). No algorithm, call instruction, relocation, insertion
or omission is guarded. The constructor has zero guards, and all other ledger
lines, including the owner's other24 guards, are preserved byte-for-byte.
The transform wrapper uses the correct SDK owner/matrix and shared point types;
its46 raw words remain unchanged. Existing callers/providers receive no new
matching credit.

## Measured qualification

- All23 owner definitions qualified;21 other raw functions and all22 padded
  neighbors fixed. Both generated and generic padders produce the complete
  same9,056-byte object as an independent original-assembly substitution.
  Sixteen GNU links across four rebases exercise all four external bindings,
  including HI16/LO16 carry seams for the preset table.
- Four literal JAL sites were found in the entire original ROM, three in
  `1CA420.s` and one in `50D80.s`; there are no literal function-pointer words.
  Computed callers are not excluded. The external12-word caller window at
  `0x1502566C` was tested through both observed exits. It discards the return
  and writes its own success result; its complete parent remains unrecovered.
- SDK checks pin71 widths/layouts/offsets and exercise32 effective ABI rejects
  across actual IDO and native32 compilers. The actual four provider signatures
  and SDK copy definition compile against the selected declarations.
- Guest constructor:643 cases/1,929 executions, all132 words visited, original,
  raw and padded full state/access traces identical. The actual46-word transform
  wrapper,115-word factory and11-word copy loop are connected. Every channel
  byte and factory-count byte is actually observed. There are329 original/padded
  access-cut pairs,32 cases through the complete42-word two-call parent, and48
  cases through the external caller window.
- Existing callback:320 cases/960 executions, all67 words visited. Original and
  padded full states agree. Raw C uses a different private frame, so only its
  defined public state and call projection are compared; the callback's guest
  constructor invocation is an observer boundary in that suite.
- Native:659 constructor calls and5,248 valid-owner callback calls per profile,
  at O0/O2/O3, using six separate translation units, actual factory/membership
  C bodies and the actual SDK copy body. Strict aliasing, LTO type checking and
  trap UBSan pass, as do13 ordinary defined-C semantic controls. Untagged
  allocated storage and proper scalar/point types avoid an incompatible fixture
  aggregate. All256 actual allocator channels and factory count bytes are
  asserted. Deep transform and the three-argument attach operation are typed
  native observer boundaries; their actual C bodies are not executed there.
  Indeterminate reserved bytes and absent-transform position values are not
  compared as portable C values. Guest-only incoming-home mutations remain
  separate from the native claims.
- Actual isolated Make initially compiles one owner. Independent GNU linking
  and complete ELF prediction agree with it. Ordinary production Make then
  performs **704** IDO invocations with no ignored prerequisites:695 profiles
  equal the preceding normal plan and nine extra guard-ledger dependents use
  the unchanged frozen Makefile. All1,455 objects are freshly audited;
  every other1,454 object is completely unchanged. Ready Make adds zero IDOs.
- The whole ELF changes402 bytes:388 code bytes in the recovered slot and14
  accounted symbol-table bytes, with two symbol serialization permutations,
  no growth and **zero exclusions**. All5,947 other named functions preserve
  body/address/extent. All189,088 protected bytes across720 owners match.
  The entire production linker map and all progress CSV bytes are unchanged.
- Both embedded and isolated sibling tools namespaces pass six fresh focused
  tests before and after installation. Shared tools checks pass in both;
  10,290 unchanged helper/fixture files are freshly fingerprinted. Prior broad
  suites are explicitly reused, not described as fresh. The real sibling's358
  dirty file states and HEAD are preserved.

Production ELF SHA-256:
`ede5a4479213d08e646c72a389d025fb32018c78dca646cb27acd886d36c2b32`.
The constructor's original slot SHA-256 is
`47fafa7c95d0e3264b2b4bc7fb7c4338c5a19c774e7eb7267ff5924143290ac8`.

## Evidence and replay

Private evidence is in
`conker/build/game-next-function-1519d030-n328-private/`.
The pre-install bank `private-qualification-v54.zip` was independently read
back across941 members; SHA-256 `e53e536d33e8bc24c4e79dc35f2c18e1191f7afd20de78a4d98a64d325112242`.
The frozen baseline, compiler-context-v48 and sealed task files remain pinned.

```sh
python3 -B -m unittest tools.tests.test_game_owner_attachment_effect_1519d030_match -v
```

The focused harness requires a fresh owned replay directory beneath that
evidence bank (`CBFD_OWNER_ATTACHMENT_EFFECT_1519D030_OUT`) and the original
prepared inputs. Full private Make/reference-link receipts are fingerprinted
and explicitly reused by its complete image predictor. It recompiles the
complete owner and reruns both padders, rebases, guard controls, guest, native
and SDK roles. Production Make and recount are separately fresh receipts.
Failed scheduling/header/type probes remain private and earn no credit.

## Continue

- [x] Recover132-word constructor and qualify the actual96/28/64-byte layouts.
- [x] Repair the existing callback's lookup/link and SDK copy declarations.
- [x] Qualify both owner routes, callers, SDK/guest/native controls and whole image.
- [x] Rebuild production, recount it, and validate both tools namespaces.
- [ ] Recover adjacent `func_1519D240` in the same owner; retain the N324 deferral.

The bounded final27/interior-label and layout audit is closed in
[Note2970](2970-game-interior-label-inventory-and-retail-layout-reconciliation-20261210.md).
It contributes no new function denominator. The current `64CBFDOGL` directory
contains only `.codex` and `recomp_scene`, without a host source checkout;
this retail-source change has no applicable local host build to update.
Release artifacts, saves and original assembly are untouched. Guest/native
qualification is separate from hardware FCSR and gameplay acceptance.
Graphify retains all prior IDs and qualifications during its scoped AST update;
its ordinary CLI update remains fail-closed when it proposes a corpus shrink.
Tools are committed before the consumer pin/source/documentation checkpoint.
