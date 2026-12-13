# Game actor dependency-order guarded match

Verified: 2026-12-13. Target `func_1502BEE4`, VA `0x1502BEE4..0x1502C1A4`,
ROM `0x59394..0x59654`, owner `generated_58F80`, API `void(void)`.

The existing semantic C is retained and documented. The source changes are
descriptive comments; the new expected-word and relocation guards make the
complete retail slot exact. This is a guarded compiled-C match. It is not
a recovery from a zero-return placeholder. All other C bodies, the existing
`func_1502EA98` assembly reference, shared headers and Makefile are unchanged.

## Behavior and original interface

After initialization, the routine clears the start flag and mask. It scans
all 25 actor slots, including inactive slots, and contributes each nonzero
mask ID through `1u << ((maskId + 31) & 31)`. The explicit C mask is retained:
the original MIPS SLLV instruction implicitly masks its shift amount to five
bits, while an unmasked C shift could be undefined for high byte values.

The actor stride is 0x32C. The first scan's table-end relation is exactly
`D_800D121C = D_800CC2D0 + 25 * 0x32C`; independent relocation tests preserve
this alias rather than placing the two symbols arbitrarily.

The actual original `bzero` clears the 25-byte private depth buffer.
Active actors without a predecessor update immediately. Other active actors
walk one-based predecessor chains, caching their depth and the maximum.
Predecessor activity is not a gate. Cached slots update by ascending depth,
then ascending slot, even if an earlier callback subsequently clears one
of their active words. The later attachment callback is followed by a fresh
live active scan for copies. The post callback runs before the enable-byte
reload and optional zero-argument-value call; the final flag clears last.

Ordinary semantic fixtures use valid actor storage and acyclic predecessor
chains, including the actual extra record at index 25. All 256 mask-ID byte
values are covered. The other complex children remain explicitly typed opaque
providers with 13 tested mutation modes; their full implementations are not
claimed. Poisoned child return registers are ignored by the root.

The single aligned original JAL is at ROM `0x467A4`, VA `0x150192F4`, with a
NOP delay and return PC `0x150192FC`. The complete original parent
`func_15019130` is frozen across all 185 words. A bounded V0 liveness audit
reaches the next actual JAL on either branch without reading the root's V0.
No C caller declaration needs changing. Full parent execution is not claimed.

## Compiled match and owner audit

The default O2/g3/mips2/o32 profile naturally emits 175 words in the retail
136-byte frame. The complete original slot is 176 words. Eighty-eight new
guard rows preserve all 1,913 prior owner rows, for 2,001 applicable rows.
Eighty-seven raw words remain untouched; 67 bound words agree at the same
ordinal and 88 agree under the audited instruction map.

One inserted word is the original S0-zero register update at retail index
147, in the attachment-call delay slot. S0 is overwritten at index 149.
The insertion adds no memory access, call or predicate. There is no omission,
retirement, new pool, profile change or slot growth.

The opening seven words, saved-register homes and epilogue match. The depth
and order buffers occupy SP+0x3C and SP+0x58 in both forms. The compiler's
max-depth spill is SP+0x78 versus retail SP+0x34, and the compiler caches the
actor base before `bzero`. These are disclosed allocation/lowering differences,
qualified under the ordinary ABI. Identical raw private lifetimes, physical
stack-alias behavior and complete raw fault-state equality are not claimed.

The actual five-stage recipe retains both original ASM-processor stages,
one IDO invocation, the generated padder's `jtbl_80096DF8_game` selection and
GNU assembly. All 38 raw functions, all 37 neighbors, bindings and pools are
audited. The existing EA98 assembly body remains exact and unconverted.
Both padders equal an independent whole-owner original substitution. The
generic padder omits 11 original jlabel exports; their exact attributes are
audited separately, and the actual generated recipe retains every export.
Sixteen GNU links exercise 13 external bindings and 28 relocation records
with true bank offsets and carry boundaries. All 178 stale-word/binding
checks reject; three replacement/allocation controls, four insertion controls
and both slot-overflow controls are effective.

## Validation and retained evidence

- The independent byte model passes 54 cases / 108 original-and-raw runs.
  Every one of 21,256 public bytes, all child arguments, every call-boundary
  snapshot, root writes and saved ABI agree. All 176 original instructions
  are visited. The actual original `bzero` executes in the guest oracle.
