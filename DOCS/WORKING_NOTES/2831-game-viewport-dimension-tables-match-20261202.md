# 2831 - Viewport dimension tables C match

Accepted 2026-12-02. `func_15015FBC` in `game_433F0.c` replaces its zero-return
placeholder with the complete screen/subview dimension and viewport-center
initializer. Named width/height arguments and a role comment are retained.
The obsolete local placeholder declaration and commented-out decompilation
are removed. The neighboring function's C body and emitted code stay fixed.

The original **106-word body, three alignment NOPs and zero-byte frame** match
retail across the complete109-word/436-byte slot. Stock semantic C emits102
words/frame0. This is a **heavily guarded match**, with100 expected-word
register/store/CSE replacements and four redundant setup-word insertions.
Only the closing JR/NOP align directly under this mapping. No word is omitted;
no inserted store, call, branch, fake local or volatile access supplies behavior.
The ordinary all-input C relation is proved independently before guards apply.
This is not a direct compiler match. The stock O2/g3/mips2/o32 profile, headers,
layout, jump-table anchor and conversion rows remain unchanged.

Production: **4,806/5,525 (86.99%) total**, Game **4,133/4,852 (85.18%)**.
Init492/492 and Debugger181/181 remain exact. Zero address drift;719 different.
**167 more matches reach4,973/5,525 and the90% threshold.** The goal stays active.

## Original extent, data layout and two-word interface

VA15015FBC..15016164 body; slot ends15016170. Prepared4346C..43614 body,
slot ends43620. Original body SHA-256:
`250d5efc6166182010d33fa7d01eba07848a5742b1495ffeefa90ebdddd466a4`.
Signature: `s32 func_15015FBC(s32 width,s32 height)`. Return is arithmetic width>>1.

Store full width at D_800BE638 and full height at D_800BE650. Initialize four
subview widths at D_800BE63C to `[width,halfWidth,halfWidth,width]`, and four
heights at D_800BE654 to `[halfHeight,halfHeight,halfHeight,height]`. The original
loop runs twice and writes two rows each time. Its comparisons are unsigned
address comparisons against labels within/between these arrays; they do not
depend on input dimensions. The meaningful four-element extent in the selected
source prevents IDO from generating unknown-trip unroll remainder paths.

Then initialize40 signed halfwords at D_800BE668, representing20 center/corner
pairs. Arithmetic half/quarter dimensions and three-quarter products supply the
full, split and quarter-screen positions; three entries are zero pairs. The
quarter products fit signed32 even for extreme inputs, then narrow to signed16.
Both dimensions may hold any32-bit pattern. SDK32/native arithmetic shifts and
two-complement narrowing are explicit platform properties in the qualification.

The exact128-byte cluster D_800BE638..D_800BE6B8 contains the two full dimensions,
two four-element arrays, two four-byte gaps and80 coordinate bytes. Exactly120
bytes are written; both gaps remain unchanged. Bound labels are addresses within
this same cluster. Rebase qualification preserves their relative offsets;
independently moving overlapping array/member aliases would change the contract.

The complete prepared-image census finds one direct JAL at3A68 and no aligned
target pointer literals. Its complete67-word Init caller `func_100039C0` equals
prepared ROM and committed production. The original delay slot loads width from
D_800BE620; height is already in A1. The existing C89 implicit int call is
compatible with the recovered two promoted signed-int parameters. The caller
ignores the return before the next helper. No caller/header/object repair is
needed; native compilation checks the exact `s32 (*)(s32,s32)` interface.

## Source screens, normalization and proof limits

The81 independent initial artifacts remain sealed. Unknown pointer extents
produced188/169-word forms with unroll remainders. Exposing the actual array end
gave102 words with the two-row loop retained. One-row/counted forms, integer
cursor and register/bound captures were measured separately. O1 diagnostics
grew frame32 and changed neighbor/pool, so were rejected. The O2 no-unroll
diagnostic emitted103 words, but the accepted source uses the unchanged stock
profile. Clean source reproduces both raw function payloads/bindings from screen08.

Four eliminated common expressions are restored at original indices7,21,28,42:
a duplicate height-table HI16, a duplicate bound-register copy, and two repeated
half-width shifts. The compiled source already contains the relevant address
and shift values. Checked replacements restore retail physical register roles,
independent store scheduling and these shared/recomputed expression lifetimes.
Every expected word and relocation binding is guarded; all106 resulting words
and bindings equal the separately assembled original body before padding.

