# 2814 - Registered record display-list renderer match

Date: 2026-12-01. Target: `func_151582C8`, owner `generated_185560`.

Replaced the zero-return placeholder with the complete semantic renderer and
recovered its `Gfx *(Gfx *, RenderRecord151582C8 *, s16)` interface. All **177
instruction words / 708 bytes** now match retail, with a **112-byte frame** and
no alignment tail. The stock `-O2 -g3 -mips2 -o32` profile is unchanged.

Production recount is **4,789 / 5,525 (86.68%) total**, Game **4,116 / 4,852
(84.83%)**; Init 492/492 and Debugger 181/181 remain exact. Zero address drift,
736 still different, and **184 more matches** to 4,973/5,525 for 90%. Conversion
rows and the denominator are unchanged. The wider matching goal remains active.

The routine occupies VA `0x151582C8..0x1515858C`, prepared ROM
`0x185778..0x185A3C`. Original slot SHA-256:
`3c7aff30d2446ed86f359197a07f70cb37567859eae7ee5ba11df263c663c8d5`.

## Recovered behavior and interfaces

The signed matrix-callback byte at record+0x13 selects `D_8008AE0C` unless it
is -1. The callback receives the selected 64-byte matrix at record+0x58 and
the record. A zero result returns the incoming command cursor without drawing.
The actual table contains `func_1515858C`, `func_1518A914` and `func_15158920`.

The accepted path submits geometry flags, computes two four-channel colors,
applies environment/primitive colors, selects the combiner and render mode,
and optionally submits the lighting descriptor at record+0xD8. The recovered
names describe these measured fields; unidentified bytes retain offset names.
The eight color inputs are reloaded for the second helper. Helpers can retain
and rewrite all escaped color outputs and the shared sync byte. The buffer
selector is reloaded after providers before emitting the final commands.

The local color outputs occupy entry-SP offsets -6/-8/-10/-12 and
-14/-16/-18/-20. The shared sync byte is at entry-SP-21. A four-byte local gap
preserves these measured physical addresses; its original use is unknown.
The third argument is stored as an incoming o32 word and later read as its
signed low half for lighting. Color modes are passed as signed full words;
the original helpers consume their low bytes.

The final commands use the real SDK macros: `gSPMatrix` emits `DA380003`
with MODELVIEW|LOAD|NOPUSH, and `gSPDisplayList` emits a `DE000000` call.
The returned cursor advances by two packets after all helper output.

There are no direct JAL callers. The full aligned-pointer census finds two
registrations at prepared offsets 0x230A9C and 0x2310B4, descriptor columns
55 and 85 in the 52-byte table. Both original dispatcher windows (19 words
combined) were executed with the renderer, including signed view values and
provider mutations. No caller, shared header or table edits were required.

## Compiler differences and proof

The C compiler emits 177 words, the retail frame, saved-register lifetimes,
and exact escaped stack addresses. **136 words emit directly**. **41
relocation-aware expected-word guards** normalize caller-saved register
allocation and an independent constant-building schedule. No instructions
are inserted or omitted, and no arithmetic or control-flow replacement is
used. All 18 target relocation sites retain their original symbolic bindings.

An all-path symbolic proof covers seven distinct paths. Every ordered public
read is independent; calls can clobber all o32 volatile registers and observe
or rewrite every previously escaped stack object. Branch predicates, public
reads/writes, calls, arguments, return cursor, preserved registers and RA
lifetime agree. Seven effective negative controls cover escaped addresses,
color input, callback gating, view halfword, matrix buffer, command opcode,
and table read order. This is an ordinary valid-object proof; it does not
claim MMIO, asynchronous-observer or fault-prefix equivalence.

## Validation and preservation

- Guest checks: 512 cases / 2,048 executions across original, raw C and both
  padded streams; full public memory, exact escaped addresses, provider
  mutations and ordered public access traces agree. Four effective ISA
  controls were rejected. Additional checks connect both original color
  helpers (206 words, 64 cases) and both original dispatcher windows (24 cases).
- Actual SDK32 C: 457 ISA-checked cases at -O0/-O2/-O3, 1,371 executions,
  UBSan, strict aliasing and no inlining. All object, command, render-table
  and display-list-table bytes and initialized escaped observations agree.
  Six deliberately incorrect C variants fail. The native record view ends at
  0xFC; its field offsets agree with o32 despite the ABI's trailing alignment.
- Both complete padders produce exactly the same owner object as independent
  substitution of the original target assembly. All 36 raw/padded neighbors
  and padded pools are unchanged. Both stale expected-word controls fail.
- The new complete-owner preflight pins all 37 raw function bodies/extents,
  all relocations, and the retained 48-byte pool (44 literal bytes plus four
  alignment zeros). It verifies all 22 literal reference sites. All 15
  pool/code/binding corruption controls fail. No new floating constants exist
  in this renderer. Earlier gates/manifests and guard history are preserved.
- Actual six-stage Make passes. Every compact-owner byte is predicted,
  including all 40 source-record timestamp fields; no metadata exclusion.
  Sixteen real GNU links cover four independent placement groups and HI/LO
  carries. All 177 linked words agree with the original at each placement.
- Independent original-ASM and actual-C full links agree byte for byte.
  Exactly 564 baseline bytes change: 562 target-code bytes and two symbol-size
  bytes (12 to 708). No growth, symbol/string permutation or address drift.
  Every other loaded byte is preserved; protected Game data remains exact
  across 189,088 bytes / 720 owners, SHA-256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.
- Fresh preinstall suites pass in the primary and isolated tools copies:
  four tests and eight identical reports, with all observed imported code and
  data covered by frozen pins. The real dirty sibling checkout is untouched.
  Production rebuild, live recount and fresh installed suites gate adoption.
  Shared `tools-check` passes. Function details remain outside the root README.

The replay publisher's first run selected the preceding function's pool
manifest. The complete-owner gate correctly rejected that mismatch. The
publisher output was corrected before tools commit and both fresh suites
passed. No production source was installed on that failed replay.

Selected source SHA-256:
`429a6158f2a30e1ac3ecda1dac909f2dd7c2948a3a2e485aa143ca678e1739d8`.
Raw owner:
`a369dec46eade2fe450a438de8bef931113ba8054af2fcef28ee2ffd32addf6c`.
Padded owner:
`834e8676ac600f83bd5df4a1b523ac2baf9dcd008db0b6c114e25bb2e1189224`.
Strict predicted ELF:
`eb37735717f687b8f2736ed7f500ead714848a5fd46162a2cadce5e079ff0b1b`.

Evidence bank:
`conker/build/game-record-display-list-renderer-151582c8-n164-private/`.
Its baseline, qualified snapshot and qualified inputs stay immutable. Tools
commit precedes the consumer commit. Graph reconciliation audits every current
definition and retains all prior IDs; this is scoped AST work, not a full
corpus re-extraction. No host source/build/launch changes; Release stays frozen.
Claude calls: zero. Retail matching does not establish host gameplay parity.

Next: qualify `func_1515BBF0` in `generated_188F90`, preserving parked candidates
and all frozen banks. This completes the last C placeholder in
`generated_185560`; its six remaining GLOBAL_ASM functions are a separate queue.

Tools commit: `0127b26d743a4ce8abed7f4777ad6d0e2d6a5397`.
Installed replay: four fresh tests, five equal reports, zero exclusions.
