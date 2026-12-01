# Note 2805: Tapered triangle renderer guarded match

Accepted 2026-12-01. `func_151564F8` in
`conker/src/game/generated_183640.c` matches its complete **256-word slot**
and original **152-byte frame**. Its semantic C emits **148 words directly**;
**108 expected-word guards** normalize proved temporary-register roles,
two unescaped FP spill locations and independent scheduling. No words are
inserted or omitted. All 12 relocation sites remain unchanged.

Production: **4,780/5,525 (86.52%) total**, Game **4,107/4,852 (84.65%)**,
Init 492/492 and Debugger 181/181. Zero address drift, 745 different;
**193 more** reach the 90% threshold of 4,973/5,525. Converted rows stay
unchanged. The wider Game matching goal remains active.

## Registered interface and recovered geometry

Original: `conker/asm/183640.s`, VA 151564F8..151568F8,
prepared offsets 1839A8..183DA8. There are no direct Game JAL references.
The complete prepared aligned-pointer census finds exactly two registrations:

| Resource type | Prepared offset | Guest callback slot |
| --- | --- | --- |
| 44 | 230860 | 8008BDA0 |
| 83 | 23104C | 8008C58C |

Each is the +8 draw callback in a 52-byte D_8008B4A8 descriptor. The original
constructor func_15156190 selects those same resource types. The original
348-word list dispatcher func_151674F8 remains exact; its two draw windows
pass output, node and a signed-halfword view, and consume the returned cursor.
The recovered signature is
`Gfx *func_151564F8(Gfx *, TaperedTriangleOwner151564F8 *, s16)`.
The view word is saved and reloaded with LH. S0/S1 retain owner/output lifetimes.
This is the registered guest ABI; no broad callback-header rewrite is bundled.

The owner view recovers start/end positions, flags, a packed material halfword,
width, alpha, three template vertices at +58 and four cached pointers at +88.
The original cache helper receives 48 bytes, a cursor output and a fresh-byte
output. On a new allocation both 48-byte halves receive the vertex template;
the current half follows the original frame-page selection.

Before its graphics helpers, the routine snapshots the camera pointer and
both material bytes, then derives render flags from owner bits 2/4. Alpha is
read after the first state helper. Texture words are read after the material
helper, in the original order. Position and width reads occur after the final
helper. A previously escaped cursor output can be rewritten by a later provider,
so the final vertex work reloads it. Provider mutation cases exercise each rule.

The renderer forms start-minus-end and start-minus-camera vectors, computes
their cross product and squared magnitude, and normalizes it by width. The
zero-magnitude branch supplies positive-zero offsets. Vertex 0 receives the
end position; vertices 1/2 receive start plus/minus the normalized offset.
Truncation and halfword narrowing retain the original order. UV/colour/template
bytes remain intact. Actual SDK `gSPVertex` and `gSP1Triangle` macros emit the
three-vertex command and triangle (0,1,2); there is no opaque command-word body.

## Proof and execution evidence

All **16 branch paths** are checked symbolically: fresh/no-copy, four render
flag combinations and zero/nonzero normalization. Arbitrary initial registers,
private bytes and independent values for every ordered public read are used.
The latter overapproximates memory behavior without assuming different public
addresses are disjoint. Both streams agree on branch predicates, ordered
public reads/writes, calls, return values and exact escaped output addresses.
Every provider observes and may rewrite all previously escaped cursor/fresh/
sync objects. Unescaped spill reuse is allowed. Ordered FP operations and
operand expressions agree, including sqrt, divide, compare and truncation.

Six controls reject a changed escaped address, coordinate, square root,
vertex field, private spill home and reordered texture reads. A separate
exhaustive FPR-destination audit covers all 256 raw, padded, original and
production words: only F0/F2/.../F18 are written, F20..F31 remain unchanged,
and there are no FCSR-control writes. Its additional control rejects an
otherwise unobserved MTC1 write to F20. This supplemental receipt/checker is
independently banked and required by production and final continuation audits.

