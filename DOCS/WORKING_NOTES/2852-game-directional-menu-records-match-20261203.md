# 2852 - Directional menu records reconstruction and guarded match

Accepted 2026-12-03. `func_150B7220` in `game/generated_E4070.c` occupies
VA 0x150B7220..0x150B73F0, prepared offsets 0xE46D0..0xE48A0. All 116 words
(464 bytes) and the 128-byte frame match retail after 106 checked replacement
rows. Ten bound words emit directly. There are no insertions, omissions, or
changes to the compiler profile, shared headers, layout, or conversion rows.
This is a guarded match; raw C is not byte-exact.

Baseline consumer: `2f327c26a8aa48b409982f73a78b622cdffc99e8`.
Baseline tools: `28fb559832e95408dac611c668b94935d3091dfe`.
Selected source SHA-256:
`add10ec2a987336e877c0d2e284bc6a0ec2d7f8ec9656fa1a66dd193ef54b29f`.

## Recovered interface and four submissions

The zero-argument, zero-return placeholder becomes
`void func_150B7220(s32 x, s32 y, s32 duration, s32 priority)` with a role comment.
The original address name stays. The existing 60-byte `MenuRecordDescriptorE4070`
type moves earlier in the owner; all 20 other raw functions, bindings, and pools
stay fixed. The duration name follows the next consumer, `func_150B73F0`, which
divides the descriptor's signed halfword at +0x14 by its full duration at +0x0C.
Other field interpretations remain measured offsets rather than invented names.

The descriptor at incoming SP - 60 keeps its resource pointer, packed center,
full duration and truncated duration, render parameters and unspecified bytes.
Extent is `D_800BE638 - x` when signed `x` is below the arithmetic half of
`D_800BE638`; otherwise it is `x`. Four calls to `func_15169900` submit
`y - extent`, `y + extent`, `x - extent`, and `x + extent`, using wrapping
32-bit integer arithmetic and signed integer-to-single casts. Packed coordinates
retain their low 16-bit halves. Flags at +0x39 are 0, 8, 4, and 0; the third
submission changes the halfword at +0x16 to 0x100. Later calls retain provider
changes to every field that the original does not explicitly rewrite.

## Ordinary C/o32 relation and physical normalization

Raw C also emits 116 words with a 128-byte frame, but stores `y` in a private
stack home where retail retains it in S2.
An intentionally reflective provider that rewrites that unpassed home
distinguishes raw and retail. The original counterexample remains banked.
It is not described as scheduling equivalence or silently discarded.

As in [Note 2829](2829-game-actor-matrix-history-draw-match-20261202.md), the
ordinary C/o32 relation excludes code/return-PC/unpassed-private-frame
introspection and public aliases of private storage. Providers may mutate
all 60 passed bytes, arbitrary public memory, and volatile GPR/FPR/HI/LO/FCSR,
while preserving saved state. Under that explicit contract, an instruction-
driven proof covers both paths for arbitrary four-word inputs and retained
bytes. All four descriptor observations, ordered FP operations/status,
public reads/calls, return bits and saved state agree. Eight semantic
corruptions fail the relation, which also closes at four binding placements.

The 106 guards normalize private spill/load activity and branch shape as well
as register roles and scheduling. They are not merely a permutation of
independent instructions. Original and both padded streams are literal
retail, including the reflective-home case and complete fired fault states.
No raw fault-register, MMIO, asynchronous-observer, or enabled-trap identity
is claimed. `CONTRACT_QUALIFICATION.md` in the private evidence bank details
the relation and its difference from the first historical screen.

## Fresh qualification

- 32 SDK layout/prototype pins pass IDO and native32; two wrong flag-offset
  controls fail. All fields, pointer/word/float sizes, and the 60-byte extent are pinned.
- 6,144 guest cases (24,576 executions) compare original, raw, and both padded
  streams. All 116 words are covered in each. All 60 descriptor bytes, public
  memory, saved state, and ordered rounded results/status pass in four modes
  with provider FP-environment changes. The 216 literal fault-prefix triples agree.
- 6,144 native cases per profile pass O0/O2/O3: 18,432 executions with strict
  aliasing and trapping UBSan. All 51 defined bytes per descriptor are compared
  after endian conversion; nine unspecified initial bytes and their independent
  mutations remain explicit. Eight C mutations exit through checked comparison 42.
- 6,144 separate-TU LTO cases pass; a wrong-arity caller fails compilation.
  The native fixture uses a typed synthetic caller rather than the unfinished
  C implementation of `func_1502460C`. Another 8,228 checks compare integer
  rounding/inexact status with the unchanged masked-SSE fixture. R4300
  trap/cause/denormal hardware emulation and gameplay acceptance are unclaimed.
- 1,024 cases (4,096 executions) run the complete original 2,032-word caller
  with its 344-byte frame on command type 5, opcode 0x43, and its inactive gate.
  They visit 151 caller words; 2,048 executions enter the target. All four
  arguments are independently checked, including duration subtraction, signed
  coordinate truncation, ninth-argument priority, and a table reload after
  producer mutation. The caller discards the target result and returns 1.
  Other commands are unclaimed. The producer and creator calls are bounded
  services; allocator/bcopy bodies are not executed in this fixture. The
  26-word creator was inspected separately: it allocates 76 bytes and
  conditionally copies 60 descriptor bytes to result + 16.
- Both complete padders equal an independent original-ASM substitution and
  the actual selected Make recipe's three stages. The generic comparison
  receives ten original jump-label exports at unchanged offsets, changing
  no words. Baseline Make's three stages reproduce the frozen object. All
  20 neighbors, bindings, and pools stay fixed.
- 212 guarded-word and 212 guarded-binding corruptions are rejected.
  Twenty unguarded-word and eight unguarded-binding changes remain visible.
  Twenty GNU links and 40 rebased guest executions qualify all eight original
  references and signed-low carry cases.

## Production and continuation

The exact predicted/independent-ASM/selected/production ELF is
`28ba54635f89c1184190898e26ccce6053909ce58270164fb75dcc3dddbaaf58`.
All 385 changed bytes are accounted for: 369 target-code bytes plus 16 metadata
bytes, including the extent change from 12 to 464 bytes and two symbol-order
positions reconstructed from the independent ASM link. There are zero exclusions.
All 5,948 other named functions and 189,088 protected Game bytes across 720
owners retain their prior bytes/hash. The production build invokes one compiler,
changes one padded object, and audits all 712 pinned objects and other inputs.
The CSV keeps its exact prefix plus 106 target-only rows. Shared timestamps
are suppressed only after complete
row isolation and fixed-header/Make/layout checks.

Shared tools-check and fresh primary/isolated sibling pre/installed target
replays pass. The real dirty sibling remains preserved. Scoped Graphify AST
reconciliation retains existing IDs; no full-corpus extraction is claimed.
Tools-first local commits, immutable committed inputs, committed replay and
six effective drift controls close in the private evidence bank. No push.

Actual recount: **4,827 / 5,525 (87.37%) total**, Game **4,154 / 4,852 (85.61%)**,
Init 492 / 492, Debugger 181 / 181, zero drift, and 698 different. **146 more**
are needed for 4,973 / 5,525 and 90%. README changes only its two aggregate rows. Preserve
historical banks, held candidates and frozen Release. No host edits/builds/
launches or 64-bit layout/gameplay claim. The wider 90% goal remains active.

Evidence: `conker/build/game-four-direction-descriptor-150b7220-n203-private/`.
One earlier packet-only Claude advisory was independently tested; no second
writer or additional automatic review was used for this adoption.
