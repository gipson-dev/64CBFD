# State tile-size command guarded byte match - 2026-11-28

`func_150F5A54` in `conker/src/game/generated_1228D0.c` replaces its zero-return
placeholder with the complete first tile-size command callback. VA
`0x150F5A54..0x150F5C08`, ROM `0x122F04..0x1230B8`: **109 words /436 bytes**,
**24-byte frame**, no retail alignment words. The unchanged retail compiler
profile emits the complete 109-word semantic routine. **54 same-index words**
match directly; **55 expected-word guards** normalize the counter initialization
schedule and closed GPR allocation roles. No frame word, FP operator/operand
order, instruction count or relocation changes. Nothing is inserted or omitted.
This is a guarded match; raw compiler output is not byte-exact.

Actual production recount: **4,732 /5,528 (85.60%) total**, **4,059 /4,855
(83.60%) Game**, Init **492/492**, Debugger **181/181**, zero address drift and
**796 different**. One new match; conversion rows and denominators are unchanged.
**244 more** reach 90% at **4,976 /5,528**. Tools `2750903179e6318e2ed01ee1971352089da3fddb` was committed before
installation; previous consumer `0759c0d563c94c39ac8fa265c5e992661805b592`.

## Recovered behavior, caller and state domain

The 27-entry `D_800841C0` table holds the callback at index **21**, pointer
VA `0x80084214`, ROM `0x228CD4`. Its complete 108 bytes are exact in the current
image. A complete aligned ROM-word census finds this entry and no direct entry
J/JAL; this does not exclude other indirect routes.

The callback reads actor+0x2D0 first and returns zero when absent. Otherwise it
loads the record's state at +0x38 and the first display-list pointer through its
+0x24 container. State 0 enters state 1 when the unsigned actor type at +0x84
is 5; other types select fixed coordinate 2. State 1 selects factor 1 and state
2 factor 0. Type 5 overrides that factor using source+8: below 69 selects 1,
above 84 selects 0 and writes state 2, and the interval uses
`1 - ((value - 69) / 15)` in the original binary32 operation order.

The routine scans eight-byte SDK `Gfx` records for the first signed opcode
**-14 /0xF2**, `G_SETTILESIZE`. It writes only that command's `words.w0` to
`0xF2002000 | (coordinate & 0xFFF)`, where coordinate is fixed 2 or the truncated
binary32 result `58 * factor + 44`. Every second word and other command byte
is preserved. No list/container null gate, sentinel cap or fallback is added.

Original `func_15030468` is pinned across all **419 words**. Its original
**17-word** table/argument/return window, `0x15030578..0x150305BC`, passes
A0=S1 record and A1=S3 actor, then consumes V0 into S2 to select cleanup. The
new callback uses `s32 (u8 *, u8 *)`, consistent with that machine interface
and the existing callback family; historical C spelling is unproven. The
current parent remains a placeholder. Only the pinned window executes in
qualification; no full-parent restoration or additional matching credit is claimed.

The complete existing **152-word** constructor `func_15030AF4` is byte-exact.
It allocates **92 bytes** and zeroes record+0x38 at `0x15030C30`. This is direct
initialization evidence, not proof of a global state invariant. The callback
itself writes only states 1 and 2. Retail leaves its factor uninitialized for
other states when the type does not override it; the source documents and
retains that behavior. Native tests cover states 0/1/2 and finite floats. Guest
tests include invalid states with a defined initial private spill; the symbolic
machine proof quantifies that private initial value. Portable C behavior on
invalid states is not claimed.

## Frame provenance and qualification

Reordering existing used locals moves factor to the fifth slot and recovers
the frame without padding locals, fixed-register bindings, volatile or production
flag changes. The fingerprint-locked owned compiler observer measures frontend
M32 to optimizer M20, rounded to frame 24 with no saved/outgoing area. The first
form measured M12/frame 16. Normal/traced code, bindings and pools agree; two
effective observer controls fire and all owned compiler processes exit zero.
The final explanatory-comment refinement leaves all 24 raw functions and pools
unchanged. Earlier counter placement, register hints, narrow count types and
logical word-opcode extraction are retained rejected experiments.

- **Native SDK32:** 769 cases at each O0/O2/O3; separately compiled source and
  harness, LTO type checks, strict aliasing, trapping UBSan and all four SSE
  rounding modes. Real typed 92-byte record and 812-byte actor subobjects have
  asserted offsets. Every case compares all **1,184 native public bytes**, without
  hashing. Opcode bytes initialize in object order; final `words.w0` is checked
  numerically in host order and all other bytes literally. Expected states and
  words are generated freshly and checked against original guest execution.
  This is endian-aware native C qualification, not literal cross-endian memory
  or active host-port acceptance. Ten compiled behavior controls fail with the
  expected exit 42. Two separate controls fail specifically through LTO type
  mismatch for a floating second argument or floating return type.
