# Game segment emitter callback match

Verified: 2026-12-13. `func_150B6110`, owner `generated_E2DA0`,
VA **0x150B6110..0x150B6450**, ROM **0xE35C0..0xE3900**.
The complete body/slot has **208 words / 832 bytes**, a **200-byte frame**
and no alignment tail. Its recovered callback API is **void (struct260 *)**.
Complete semantic C replaces the zero-return placeholder. Fresh linked totals
are **4,977 / 5,527 (90.05%)**, Game **4,304 / 4,854 (88.67%)**, Init
492/492 and Debugger 181/181, with zero drift and 550 still different.
Intermediate 90% is complete; **274 more** reach active 95% at 5,251 matches.

## Recovered behavior and complete objects

The inline emitter begins at record +0x28: source pointer at +0, float
accumulator at +4 and cached state byte at +8. A local complete 52-byte record
describes the real 36-byte SDK header, observed four-byte gap and 12-byte
emitter. The source supplies five signed coordinate/radius halfwords and
a state byte at +0x14. Shared headers and all 11 other owner bodies stay fixed.

The callback snapshots the prior record state, stores the source's state and
retains the original source-byte reread. State 1 submits command 0x4A only on
a transition. Other states sample the float RNG before reading the three
rate globals and accumulate
`(D_8009FCBC + sample * D_8009FCC0) * D_800BE9A4` in the original FP order.
Emission begins and repeats only while the accumulator is strictly above 1.

A complete **48-byte descriptor** is at **SP+0x8C**, with independent
12-byte points at **SP+0x80** and **SP+0x74**. The descriptor starts with
35, 35, 76, 103 and D_8009FCC4 float values; its measured halfword, word and
byte fields continue through offset 0x2C. Field names describe observed
writes; parameter units and downstream semantics remain open. Bytes 30, 31,
45, 46, 47 are retained, unwritten reserved bytes. Guest checks compare all 48
copied bytes; native value checks exclude only those five bytes.

Both Y sums repeat the original signed halfword reads before the loop.
Width D_8009FCC8 is cached once. Each iteration masks an integer RNG result
to a byte for the first point, then chooses the second byte with an unsigned
modulo 129 result plus the first byte and 64. `func_1514373C` writes X/Z
from angle/radius; fresh source coordinates are added after each call.
The creator receives both complete points, subdivision argument 4, descriptor,
cached width, byte 1, record byte 0xC and record byte 1. The accumulator is
reloaded after the creator, decremented and reread before continuing.

## Compiler schedule and guarded normalization

The existing O2/g3/mips2/o32 plain recipe remains three stages: IDO,
generated-object padding and GNU assembly. There is no profile, shared-header
or Makefile change. Meaningful emitter-pointer lifetime and local declaration
order recover the original saved-register roles, frame and private homes.
Reading the stored state byte recovers the original narrowing instruction.
All source probes, including rejected owner/field experiments, are retained.

**195 of 208 words emit directly**. The remaining **13 checked rows** encode
one permutation: move two F0 descriptor stores from raw indices 82/83 to
retail 71/72, before 11 other stores. All 13 writes use unchanged SP and source
registers, address pairwise-disjoint bytes inside the real descriptor and
contain no loads, register definitions, calls, branches, FP operations or
new effects. A checked certificate proves their complete valid-frame result
relation for arbitrary entry values. There are zero insertions or omissions.
Raw private access order/fault prefixes are explicitly not called identical.
Fitted code equals every original word and binding.

Both whole owner padders equal an independent original-assembly substitution.
The 11 other raw/padded functions, pools, bindings and 123 old owner guards
remain fixed; the owner now has 136 rows. Sixteen exact-VA GNU links exercise
ten external bindings, 17 relocations and four independent carry layouts.
Twenty-eight code/frame/size/binding controls and26 stale expected-word
controls reject changes through both routes. Every new guarded input word
is actually mutated in both padders.

## Original caller, execution and native boundary

The full aligned-ROM census finds no direct JAL or tail J, and one literal
pointer at **ROM 0x22F0C0 / VA 0x8008A600**, registry `D_8008A4E8` slot 70.
The original 45-word dispatcher `func_15149264` and a bounded 73-entry table
prefix are pinned to original ROM and the canonical ELF. Computed dispatch,
other selectors and cleanup paths are not exhaustively qualified.
The actual selected callback path and return epilogue execute in 36 cases /
108 original/raw/fitted runs and preserve the O32 saved registers.

The complete 22-word point helper executes in the guest. Its trig children,
RNGs, command submission and 88-word creator are bounded services; their
original full images and ABI observations are pinned. Full transitive trig,
seed update, allocation, arbitrary FCSR, hardware and gameplay are not claimed.

- Independent reference: **1,345 cases / 2,690 runs**, including all observed
  gates, exact equality, signed halfword extremes, high unsigned RNG bits,
  both stack phases, seven helper-mutation modes and quiet NaN loop rejection.
  All reachable 200 root words execute. Eight words are statically unreachable
  byte-conversion fallback paths or the constant 129 divisor trap; three
  effective controls reject stale mask/divisor obligations.