- Symbolic mask-byte and active-word expressions agree on 54 bounded paths
  / 108 runs. The proof includes SLLV's implicit modulo-32 rule and rejects
  an incorrect four-bit mask. Addresses and topology remain concrete.
- Twenty SDK32 layout pins pass through the actual whole-owner ASM
  preprocessing and both compilers; all 40 bad pins and eight bad APIs reject.
  The SDK-only syntax wrapper reproduces an old implicit-int declaration and
  suppresses unused-variable diagnostics for unchanged legacy bodies. No
  production header/body is changed; root layout/API errors remain hard.
- The authentic caller window passes 108 cases / 324 original, raw and fitted
  runs, including return PC, parent frame, public memory, snapshots and saved ABI.
- Native SDK32 passes 55 vectors / 495 root calls at O0, O2 LTO and O3 LTO.
  Four root/provider/caller/driver translation units use strict aliasing,
  UBSan traps, fatal LTO type mismatch, codecs and canaries. All 11 defined-C
  mutants fail. A shared vector file is read through the existing freestanding
  runtime, avoiding repeated data embedding in each binary. Native byte-clear
  behavior models `bzero`; native physical stack addresses are not compared.
- Complete original/fitted literal states agree at 4,872 actual access cuts
  and 280 private table/mask/flag/enable aliases (232 returns, 48 assertion
  outcomes). All 13 callback modes independently validate the faster snapshot
  cache against the plain oracle. These binary-only tests make no raw-C
  private-alias, hardware or gameplay claim.

The 16-file `game_actor_dependency_order_1502bee4_match` family has eight
tests and 11 real cold qualification roles in each namespace before and after
installation. The independent overlay owns
2,972 copies of
identical real-sibling files and 7,995
frozen dependency links. All 358 unrelated real-sibling dirty states are
preserved. Shared checks pass in both namespaces, with
10,794
old helpers/fixtures freshly fingerprinted. Unchanged broad suites are
explicitly reused. Zero Claude calls were needed.

The actual isolated Make, independent original substitution and complete
image predictor agree: 303 changed bytes,
302 code and 1 symbol-size
metadata; zero growth, symbol permutations or exclusions. All 1,455 objects,
the other 1,454 whole objects, 5,947 other named functions and 189,088 protected
bytes across 720 owners are audited. Ordinary 705-invocation production Make
passes in 530.33 seconds, equals the full prediction,
preserves conversion rows and leaves zero ready compiler invocations.

Selected C SHA-256: `e2e9d47f120400bf575e4789b3f3573a78d0a8dcc896b89814838d7124987758`.
Padded owner SHA-256: `92c9adec280d80239694fa7c8d628f6da1c7133c07562aa3d6d7aaca5a4bf05d`.
Production ELF SHA-256: `a0951b913aa0a2a784b0cc3d5b7fc749f5ac0aad5179c20a0932cd117ab9eb37`.
The independently read-back pre-install bank is `private-bank-v35.zip`,
SHA-256 `3b80af420caa9904e50439d82e07fb987887994bbdc6255a1ed5ff9cf9fe87f9`. Frozen baselines, failed probes, both
compiler stages, contexts and all replay outputs remain retained and banked.
The private Make's sole preprocessed-source difference is the expected
`#line` input path; every subsequent line and complete raw object agree.

Fresh totals: **4,971 / 5,527 (89.94%)**, Game **4,298 / 4,854 (88.55%)**,
Init 492/492, Debugger 181/181, zero drift and 556 converted functions still
different. Four more matches reach intermediate 90%; 280 reach the active
95% threshold of 5,251. The sampled host target is an empty stub without
established active-build provenance. Host, Release and saves remain untouched.
N330/N332/N339/N344 stay private and uncredited; the final 27 ASM boundaries
remain open. Root README changes are aggregate progress rows only.

## Continue the wider goal

- [x] Qualify, bank, adopt and recount `func_1502BEE4`.
- [ ] Query and qualify `func_1502C408` from a fresh committed baseline.
- [ ] Continue ordinary Game matching, private holds and the ASM inventory audit.

The next candidate receives no credit before all acceptance gates pass.