The symbolic model treats width and height as independent arbitrary32-bit
values, forwards byte-exact stores/loads, and compares the final public overlay,
shifted return and all callee-saved GPRs/SP/GP/RA. There are no target calls or
floating operations. Initial public data is arbitrary. Table addresses determine
every branch, so both finite loop iterations are completely explored at each
placement. Five measured coherent placements include signed-low carry boundaries.
Eight effective instruction controls cover arithmetic/logical shifts, coordinates,
products, row extent, reloads, the middle bound and a saved-register corruption.

Ordinary independent stores may commute. The raw proof excludes asynchronous,
MMIO, enabled-fault and private/volatile GPR/HI/LO observation. Reachable coverage
is100 raw words and104 original/padded words: raw26/41 and original32/46 are
unreachable duplicate branch-delay alternatives. Their literal original words
remain restored; no coverage credit is assigned to an unexecuted instruction.

## Execution, complete owner and linked evidence

- 1,408 guest cases /5,632 executions compare original, raw and both padded
  streams, including signed extremes, fraction boundaries, one-hot/complement
  bits, deterministic random words, two stack phases and varied public bytes.
  Every176-byte public region, return and saved state agrees. Sixteen executions
  of the actual Init call/delay-slot window agree. This is not complete caller
  execution. All174 fired original/padded memory fault prefixes agree in full
  modeled state; raw fault-PC/register identity is not claimed.
- 896 valid native32 cases /2,688 executions pass O0/O2/O3 with strict aliasing
  and trapping UBSan. Typed four-element arrays,40 signed-halfword coordinates,
  compatible linker aliases and exact offsets are compiler checked. Every176
  public bytes and the return are compared directly, including both gaps and
  surrounding guard/input bytes. Eight deliberate source errors fail checked
  exit20. The effective middle-bound control moves it by8: moving it by4 leaves
  the two actual row-start predicates unchanged.
- Both complete padders equal independent original-ASM substitution, every
  object byte. The sole neighbor and literal pools remain unchanged. The existing
  `jtbl_800966C0_game` anchor is preserved. Eight controls cover stale expected
  words, missing CSE setup, wrong inserted instructions and wrong inserted
  bindings under both padders. No new shared padder implementation is needed.
- Sixteen real GNU links across four coherent cluster placements qualify all22
  HI16/LO16 relocation sites and all106 linked body words. The actual three-stage
  route is IDO, pad_c_object with the existing rodata anchor, then GNU assembly.
  Every fresh compact byte is predicted, including43 timestamp records. Both
  raw function payloads/bindings and the complete padded owner agree.
- Independent original-ASM and actual C full links equal production. Exactly414
  ELF bytes change:327 target-slot bytes and87 metadata bytes. The only definition
  change is target size12->424; eight symbol-order positions and the associated
  string offsets are reconstructed from the independent original link. No address
  moves, ELF growth, unaccounted byte or comparison exclusion. All720 protected
  data owners /189,088 bytes retain SHA-256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Both selected tools roots pass four fresh pre-install and four fresh installed
tests with equal canonical reports and closed dependency inputs. Qualification
pins5,814 inputs,5,400 frozen snapshots,53 independent qualified artifacts,
3,700 twin dependencies and13 independently copied task files. The original Init
source and neighboring assembly are separately frozen and tied to committed
source/prepared ROM. Shared tools-check passes. The real dirty sibling's356
dependency paths and two extra states are preserved. Historical broad suites
are not described as freshly executed.

Source SHA-256: `320192393323e43133352f401bc6f3d607919442522a68e6604050558c4d1223`.
Raw owner: `1014ee18d611d6f55be1c1e4883cbf2a000d3564b8801fa605c8206263ea6f5a`.
Padded owner: `c7c1958daa67800ce8a4316fb16645c1632b3dc121281063a0e095ec4d734fbf`.
ELF: `1a8ecea39987bd8538350b3d581deb497fa19eeca3aeb580dc1a2cc8363de5b8`.
Tools commit: `4dfbb4b330b8fefe34da3b631fbdd1bb62c0a8b5`.

Evidence: `conker/build/game-viewport-dimension-tables-15015fbc-n181-private/`.
Graphify uses scoped AST reconciliation with complete prior-ID retention, not
full-corpus extraction. Root README changes only two aggregate rows. Retail-only
applicability: no host edit/build/launch; Release stays frozen. Parked N138/N147,
original screens and evidence banks remain preserved. Claude calls0. Continue90%.