- Original and raw streams agree in final GP/FP/RAM, ordered calls and all
  copied descriptor/point snapshots. The fitted stream and original additionally
  agree at **1,064 actual memory cuts** and 60 deliberate binary aliases,
  including literal private homes and attempted accesses. Thirty alias cases
  return and 30 retain software assertions; these are not hardware-fault claims.
- Actual SDK32 compilers pass 24 layout/type pins and 64 hard negative checks.
  Native O0/O2/O3, strict aliasing, UBSan, float-cast traps and fatal LTO type
  checks pass **1,177 vectors / 10,593 calls** across four separate TUs,
  direct calls, actual C dispatcher calls and volatile callback calls.
  Complete record/actor/global/output codecs compare 276 observed bytes plus
  a 5,124-byte transcript. All 43 defined descriptor bytes are compared.
  Six compiled semantic controls are rejected.
- Portable pointer tokens follow real identity/alignment/disjointness checks.
  The record's actor pointer is also checked before tokenization. An explicit
  defined-C provider mutation is accepted by an unguarded mask codec and
  rejected by the identity-checked codec, proving that this check is effective.

Fixture failures are retained. The initial ordinary actor accidentally shared
the default guest stack address; corrected fixtures use disjoint ordinary
objects and keep explicit aliases separately. An exact accumulator-equality
case was added so the >= control fails semantically. All final vectors are
freshly regenerated and retain SHA-256
`74f09bbcb9c3bdf919a74a5ec94ec7300cdef381fbe1f018aca6e85b6190a3c3`.
An unused fixture helper and two stale public receipt filenames were corrected
without changing production C. The final vector filename is recorded centrally
in the manifest after a retained stale-tail lookup failure. The stronger pointer
codec was then rerun with
fresh profiles and its dedicated control before adoption.

## Adoption and retained evidence

Final diff cleanup removes only one trailing C blank line and preserves the
entire historical guard-CSV byte prefix, appending exactly 13 rows. The earlier
writer had filled absent optional columns with empty strings. Both existing
loaders treat those optional spellings identically; every required cell stays
literal-equal. A fresh final-owner compile preserves all 12 raw runtime
functions, bindings, pools and non-debug sections; both complete padded objects
remain byte-identical. Source bodies are literal-equal, so earlier semantic
suites are explicitly reused under those proofs. The final ordinary 705-job
build is additional to the initial 705-job build (454.91 seconds),
for 1,410 actual compiler jobs across both builds. Both image verifiers run
fresh against the final canonical files. The independent read-back formatting
bank is `format-bank-v76.zip`, SHA-256 `2c63c315f1f452adadfc430b3e8bf863ccc5a7f104bfc394f5f300b3eac503e6`.


The 14-file `game_segment_emitter_150b6110_match` family supplies eight checks
and nine real roles in each tools namespace before/after adoption. Its owned
overlay preserves all 358 independently dirty sibling states and uses
2,972 independent
matching sibling copies and 8,087
frozen dependency links. Shared checks pass twice and freshly fingerprint
10,886
unchanged helpers/fixtures; prior unchanged broad suites are explicitly reused.
Routine work used zero Claude calls.

The private actual one-owner Make, original substitution and independent full
image prediction agree. Exactly **845 bytes** change:
**630 code** and **215
metadata**, including 28 closed symbol-order moves.
There is zero image growth or exclusion. All 1,455 objects, 1,454 other whole
objects, 5,947 other functions and 189,088 protected bytes across 720 owners are audited.
After detaching every reachable output from frozen hardlinks, ordinary production
Make performs all **705 planned IDO calls**, with no forced old targets and
unchanged profiles, in **434.26 seconds** for the final build. Its entire ELF
equals the prediction; conversion rows remain fixed and ready compiler jobs
are zero. Existing ordinary legacy diagnostics remain in the retained logs.

Selected C SHA-256: `0ecfac5afb06881741345dcd21a7121c399e37ad5e535e321fadc396c5343d74`.
Padded owner SHA-256: `338fa311cea60b4a76d75cc93cd8222aab5be50aacc46a4f68959d4f54a7e211`.
Production ELF SHA-256: `83e2a60f516bcac3d04214218049bab08a9ef2e2ab6f2c62d034721842d601b6`.
Read-back private bank `private-bank-v61c.zip`:
`311717707be7c57aaaa2e9f2118b50ec270674a73e4cc98559c4439190b1e7a4`. Older bank/probes/failed packets and every current
compiler context/replay remain retained. The final committed checkpoint also
banks post-adoption receipts, documentation and terminal observations.

The ordinary Graphify update's real result is recorded separately. Scoped
reconciliation updates 12 current C definitions and 13 task Python AST files,
retaining all 105,712 prior IDs and 33 N327 interior annotations. This is a
scoped refresh, not full-corpus extraction. Only the root's verified credit
is added. Root README changes only two aggregate rows. The sampled host
reference remains a stub with unestablished active-build provenance; no host
files, frozen Release or saves change. Six private holds, known C deferrals
and the 27-function original ASM boundary audit remain open and uncredited.

- [x] Qualify, bank, adopt and recount `func_150B6110`.
- [x] Qualified `func_150E1860`; see [Note 3017](3017-game-four-channel-view-callback-match-20261213.md). Active 95% continues.
- [ ] Continue private holds, C deferrals and the original ASM boundary audit.
