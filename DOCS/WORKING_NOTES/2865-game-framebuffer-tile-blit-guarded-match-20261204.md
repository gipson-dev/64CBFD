# Framebuffer tile blit: guarded C match

Date: 2026-12-04. Target: `func_151D5E90`, owner `generated_203340`.
Retail span: `151D5E90..151D61B0`, ROM `203340`, 800 bytes/200 words.

The zero-return placeholder is replaced by the original RGBA5551 tiled
framebuffer renderer. Complete semantic SDK C emits 200 words and the original
152-byte frame under the existing O2/g3/mips2/o32 profile. Exactly two adjacent
stack stores differ in order. Two expected-word guards recover all retail words;
there are no inserted or omitted words. Raw C itself is **198/200 words exact**.

## Recovered behavior and interface

`Gfx *func_151D5E90(Gfx *commands, u32 texture_address, u32 unused0, u32 unused1)`
emits five setup commands, then eleven commands per clipped 128-column/16-row
tile, followed by a final mode restore. It returns the advanced display-list
cursor. The texture is a 32-bit encoded address, never read by the CPU. Both
legacy argument words are homed by the retail body but otherwise unused.

Width and height keep their existing signed global declarations and are locally
snapshotted as unsigned words. The row and column spans shrink at clipped edges;
columns reset to 128 for each band. SDK macros preserve load/render tile fields,
absolute texture coordinates, rectangle masks, pass-through blending, all legacy
blend-mask bits, dithering and perspective restoration. Native tests vary both
unused words independently and check every backed output command and canary.

The old integer-return declaration in `game_45B80.c` and its two integer-cast
calls are repaired to the same typed interface. This changes no machine code:
all **16** raw functions and relocation bindings, pools, allocatable sections and
the entire padded caller object remain identical to the frozen baseline.

## The two guarded words

Raw word 81 stores height at `SP+0x8C`; raw word 82 stores the row span at
`SP+0x84`. Retail uses the opposite order. The guards at offsets `0x144/0x148`
check those exact instruction preimages and their empty relocation sets before
swapping them. Neither store writes a GPR or HI/LO; the destinations are eight
bytes apart modulo 32 bits and cannot overlap for an aligned stack pointer.
There is no intervening instruction or control-flow entry into either store.
The swap therefore preserves full terminal state with backed ABI stack memory.
Raw access order or fault order is not claimed. Original and padded streams
remain literally identical, including their separately tested fault prefixes.

Both complete owner padders agree with an independent substitution of the
original GNU-assembled routine. All four neighboring functions, pools and
allocatable metadata stay fixed. The inherited guard ledger is preserved
byte-for-byte as a prefix, with only these two records appended.

## Fresh qualification

- Guest: 944 cases/3,776 executions across original, raw and both padded
  streams; all 200 instructions reached. Full RAM, frame, argument homes and
  returned cursor checked, including command output aliasing global dimensions,
  incoming parameter homes and spill slots. Original/both padded streams pass
  450 literal access-prefix triples and 12 backing-fault executions.
- Native32: 13,056 calls per profile at O0/O2/O3 and cross-file LTO, 52,224 total.
  Separate target and driver translation units check direct and function-pointer
  calls, all 512 backed Gfx records, 17 SDK pins, two bad-layout controls and six
  semantic controls. The actual repaired declaration compiles under IDO and GCC;
  both reject wrong-arity and wrong-return controls, four effective rejections.
- Original callers: `func_150198FC` uses a complete 175-word body;
  `func_151D6778` uses its complete 126-word slot with 125 executable words and
  one retained alignment word. All 300 executable caller instructions are
  reached across 868 cases/3,472 actual plus 3,472 independent-callee reference
  executions. There are 1,560 target entries at `15019AA8/15019AF8/151D6910`.
  Full nested frames, parameter homes, 14 bounded services with side effects and
  caller-saved clobbers, and returned-cursor consumption qualify. Five controls
  detect wrong return cursors in both callers and altered delay arguments at
  all three call sites.
- Boundaries: all 200 source-word mutations fail the strict body check. Across
  both padders, 396 changes remain visible and four guarded preimages reject.
  All four binding mutations yield eight visible results; four injected guard
  bindings reject. Twenty GNU links/80 rebased executions cover carry lows
  `0000/7ff8/8000/fff8`. Six strict-image corruption controls reject.
- Actual Make: 12 private recipe stages/four compilations, covering both owners
  before and after. Production uses exactly two unchanged owner recipes; all
  712 production objects and pinned inputs are audited, with the caller object
  required to remain identical. Existing malformed/CRLF `structs.h` warnings and
  unrelated caller warnings are preserved; comparisons normalize only the exact
  generated source filename. The shared header is not edited or suppressed.
- Strict image: 627 changed bytes, consisting of 625 code bytes and two bytes
  changing the target's recorded extent from 12 to 800. All 5,948 other named
  functions and 189,088 protected bytes across 720 owners remain fixed. Zero
  exclusions or metadata permutations. Independent original substitution,
  candidate, predicted image and actual production ELF agree exactly.

Full-return guest cases use tile boundaries through width 257/height 33; native
cases extend widths through 513. Huge width families are exercised only with
height zero. Oversized or wrapping loop configurations are not executed to
completion. Native globals and output are backed and disjoint; aliases and
faults are guest-only evidence. Caller services are bounded models. Full native
parents, hardware graphics behavior and gameplay acceptance are not claimed.

## Custody and progress

The first sealed replay caught a missing compiler-profile tuple in the wrapper;
failed logs and the original seal are retained in `replay-profile-repair-before`.
The correction supplies the same unchanged O2/g3 tuple. No production source or
guard proposal changed. The caller harness caches hash-checked immutable caller
tuples and hoists its span limit, removing repeated fixture I/O while retaining
all checks and effective controls.

Fresh pre-install, installed and committed phases run in primary and isolated
sibling tools namespaces. `tools-check`, six committed-drift controls, immutable
banks, a scoped two-owner AST refresh retaining all prior IDs, tools-first local
commits and a final custody audit accompany acceptance. Claude calls: zero.

Accepted total: **4,840 / 5,525 (87.60%)**, Game **4,167 / 4,852 (85.88%)**, zero
address drift, 685 still different. Init 492/492 and Debugger 181/181 remain exact.
The 90% goal requires 4,973 matches: **133 more**. It remains active.

The root README receives two aggregate-row updates only. The real dirty tools
sibling is preserved. The supplied host-port path lacks its source checkout;
no host edit, build or launch is performed and Release stays frozen. No push.
Continue ordinary Game work, preserving parked/shared/handwritten exclusions.

Baseline consumer: `f523aba4a8f0bca4d070236225eb5b359618e19d`.
Baseline tools: `db0d008d3dff67c67ad7050a05175ef38c55058c`.
Selected source SHA-256: `22b4a0bade196fd8a68bbcd89ec99efc62dc657a4d9e4f3669258ebc17354f46`.
