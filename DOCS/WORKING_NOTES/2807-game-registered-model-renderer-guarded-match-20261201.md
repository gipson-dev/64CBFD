# Note 2807: Registered model renderer guarded match

Accepted2026-12-01. `func_15157420` in
`conker/src/game/generated_183640.c` matches its complete **272-word slot**
and original **136-byte frame**. Semantic SDK C emits **169 words directly**;
**103 relocation-aware expected-word guards** normalize proved temporary
register roles and independent scheduling. No inserted or omitted words.
All24 relocation sites, including16 HI16/LO16 sites, are preserved.

Production: **4,782/5,525 (86.55%) total**, Game **4,109/4,852 (84.69%)**,
Init492/492 and Debugger181/181. Zero address drift,743 different and
**191 more** to the90% threshold of4,973/5,525. Converted rows stay unchanged.

## Registered interface and recovered drawing behavior

Original VA15157420..15157860, prepared1848D0..184D10, SHA-256
`d8cbf4bd9ceaf7dd283957820c09b3aaa36d9068913240b4d212fdece0bcb6d5`.
No direct Game JAL references exist. Complete aligned-pointer census finds
exactly three +8 draw slots in52-byte D_8008B4A8 descriptors:

| Resource type | Prepared offset | Callback VA |
| --- | --- | --- |
| 54 | 230A68 | 8008BFA8 |
| 76 | 230EE0 | 8008C420 |
| 91 | 2311EC | 8008C72C |

The original109-word constructor15157010 selects these same three types and
allocates the0x120-byte owner. The registered ABI is
`Gfx *func_15157420(Gfx *, ModelResource15157420 *, s16)`; the original348-word
dispatcher passes/consumes that cursor and signed-halfword view. Both dispatcher
windows execute against both original and C streams for all three registrations.
The pre/post callback indices are signed bytes with -1 as the sentinel.

The pre-callback receives cursor, owner, view, sync-byte output and accepted-byte
output. Its returned cursor survives rejection. The linked visibility record
is tested only when flag8 is enabled. After the render-state helper, two14-word
color calls expose eight signed-halfword locals. The retail caller sign-extends
each mode byte; both original helpers consume only its low byte via LBU at
SP+37. This measured guest ABI is documented by the local word declarations.
Primitive/environment state helpers reload their outputs after intervening
providers, then material, texture and optional lighting setup run in order.

Actual SDK macros emit pipe sync, fog color, attachment page segment3, vertex
segment1 and the appropriate translucent/opaque segment8 display list. The
display-list loop reloads both the source list pointer and count each iteration;
it preserves writes before source reads for output/table aliases. The post
callback receives the final cursor and sync output. The returned pointer is
preserved. No opaque command-word implementation replaces these SDK operations.

## Proof and execution evidence

- **435 acyclic branch paths** agree on predicates, ordered public reads/writes,
  calls, returned cursor, escaped pointer addresses and saved GPR/FPR/link state.
  The display-list loop is proved separately with arbitrary counter, byte offset
  and cursor for both backedge outcomes. Its live-state invariant and increment
  preserve repeated accesses even when public writes alias the list/count.
  The byte count bounds iterations by255. Every public read is an independent
  symbolic value, avoiding a public-disjointness assumption. Every later helper
  may observe/rewrite all previously escaped outputs. Seven controls fail,
  including reordered texture reads that would leave their OR result unchanged.
- **2,176 guest executions** cover1,088 cases, both callbacks and rejection,
  visibility gates, all256 alpha values, zero/one/255 list counts, high incoming
  view bits, late owner/page/texture changes and initialized escaped snapshots.
  **64 connected executions** run the complete original86/120-word color helpers
  and their actual jump tables. Both dispatcher windows cover **24 caller cases**;
  three additional output/list-table alias cases pass. Four instruction controls
  fail. Callback, graphics and lighting internals remain bounded providers.
- **3,264 executions of the actual C** pass SDK32 GCC O0/O2/O3 with UBSan,
  strict aliasing and no inlining. All owner, attachment, graphics output,
  texture-table, display-list-table, visibility and page bytes are checked,
  including initialized escaped-output snapshots. Each expected row is checked
  against original ISA. Seven C controls fail. Native views are0..3; the native
  freestanding entrypoint explicitly aligns the x86 stack. Fixture public objects
  are asserted disjoint from guest private stack storage. Guest aliases and the
  arbitrary-register ISA proof have their separate scopes.
- Both complete padders equal independent original-assembly substitution every
  byte and reject stale expected words. All25 raw/padded neighbors, bindings,
  pools and historical guard rows stay unchanged. The actual three-stage Make
  route explains all38 source timestamps. Sixteen GNU links across four
  placements qualify all24 sites, including HI/LO carry boundaries.
- The entire actual production ELF equals independently linked original assembly
  and predicted C with **zero exclusions or growth**. Its **890-byte delta** is
  **858 target-code bytes plus32 fully derived symbol/string bytes**. The target
  symbol changes12 to1,088 bytes; four symbol positions move. Every other named
  definition, loaded byte, address and extent is preserved. All189,088 protected
  GameData bytes and720 owners remain exact.
  A separate direct slot audit confirms all26 current generated_183640 functions
  equal retail, including their complete layout extents.
- An independent exhaustive FPR-destination audit confirms no F20..F31 or FCSR
  writes in any of the272 raw/padded/original/live words. Its immutable supplemental
  checker/report is required by production and continuation audits and rejects
  an added MTC1 to F20. Both isolated tools roots pass pre-install and installed
  suites with seven/five identical reports, selected-root code/data fingerprints
  and zero exclusions. Shared tools-check passes. Unchanged neighbor receipts
  are reused by fingerprint, not represented as fresh broad suites.

ELF SHA-256: `9b34d84ee53a34e766e25d6364ac8beef3994d74397edcb4488a9c3634e29a1a`.
Selected source SHA-256: `04c38c5d6441974e5b1ef0ecef01304918dada973c5ff1a7c56b1b02db89c4f2`.
Padded owner SHA-256: `1298c6f97c6da7b132c65331e27517fc7a898a871c17fb0788ea4f63e233fcaa`.

Evidence: `conker/build/game-registered-model-renderer-15157420-n157-private/`.
Replay prefix: `game_registered_model_renderer_15157420`. Tools commit before
consumer. Graph refresh retains all prior IDs; fresh committed replays and six
drift controls close the continuation bank. No Claude call was needed. The real
dirty tools sibling and all previous banks remain preserved. The host archive
was inspected read-only; no host edits/builds/launches, Release frozen. Retail
matching does not prove host/gameplay acceptance.

The proof scope is ordinary valid objects, helper o32 ABI and nontrapping
execution; asynchronous/MMIO/fault-prefix behavior remains unqualified.
Root README stays aggregate-only. Next qualify the117-word func_151596BC in
generated_185560, including its width/sign, wrapped byte updates and actual
owner route. Parked candidates remain uncredited and the90% goal stays active.
