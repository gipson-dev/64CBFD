# Framebuffer texture strips: direct C match

Date: 2026-12-04. Target: `func_151D6418`, owner `generated_203340`.
Retail span: `151D6418..151D66F0`, ROM `2038C8`, 728 bytes/182 words.

The zero-return placeholder is replaced by the original RGBA5551 framebuffer
strip renderer. All 182 words, the 64-byte frame and all four relocations emit
directly from semantic SDK C under the existing default IDO profile. No word
guards, insertions, omissions, shared-header edits or compiler-profile changes
are added. The existing neighboring framebuffer-softening guards remain intact.

## Recovered interface and behavior

`Gfx *func_151D6418(Gfx *gfx, u32 texture_address, u32 crop, u32 alpha)` emits
five setup commands, then eleven commands per four-row strip, and returns the
advanced cursor. The complete original parent `func_151D6778` calls it at
`151D6804`, supplies zero crop in the delay slot, and consumes the returned cursor.
The argument is an encoded 32-bit texture address; the CPU does not dereference
it. Address addition, width-derived fields and strip increments preserve unsigned
32-bit wrapping. Primitive alpha uses the low byte. Existing signed dimension
globals are loaded in retail order and snapshotted as unsigned values locally.

SDK macros recover the `G_CC_MODULATEI_PRIM` combiner, all legacy blend-mask
bits, coverage-save mode, RGBA16 four-row block loading, texture rectangle and
pipe sync. Declaration order plus a named byte stride recovers the retail frame
and register allocation naturally. Named SDK coverage constants preserve the
literal retail mode word `00504340`.

## Qualification evidence

- Raw C and independently assembled original: all 182 words and four HI/LO
  bindings equal. Both complete padders and all four neighboring functions match
  the independent original substitution. Pools stay fixed. The compiler GPR
  `.reginfo` mask changes from `a307dffe` to `e3fffffe`, exactly its union with
  the original GNU target mask; remaining metadata is explicitly audited.
- Guest model: 6,104 cases/24,416 executions, 181 reachable words; unreachable
  break-7 word 124 is retained and checked literally. Full RAM/frame/cursor,
  257 access-prefix quadruples and 16 bounded backing faults qualify.
- Native32: 19,224 cases each at O0/O2/O3/LTO, 76,896 calls total; typed direct
  and function-pointer calls, 16 SDK pins, two bad-layout controls and six
  effective semantic controls. Native globals/output are disjoint and backed.
- Complete original parent: 126-word slot, 125 executable words plus one retained
  alignment word, 656 cases/2,624 executions and 672 target entries. Every caller
  instruction is reached; full parent/nested-frame RAM, return consumption and
  three bounded services with effects and caller-saved clobbers are modeled.
  Two controls detect a wrong returned cursor and wrong authentic crop delay.
- Boundary checks: all 182 word changes fail literal equality, 364 mutations
  remain visible across both padders, all four bindings yield eight visible
  mutations, 20 GNU links/80 rebased executions exercise low halves
  `0000/7ff8/8000/fff8`, and six strict-image controls fail.
- Actual Make: six private recipe stages/two IDO compilations; production uses
  one unchanged owner recipe. All 712 production objects and pinned inputs are
  audited. Only the selected source, owner object and ELF change before docs.
- Strict full-image comparison: 552 changed bytes, comprising 550 code bytes
  and two bytes recording target size 12 to 728. All 5,948 other named functions
  and 189,088 protected data bytes across 720 owners stay fixed. Zero exclusions
  or metadata permutations; predicted and actual production ELF are identical.

Full-return guest/native cases cover heights 0, 1, 4, 5, 8 and 9. Oversized or
nonterminating unsigned height configurations are not executed to completion.
Aliased dimension/output/saved-slot states and faults are guest-only evidence.
The three parent services are bounded models. Full native parent execution,
hardware graphics behavior and gameplay acceptance are outside these claims.

## Custody and progress

The first fresh replay found an incorrect nested-baseline path in the Make
harness. The failed logs and original manifest are retained; the corrected
harness uses the same complete frozen guard ledger for both builds. Source and
guard ledger were unchanged by that repair. Successful pre-install, installed
and committed replays use independent primary/isolated-sibling tools namespaces.
`tools-check`, six committed-drift controls, immutable evidence banks, a scoped
AST graph refresh retaining all prior IDs and the final custody audit accompany
the tools-first local commits. No Claude calls were needed for this direct match.

Accepted recount: **4,839 / 5,525 (87.58%) total**, **4,166 / 4,852 (85.86%) Game**,
zero address drift and 686 still different. Init 492/492 and Debugger 181/181
remain exact. The 90% goal needs 4,973 accepted matches: **134 more**. The goal
remains active. Detailed receipts are in the private N215 build evidence packet.

The root README receives aggregate-row updates only. Host-port applicability:
the supplied `64CBFDOGL` path lacks its source/build checkout; no host change,
build or launch is performed, and Release stays frozen. The real dirty tools
sibling is preserved. No push. Continue the ordinary remaining Game inventory
while retaining parked, shared-owner and handwritten exclusions.

Baseline consumer: `c06bb89f184c0daab31c20e2fc79b690711d31a8`.
Baseline tools: `88b14ba747c3f386991180442c39781d42d5088c`.
Selected source SHA-256: `2c626791d1f883338154bed79a893e8a54888822e427bf017f594d7ed1c63d59`.
