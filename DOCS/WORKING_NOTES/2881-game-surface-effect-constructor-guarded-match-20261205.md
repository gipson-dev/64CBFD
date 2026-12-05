# Game surface-effect constructor guarded match - 2026-12-05

`func_151BE850` is recovered from its generic zero-return placeholder as a
complete surface-effect constructor in `conker/src/game/generated_1E73B0.c`.
Its final **180 retail words /720 bytes and 14 relocation bindings** match
exactly, with the original **200-byte frame**. VA `151BE850..151BEB20`,
prepared ROM `1EBD00..1EBFD0`.

This is a **guarded match**. The complete semantic C emits 181 words with
47 same-index retail words. A checked scheduling/register recipe preserves
every nonempty operation, immediate, memory offset and binding, and removes
one redundant no-op. The ledger adds **134 guarded rows: 133 replacements
and one omission**. No real operation is invented or discarded; there are
no insertions. This is not a claim of raw compiler byte identity.

The production recount advances to **4,856 /5,525 (87.89%)** total,
Game **4,183 /4,852 (86.21%)**. Init 492/492 and Debugger 181/181 remain
exact. There is zero address drift and 669 different functions; **117 more**
matches are needed for the 4,973-function 90% threshold. The wider goal
remains active. Only this constructor receives additional matching credit.

## Behavior and interface

The routine first selects context zero through `func_1510F800`, then
truncates the live position's X/Z coordinates and queries `func_1510FD20`.
Both calls precede the invalid-mode return: modes 3..255 return NULL after
the query. For valid modes, state flag bit 4 or mode 2 selects the resource
constructor. Other cases submit the nine-argument actor-hit fallback
`func_151BEEE0` recovered in Note 2879.

The resource path snapshots three effect-kind bytes and the original
position, scales the angle, and asks `func_151436B4` for a 39-unit offset.
It then rereads the live position after that callback. The launch position
is `(x + dx, (y + dy) - 40, z + dz)`. The descriptor contains resource 162,
lifetime 300, flags `0x620405`/`0x40200`, the mode-selected kind, scene-7
kind override, color/size fields, the original position snapshot and the
queried surface pointer. It submits the complete 88-byte descriptor with
arguments `(0,1.0f,3,255,24,255,1)`.

The descriptor belongs to a **108-byte construction object**, beginning
20 bytes into that object. The successful allocation receives the first
**24 construction bytes** at offset `0x120`. Those bytes include the
descriptor's first four bytes. This overlap is intentional: a factory
mutation to the descriptor header must appear in the copied payload.
The single containing C object keeps that full copy within its extent.
The returned value remains the allocated pointer, including when the copy
helper returns a different value. Failed allocation skips the copy.

The typed interface is `void *(struct17 *,f32,u8,u8,u8,u8,u8)`. The first
pointer argument puts the float bit carrier in A1; it is not a first-F12
float interface. The final two supplied byte arguments are unused by the
callee and remain in its declaration. The fallback has its separate
first-F12 float interface and nine argument words.

The existing C caller `func_15013D38` in `conker/src/game_40490.c` receives
a corrected local pointer-result/f32-angle prototype and an actual f32
angle load. All **32 raw functions, pools, masks and the complete padded
caller object remain identical**. Its five existing scheduling guards
remain unchanged. The two other incoming edges are in `func_1502460C`
and `func_150265CC`. A census of 518,220 Game instructions found three
entry calls, no external interior edge and no aligned entry literal.

## Source recovery and guarded scheduling

The complete source screens recovered the original local homes: offset
vector at SP+68, three-byte kinds at SP+80, construction object at SP+84,
descriptor at SP+104, and queried-surface spill at SP+192. The descriptor's
signed `-1` byte restores retail's immediate choice.

The shared-result form preserves the original saved-S0 result lifetime.
Its first spelling duplicates an LWR through a branch-likely delay slot:
AT must remain live for the other path's mode comparison. A block-local
structure initializer recovers the normal branch and single LWR, leaving
one empty delay word. Independent statement-order and local-lifetime
screens retain 181 words. The selected signed-byte/block-initializer form
uses its ordinary retail O2/g3 profile; there is no volatile, inline
assembly, dummy operation, compiler-option change or new data pool.

The projection is a bijection over the selected source's nonempty
operations. It moves real setup into the empty delay slot, closes temporary
register choices and adjusts three branch displacements. Original call
order and interfaces remain fixed. Every replacement and relocation is
guarded against the actual compiler output. Both padders reject stale
word and binding controls. The complete old **7,040,546-byte ledger is
retained byte-for-byte as the new ledger's prefix**; no old row is retired.

All **56 raw and padded owner neighbors** remain fixed. Generic and
generated complete padded objects equal independent substitution of only
the original target into the frozen owner, including complete metadata.
The separate caller source/object is audited explicitly rather than
excluded from the neighbor check.

## Qualification and image evidence