- **Guest:** 663 cases across original, normalized and raw streams: **1,989
  executions**. All **104 CFG-reachable words** execute. Original/normalized
  complete states are literally equal; raw complete memory/access traces,
  FPRs/FCSR/CC/HI/LO and preserved ABI state agree. **138 access-fault triples**,
  **10 required-storage fault triples**, including a missing sentinel, and
  **12 sparse executions** preserve ordering and partial effects. Native
  partial aliases and nonfinite conversions are excluded; guest-only cases
  retain that coverage. Raw literal scratch-GPR/fault-EPC parity is not claimed.
- **Closed proof:** 82 terminal structural cases and 40 inductive loop cases
  across two stack phases compare arbitrary public reads/alias histories,
  ordered public/private memory and identical FP operators/operands. Terminal
  FPRs, FCSR/condition, HI/LO and preserved GPRs agree. The scan transition
  universally quantifies its index and next byte; independent dead-GPR poisons
  prove there is no hidden loop invariant. This establishes arbitrary-length
  scan correspondence within the ABI scope of an unexposed private frame
  disjoint from public object views. Six effective controls reject wrong
  coordinate scale, state offset, frame, count, division order or delay update.
  Five retained unreachable original indices are 7, 52, 62, 84 and 86; every
  normalized word, including these, equals retail. Proof SHA256 `371d4c7663b65f40e6966501733f500460731446e98f6576d00c7176567be299`.
- **Original caller window:** 133 fixtures, three child streams and **399
  connected executions** visit all 17 window words. Three nonzero return poisons
  select the original cleanup route; callback index zero skips invocation.
  Cleanup remains an opaque service. This proves the observed two-pointer and
  consumed-return boundary without claiming the entire parent executes.
- **Owner, Make and rebases:** both complete padders and the actual three-command
  recipe equal an independent original-target GNU-assembly whole-owner reference.
  All 23 neighboring raw/padded functions and pools are unchanged. The GNU-only
  three zero tail words are outside the 109-word retail slot. **16 actual GNU
  links** test four entry addresses; this leaf has zero external bindings, so
  no HI16/LO16 seam claim is made. Both padders reject a stale word and a newly
  injected relocation at a guarded empty-relocation site. Injection preserves
  all original neighbor bindings. Exactly 55 rows append to unchanged CSV history.
- **Strict image:** independent original-assembly reference, private prediction
  and actual production ELF are literally equal: **316 changed bytes**, **314
  target-code bytes**, two target symbol-size bytes, **zero exclusions**. Target
  size changes 12 to 436 at its fixed address. All other named definitions,
  addresses, extents, string-name multiplicities and the constructor owner remain
  fixed. **720 protected data owners /189,088 bytes** are exact. Padded owner
  SHA256 `902e3760a71666cfb5214acbc23d0330faf98f7e4a8948dc984bd5c9c9718d5c`;
  ELF SHA256 `0856260936e0db840b0a6e3441aaa077244a94b9332ed4182e4f42ae9f93d33e`.
- Five packaged tests pass in primary and closed-twin tools before and after
  installation: **20 fresh tests**, with **2,565 frozen dependencies and 14
  independent task files**. Selected-root imports, tool data and report rows
  agree. Shared `make tools-check` passes. Unchanged neighbor evidence is reused
  through exact identity, not described as fresh tests.

The production owner retains ten existing CFE Warning 712 diagnostics in
neighboring wrappers; this callback adds none. GCC's native O2 test compiler
diagnosed the retained uninitialized factor outside the tested state domain.
Its original diagnostic is archived, and only native fixture compilation uses
`-Wno-maybe-uninitialized`; production flags remain unchanged. Existing Make
recipe warnings remain. Zero Claude calls or subagents: local evidence settled
the target, with Codex as sole writer. No push.

## Documentation, graph and continuation

Only two aggregate README matching rows change. Five concise indexes link here.
The retaining scoped Graphify refresh covers this C owner and thirteen Python
modules, preserving all **81,104** old IDs and qualification metadata. It is not
full-corpus extraction. Actual hook termination, atomic graph publication and
immutable accepted-bank receipts are under
`conker/build/game-state-command-update-150f5a54-private/`.

Read-only host applicability samples
`64CBFDOGL/recomp_scene/intro_effect_dispatch_out/func_150F5A54.c`: only initialized
locals and a null statement. Active host build selection remains unverified;
the sample is not an active implementation claim. No host edits/builds/launches;
Release stays frozen. The real dirty `64CBFD Tools` sibling is preserved.

The 90% goal remains active. The next read-only target is pinned in
`next-read-only-target.json` from the sealed N99 bank and receives no credit.
Keep `func_1514EECC` parked and preserve the `func_150AE280`/`func_150A6760`
mixed-boundary handoffs. Each next candidate still needs its own complete gates.
