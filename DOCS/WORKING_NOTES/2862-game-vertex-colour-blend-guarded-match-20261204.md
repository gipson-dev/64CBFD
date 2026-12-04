# Vertex colour blend: func_151739B0

The former placeholder in `generated_1A0E60.c` now blends grouped RGB samples
into vertex colour bytes 12/13/14 while preserving alpha. The five inputs select
a group, source mode, fixed-point weight, record (255 means all), and actor.
Both existing void wrappers pass those words and ignore the target result, so
the recovery uses a five-word void interface. Retail V0 bits are not promised.

The source preserves signed group counts, mode flags and their loop reloads,
global versus actor/view vertex selection, 12-byte group descriptors, 16-byte
vertices, three-byte colour offsets and the original wrapped low product then
arithmetic right shift by eight. The complete owner still uses its existing
O2/g3/mips2/o32 profile. Its two wrapper bodies, bindings and pools are fixed.
Shared headers, original ASM and retail layout stay unchanged.

The recovered C emits 172 words with the retail 64-byte frame. It is **not a
direct compiler byte match**. Seventy expected-word/binding replacements
normalize proved register allocation and independent scheduling. There are no
insertions or omissions. Both complete padders reproduce all 172 retail words
and bindings and equal an independent original-ASM substitution reference.

The proof constructs a common topological order by independently reordering
both instruction streams. Each order is also decomposed into adjacent swaps
that preserve all GPR and HI/LO dependencies. Store commutation requires the
same base register and disjoint byte offsets; unknown aliases remain ordered.
Paired MULTU inputs establish full HI/LO equality, and MFLO propagates the
actual LO value. Branch-likely false edges retain the relation before the
annulled delay. Words 30 and 34 have separate ordinary-entry and pending-delay
contexts. Every edge and preserved return is independently rechecked after
the fixed point closes: 30 CFG blocks, 29 reachable, three rounds. Word 114 is
unreachable but its encoding shape and exact literal preimage remain checked.

This normal-execution proof assumes quiet mapped RAM, immutable code and no
code-byte or PC observation. Raw access/fault order and volatile-return-register
parity are not claimed. Guarded streams retain literal retail CPU, RAM,
access and fault behavior. Native checks use typed disjoint groups, indices,
actors and byte arrays, with signed 16-bit weights to avoid signed multiply
overflow. Arbitrary 32-bit wrapped weights and incompatible aliases are tested
in the guest domain.

Validation before credit:

- Guest: 1,536 cases and 6,144 executions across original, raw C and both padded
  streams. An independent colour model checks full RAM, including the private
  frame and all vertex RGBA bytes. Coverage includes colour/flag aliases,
  incoming-home writes and saved-slot overwrites. All 171 reachable words run;
  word 114 is statically unreachable. Literal streams pass 426 access-cut
  triples, 12 missing-backing faults and two semantic controls.
- Native32: 674 cases per O0/O2/O3 profile (2,022 executions), plus 674 through
  three translation units with LTO, strict aliasing and trapping UBSan. Explicit
  endian conversion feeds typed records. All 1,440 output bytes, front/back
  guards and unchanged input data/globals are checked. Six semantic controls,
  wrong arity and two SDK bad-width controls fail; 14 SDK pins pass.
- Complete original wrappers: 12-word `func_15173C60` and the 28-word slot for
  `func_15173C90` run 432 cases, 1,728 connected executions and 432 independent
  reference executions, reaching the target 960 times at `15173C78` and
  `15173CE4`. All five arguments, incoming stack word, lookup byte narrowing,
  group high-bit mask, null lookup and actor-pool mutation are checked. A
  poisoned reference return proves both wrappers ignore V0. The second wrapper
  executes 27 words and retains its trailing alignment word. Lookup internals
  and full native callers are outside this qualification. Three caller controls
  fail.
- Eleven actual instruction/binding controls and five hazard controls fail.
  A synthetic asymmetric delay checks that new register equality appears only
  on the taken branch-likely edge. Word 114's register-only mutation is correctly
  equivalent; its changed immediate and literal padder preimages reject.
  Every one of the 172 raw words is mutated for both padders: 140 guarded
  rejections and 204 visible changes. Eighteen bindings yield 20 guarded
  rejections and 16 visible changes; 140 injected guard bindings reject.
- Twenty GNU links and 60 guest runs execute real rebased entries and HI16 carry
  lows 0/7ff8/8000/fff8. Actual before/selected Make recipes use six stages and
  two private compiles. Production compiles one owner. Independent baseline,
  original-ASM reference, candidate and predicted image agree with zero
  exclusions. The image changes 528 bytes: 526 in the target slot and two in
  its extent metadata (12 to 688). All 5,948 other named functions and 189,088
  protected bytes across 720 owners remain fixed, with no metadata permutation.
- Fresh primary and isolated sibling tools suites replay before adoption, after
  installation and after commit. Production audits all 712 objects and the full
  pinned input set, preserves the CSV prefix, then recounts the actual ELF.

The proof's first block partition rejected the two ordinary entries into delay
words; it was corrected to keep those contexts separate. A one-sided schedule
also rejected the prologue's closed S0/S1 lifetime cycle, so both streams now
have independently certified orders. These fail-closed development findings
are retained with the proof and its controls. One packet-only Claude review
attempt timed out after 240 seconds with no answer. It supplied no advice or
completed second-agent review; Codex owns the acceptance decision.

The accepted recount is **4,837 / 5,525 (87.55%)** total and **4,164 / 4,852
(85.82%)** Game, with zero address drift, 688 different functions and **136
more matches needed for 90%**. Conversion totals stay fixed. The root README
receives only its two aggregate matching rows; this note and DOCS indexes hold
the detailed update. Graphify reconciliation retains all previous IDs and is
scoped to the changed owner and new tools. Tools commit before the consumer;
immutable banks, both graph archives, six drift controls and the final audit
close the checkpoint.

Host applicability was checked read-only. The current host directory lacks a
complete source/build checkout. No host edit, build, launch, 64-bit layout or
visual gameplay acceptance is claimed. Release remains frozen, the real dirty
tools sibling is preserved, and nothing is pushed.

Baseline consumer: `c4929634a895b88afb7bb29d6f43b9bc8dee0fbe`.
Baseline tools: `4d4ff0f1da1c0e5b8fe70a790b8500ab05074dc7`.
Selected source SHA-256: `a640003f9ea357b2c804a5e6580b27e6ce1d2e8337e9cd8c2695bcbc87a98b22`.