- Guest: **1,232 cases /3,696 executions**, reaching all 180 retail words.
  Original/raw/normalized streams agree on the independent contract,
  packets, copied bytes, result, saved roles, public state and FP-operation
  sequence. Tests cover all 256 mode, flag, field and state bytes, query
  failure, allocation success/failure, callback-live fields, incoming-home
  mutation, arbitrary retained bytes and escaped construction-object
  mutation. Original and normalized streams additionally have identical
  complete RAM, registers and ordered accesses. The complete original
  eight-word context and eleven-word copy helpers are connected.
- Symbolic: **240 paths /720 executions** with arbitrary initial byte
  values, float words, live callback position/kind/scale bytes and full
  escaped 108-byte factory havoc. FP operations and their environment are
  uninterpreted transitions. Calls, packets, payload, memory, result,
  saved registers and FP-operation order agree. The stated symbolic domain
  uses disjoint valid position, globals, frame and output regions.
- Native SDK32: **8,896 executions** across O0/O2/O3/LTO, strict aliasing
  and trapping UBSan. Direct and volatile seven-argument callbacks cross
  a separate translation unit. Checks cover all 496 public fixture bytes,
  the 88-byte descriptor and 24-byte payload, masking only twelve retained
  descriptor bytes and three retained payload bytes. Eight semantic
  controls and an incompatible return declaration are rejected. Native
  float-to-int inputs remain finite and within the s32 domain.
- Caller: **400 cases /1,200 executions** of the complete 44-word C
  parent with the new leaf connected; every parent word is reached.
  Signed coordinate conversion, record bit set, byte narrowing, angle
  bits and the parent's independent return value 1 are verified.
  **64 cases /192 executions** connect the leaf through both other actual
  19-word call windows. All seven lanes and every window word are checked;
  full execution of those two large parents is not claimed.
- Literal boundaries: **383 access-cut pairs /320 sparse pairs** compare
  original and normalized complete states, including guest-only private
  descriptor/offset aliases. Raw interrupted access-order parity is not
  claimed. **16 actual GNU links** qualify all bindings at carry seams.
- Make/image: **20 actual private recipe stages /four compiler invocations**
  audit both complete owners before/after. The baseline link reproduces
  the frozen ELF. Independent original substitution, selected link and
  a strict frozen-image prediction are identical. Exactly 602 ELF bytes
  change, including 55 declared function-extent/symbol/string metadata
  bytes. All **5,948 other named functions** retain body, address and extent.
  All **189,088 protected bytes /720 data owners** remain exact.
- Production: the pinned plan executes **two** ordinary compiler commands.
  All **712 objects** are audited; only the main owner changes bytes.
  The caller object remains identical. The linked ELF equals the strict
  prediction with zero exclusions; six complete-image corruption controls
  are rejected. Conversion rows remain unchanged. The shared
  `make tools-check` reports its observed successful exit.

Seven replayable tests live under
`tools/tests/test_game_effect_constructor_151be850.py`, with pinned source,
caller, projection, fixtures and consumer/compiler inputs in the associated
manifest. Fresh pre-adoption and installed runs pass in both the embedded
tools tree and an isolated second namespace. The real dirty sibling
`64CBFD Tools` is preserved. Committed replay/closure receipts are banked
separately after the local tools-first and consumer-second commits.

One optional Claude packet-only advisory identified the branch-likely/AT
lifetime issue. Codex independently checked it and owns all source,
compilation, tests and edits. No reviewer-supplied patch or unverified
claimed plan file is used as evidence.

The concrete FP backend is a masked SSE binary32 correspondence model,
not R4300 trap, denormal or hardware-timing acceptance. The query, polar,
factory and fallback behavior remains bounded by typed opaque contracts
in this constructor suite. Retail byte matching does not establish host
gameplay acceptance. `64CBFDOGL` Release and all parked candidates remain
untouched; there are no host edits, builds or launches and no remote push.

## Custody and continuation

The private bank is
`conker/build/game-effect-constructor-151be850-n233-private/`.
It starts from consumer `fb8789cde1e3b089061ffee30c9bcd1fef281ec9` and
tools `1c85c95241cba2435a7d8795f0b9847db9a888ca`, with **7,314 pinned inputs
/7,242 copies**. The full prior graph is compressed independently and old
banks remain immutable.

Production ELF SHA-256:
`d676f18f05be2c118fa40a94233f949959b34ad018d963da0db6dd3893c912c5`.
Selected main source:
`e3e79267698ef2633558e04e97c6e69d84695d667594642fdd494e52aed49005`.
Selected caller source:
`734a3f7885a472d24942ee7678c9da24b8c90302b32155d6860232bd7b8b6785`.
Padded main owner:
`ee544e039216bcb4f3d3e1d6ba25e98ae8d66c85839f537227719a0c46dbab61`.

The Graphify update is a scoped AST reconciliation of the two changed
owners and eleven task Python files, retaining old IDs and existing
neighbor qualification metadata. It is not a full-corpus re-extraction.
The root README receives aggregate rows only; this document holds the
function narrative. Continue with a fresh remaining-Game census, retain
the 90% goal and qualify the next complete function before credit.
