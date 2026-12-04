# Framebuffer softening: func_151D61B0

The former zero-return placeholder in `generated_203340.c` now implements the
retail RGBA5551 framebuffer filter. Its existing `s32(s32)` integer-address
interface remains compatible with the legacy caller in `game_45B80.c`; the
address becomes a local `u16 *`. The observed return is the full signed width.

The filter loads height before width, uses cached original left/center/right
samples, preserves the first two pixels of each row, and sets alpha on written
pixels. It unconditionally preloads columns 1/2 on each positive-height row,
even at small widths, and reads one trailing backed halfword. Tests retain
those behaviors instead of replacing them with a conventional blur boundary.

The selected C produces 155 words with the retail 16-byte frame using the existing
O2/g3/mips2/o32 recipe. It is **not a direct compiler byte match**. A dependency
proof permits 18 adjacent swaps of independent operations across 8 CFG blocks,
then proves register-value correspondence at every edge and return in 3
fixed-point rounds. The return-copy omission is justified by the original
width remaining in V0. The 103 expected-word/binding guards perform 102
replacements and omit that one copy; there are no insertions. Both complete
padders reproduce all 154 retail words and bindings. Four neighboring functions,
their pools and diagnostics remain fixed. No Make profile, shared header,
original ASM or retail layout changed.

The proof covers ordinary execution over quiet mapped RAM with immutable code,
excluding code-byte/PC observation. Independent reads/stores can exchange
order; raw access and fault-state parity are not claimed. Guarded streams are
literal retail and are checked for exact CPU/RAM/access/fault states. Guest
global, incoming-home and saved-slot aliases have separate coverage. Native
checks use disjoint typed pixels/globals, exclude positive-height negative
widths, and provide the trailing sample and front/back guards.

Validation completed before credit:

- Independent original-image pixel kernel: 1,724 guest cases across four streams,
  6,896 executions; all 154 retail words visited. Literal streams also pass 111
  access-cut triples, 12 missing-backing faults and two semantic controls.
- Native32: 1,002 cases per O0/O2/O3 profile and another 1,002 through three
  translation units with LTO, strict aliasing and trapping UBSan. Every pixel
  in the 1,056-halfword guarded array and the full return is checked after explicit
  endian conversion. Six semantic controls, wrong arity and two SDK bad-width
  controls fail. Eight SDK layout/type pins pass both compilers.
- Complete original 175-word `func_150198FC`: 1,536 cases, 6,144 connected runs,
  1,536 independent-reference runs, 2,048 target entries at `15019AE0`. The
  framebuffer argument, stage increment before the call and unused width return
  are checked. Twelve graphics services are bounded; their rendering and a
  full native caller are outside this qualification. Caller controls fail.
- Nine actual word/binding proof controls and four dependency/alias controls
  fail. Both padders account for all155 raw words through 310 mutations:
  206 guarded rejections and 104 visible changes. Four guarded bindings give
  eight rejections; 206 injected bindings reject. Twenty GNU links and60 guest
  runs cover real rebased entries and HI16 carry lows 0/7ff8/8000/fff8.
- Actual Make replay:before/selected complete owner recipes, six stages/two
  private compiles. Production needs one owner compile. Independent baseline,
  original-ASM substitution, candidate link and strict predicted image agree.
  The image changes 502 bytes: 500 in the target slot and two in its extent
  metadata (12 to 616). All 5,948 other named functions and 189,088 protected bytes
  across 720 owners remain fixed, with zero exclusions or metadata permutations.
- Two isolated tools namespaces replay before adoption, after installation and
  after commit. Production audits all 712 objects and the complete pinned input
  set, preserves the inherited CSV prefix, then recounts the actual ELF.

The initial saved-slot test needed an owned runner adapter because buffer aliasing
can legitimately overwrite saved RAM; it now checks against independently
predicted saved values and leaves ordinary ABI assertions intact. One deliberately
bad native height control initially triggered a sign-comparison compiler error;
its explicitly unsigned replacement compiles and traps. A first rebase fixture
retained old dimension-address constants; the corrected complete rerun relocates
both constants. These corrections changed no production source or guard.

One packet-only Claude review attempt timed out at 240 seconds. It supplied no
completed review or advice; Codex owns the evidence and acceptance decision.

After production adoption, the actual ELF recount is **4,836 / 5,525 (87.53%)**
total and **4,163 / 4,852 (85.80%)** Game, with zero address drift, 689 different
functions and **137 more matches needed for 90%**. Conversion totals stay fixed.
The root README receives only its two aggregate matching rows; detailed progress
belongs here and in the DOCS indexes. Retained-ID Graphify reconciliation is
scoped to the owner and new tools; it is not a full-corpus extraction. Tools
commit before the consumer. The immutable checkpoint, both graph archives,
six drift controls and final custody audit close the adopted result.

Host applicability was checked read-only. The current host directory lacks a
complete source/build checkout, so this task makes no host edits, builds,
launches, 64-bit layout claim or visual gameplay acceptance. Release stays frozen,
the real dirty tools sibling is preserved, and nothing is pushed.

Baseline consumer: `b029f155859128aac4786d3f3e99f0b9b75c597b`.
Baseline tools: `27441da9e1f98dc1cd01f7ebfb71d1309db46818`.
Selected source SHA-256: `401221d2f42bf1093f42ce6907e0bedffba41caf4dbd3cf087ced43a0e7849c0`.
