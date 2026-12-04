# 2857 - Byte choice filter directly matched

`func_1507EC38` in `game/generated_AC030.c`, VA 0x1507EC38..0x1507EE58
(prepared 0xAC0E8..0xAC308), emits all **136 words and its 72-byte frame
directly from C**. Zero guards, insertions or omissions. The original
O2/g3/mips2/o32 profile, 15 neighboring functions, bindings, normalized pools,
19 jump-label exports, shared headers, Makefile, layout and ledger stay fixed.

## Recovered source and interface

The interface is `s32(u8 *input, s32 input_count, u8 *output,
s32 *output_count, u8 *keys)`. The first pass clears the output count and
appends each input byte that is neither already in output nor among five
excluded keys. A nonempty ordinary result returns zero.

If no bytes survive, the function collects every nonzero key found in input,
preserving key order and duplicates. It copies the last `max(1, n >> 1)`
collected keys in reverse order and returns one. If no keys match, it writes
one zero byte and returns **zero**, a distinction retained from the original
instructions. The initial read-only hypothesis and first candidate assumed
all fallbacks returned one; assembly review rejected that before adoption.

Keeping `copy_count` separate from the returned `result` recovers the original
frame and private buffer home without unused padding. Reusing the result as
a copy counter emitted the same instruction sequence with an eight-byte
frame/home discrepancy. Separate meaningful locals allow the compiler to
reuse the retail GPR lifetime while preserving both stack allocations.
Unsigned addition followed by the existing 32-bit signed conversion preserves
count wrap without signed-overflow UB. Native fixtures keep the counter
disjoint; counter/byte overlaps are qualified in the big-endian guest model.

## Qualification and scope

- Guest: 1,171 cases / 4,684 executions across original, raw and both padded
  streams. Public RAM, ordered accesses, complete literal states, fifth stack
  argument and saved state agree. Coverage includes signed length boundaries,
  zero/duplicate/high-bit bytes, all 0..5 matching-key counts, both return
  values, byte-buffer overlaps and counter aliases. Another 299 complete
  fault-prefix quadruples agree; six semantic corruptions fail.
- The five-iteration key loop bounds collection to five. Copy count is then
  one or two; the partial loop consumes it and exits before the emitted
  four-way loop. An independent instruction/control-flow check proves words
  102..130 unreachable under that bound, with a changed-bound control. All
  107 reachable words execute, while all **136 literal words remain required**.
  No self-modifying-code or hardware claim is made.
- SDK: nine width/type pins under IDO and native32, a typed five-word function
  pointer and two effective bad-width controls. Native O0/O2/O3 execute
  1,140 cases each (3,420 total), plus 1,140 cases through three separate
  translation units with LTO. Strict aliasing and trapping UBSan stay enabled;
  five runtime mutations and wrong arity fail. Byte-buffer aliases use one
  typed byte arena; counter overlaps remain guest-only. No warning waiver.
- Authentic caller window: 11 original words at 0x1507F390..0x1507F3BC in
  `func_1507EFD0`, 460 cases / 1,840 target entries, plus 460 independent
  reference-window executions. It verifies the fifth o32 word at SP+0x10,
  return copied into A0, count loaded into T2, public memory/access order and
  saved state. Fifth-slot and used-return corruptions fail. The complete
  289-word caller is banked, but full caller execution/restoration, RNG and
  later selection services are not claimed. The caller body remains unchanged.
- All 272 single-word padder corruption checks and two injected-binding
  checks are visible. Twenty GNU links / 60 guest rebases visit the actual
  rebased entry and preserve every body word. The target has no original
  relocation bindings; no HI16 carry or direct-call relocation is claimed.

Both complete padders equal independent before-C/original-ASM substitution.
Actual before/selected Make recipes have three stages each, two private
compiles, identical diagnostics and all 16 raw owner functions/bindings/pools
qualified. An initial five-stage assumption stopped at dry-run validation;
the actual three-stage route is retained. The oracle accepts stack phases
0/8; an initial phase64 fixture and an initial caller stop-PC assumption are
also preserved as fixture failures. Neither changed production source.

## Production and custody

The independent original reference, both complete padded objects, prediction
and production image agree at SHA-256
`4829425007cc97d2b87d1a7250aba171af80e1100e807ac59e15ded0624160a4`.
All 379 changed bytes are accounted for: 377 code bytes and two symbol-extent
bytes (12 -> 544). Zero exclusions or metadata permutations. All 5,948 other
named functions and 189,088 protected Game bytes / 720 owners retain bytes
and addresses. One production compile changes one padded object; all 712
objects and pinned inputs are audited. Exactly source/object/ELF change.
Conversion rows and the guard ledger stay fixed.

Fresh primary and isolated-sibling pre-install and installed suites and
shared tools-check pass. Post-commit replays, six drift controls, immutable
bank and final audit are required for checkpoint closure. Scoped Graphify
AST reconciliation retains prior IDs and audits all 16 C definitions and
11 task AST files; full-corpus extraction is not claimed. The real dirty
sibling is preserved. No push or Claude calls. Host source is absent here;
no host edit/build/launch, 64-bit ABI, hardware or gameplay acceptance is
claimed, and Release remains frozen.

Actual recount: **4,832 / 5,525 (87.46%) total**, Game **4,159 / 4,852 (85.72%)**,
Init 492 / 492, Debugger 181 / 181, zero drift, 693 different. **141 more**
accepted matches reach 4,973 and 90%. Root README changes only its two
aggregate matching rows. Continue ordinary Game qualification, preserving
parked, shared and handwritten exclusions. Evidence:
`conker/build/game-byte-choice-filter-1507ec38-n208-private/`.

Baseline consumer: `735825a97c44f5da9dd91603ad3b8cd5574fcbd1`.
Baseline tools: `ad7c0c8c3a5afa2c50f4c01cf27b95cf0a96e4c7`.
Selected source SHA-256: `f33921be607968c0e12a27d6854363d31865815eebe0535155fe968882551015`.