The symbolic scope is ordinary valid object storage and the helper ABI with
nontrapping FP. It preserves the common FP operation stream for arbitrary
incoming FP bits/state; no asynchronous, MMIO or fault/trap-prefix claim is
made. Native numerical checks use finite RNE cases with defined s32 casts and
valid output storage. These scopes are distinct from gameplay acceptance.

- **3,136 guest executions** cover 1,568 cases with an independent geometry
  and state model: four views, packed-byte coverage, upper incoming view bits,
  both cache halves, zero/collinear/underflow geometry, widths, narrowing and
  provider changes. All public bytes, calls, return cursors and access order
  agree. Four semantic instruction controls fail.
- **80 connected executions** run the complete original 52-word cache and
  11-word memcpy loop. Both original dispatcher windows run over **16 caller
  cases** covering registrations 44/83. Four additional guest alias cases
  cover vertex/output and owner overlaps. Graphics helpers and the allocator
  remain bounded providers; full helper internals/gameplay are not claimed.
- **4,704 actual-C native SDK32 executions** run O0/O2/O3 with UBSan, strict
  aliasing and no inline substitution. Full owner, vertex buffers, commands,
  camera positions/untouched camera bytes, texture bytes and view pointer are
  checked, including initialized escaped-object snapshots. Every expected row
  is revalidated with original ISA. Ten source controls fail: cross product,
  width, zero case, material byte, vertex count, winding, signed alpha, cached
  cursor and late camera/material reads.
- All **25 raw/padded neighbors**, bindings and pools remain unchanged,
  including Notes 2802..2804. Both complete padders equal independent original
  assembly substitution every byte and reject stale expected words. The old
  guard prefix stays identical; only these 108 rows are appended.
- The actual three-stage Make recipe matches every compact byte, including
  38 validated source timestamps. **16 GNU links** across four placements
  agree for original assembly, normalized C and both padders. All 12 sites,
  including four HI16/LO16 sites and carries, remain correct.
- The complete production ELF equals independently linked original assembly
  and predicted C with **zero exclusions or growth**. Exactly **761 bytes**
  change: **759 target-code bytes and two symbol-size bytes**. Target size
  changes from 12 to 1,024 bytes. All other definitions, loaded bytes, addresses
  and extents are preserved; symbol order is unchanged. All **189,088 GameData
  bytes and 720 data owners** remain exact, including both registrations.
- Both isolated tools roots pass two pre-install and two installed tests each,
  with seven/five equal reports and no exclusions. Observed code/data reads are
  pinned to their selected roots. Shared tools-check passes. Unchanged neighbor
  receipts are reused by fingerprint, not described as fresh broad suites.

ELF SHA-256: `613e0a9b521ea29a8d259e411305f1b3b2f52388d78e31a8d4e76923f8b36bd9`.
Selected source SHA-256: `7afd2df3a4fdfe5cfba9605970824131bc4e89fa1fc1bcdebfad836b77c9c71e`.
Padded owner SHA-256: `343746514db917f5df89b38f21c74603298fe9f21b2c7aed797f34dadbca51e0`.

Evidence bank:
`conker/build/game-tapered-triangle-renderer-151564f8-n155-private/`.
Public replay prefix: `game_tapered_triangle_renderer_151564f8`. Tools commit
before consumer. Graphify retains all prior IDs and audits all 26 current C
definitions; actual hook completion is observed before the final bank. Fresh
committed replays, six drift controls and the continuation audit close the work.

One optional Claude packet-only request, with tools/customizations disabled,
timed out without an answer; attempted 1, completed 0, no retry or advice used.
Codex remained the single writer and independently supplied all acceptance
evidence. The real dirty tools sibling is preserved. The sibling host's named
archive reference was inspected read-only; no host edits/builds/launches,
Release frozen, and no host/gameplay acceptance is transferred.

Root README gets aggregate rows only. Next qualify the 126-word resource
constructor func_15156190, including its callers and return ABI. Parked private
candidates stay uncredited and the 90% goal stays active.
