# Note 2798: Point-color shade wrapper guarded match

Accepted 2026-12-01. `func_1515E278` in
`conker/src/game/generated_18A8F0.c` matches all **113 body/slot words**, with
its **96-byte frame** and no alignment tail. **95 words and symbol bindings
emit directly; 18 checked guards** normalize proved instruction scheduling
and dead temporary register names. No instructions are inserted or omitted.

Fresh production recount: **4,773/5,525 (86.39%) total**, Game
**4,100/4,852 (84.50%)**, Init 492/492 and Debugger 181/181. There are zero
address drifts and 752 different functions. **200 more** are needed to reach
4,973/5,525, the 90% threshold. The converted total remains 5,525/6,038.

## Source and interface

The original `conker/asm/18A8F0.s` slot is VA1515E278..1515E43C, prepared
18B728..18B8EC. Both original direct callers, `func_1515D914` at1515D960
and `func_1515E888` at1515E8E0, overwrite V0 or make another o32 call before
reading it. A caller-local control-flow audit and the absence of aligned loaded
function-pointer literals support the recovered void interface. This audit stops
at the next call or explicit V0 replacement; it does not restore either parent.

The source looks up a point's packed base RGB using `func_1515EB84` and the
live D_800DCD80 head. A hit retains three repeated u32 reads and byte stores,
including packed-record/output alias ordering. A miss copies the three live
ambient bytes forward with one of four shade scales. All three homed coordinates
are read even when optional shading is disabled. With option0x10 enabled, the
existing `func_1515E43C` helper fills primary/secondary color objects and two
alpha bytes. The output pointer is reloaded afterward. Each channel preserves
the byte-narrowed factors, weighted colors, seven-eighths primary contribution
and saturation at255. Comments explain the homed reloads and scalar scratch reuse.

Selected source SHA256:
`0d75eead1e7f629f37536292ac012a3e19967787c0140162b1d3086ffe09ee94`.
Raw owner SHA256:
`0cfd4f9cca186c4d3fc9900143e616560cba217c226d85f0699db7183cd91ffc`.
Padded owner SHA256:
`395f6b0d1a8722345a64e2c0b526b4a85136cfae1a406b39dda5a5e234e38286`.

## Complete owner, profile and normalization

The actual generated owner route has five stages: GLOBAL_ASM preprocessing,
IDO O2/g3/mips2/o32 compilation, GLOBAL_ASM postprocessing, generated padding,
and GNU assembly. A US target-specific `-Wo,-loopunroll,0` setting in
`conker/Makefile` preserves the original byte loops. All **34 other functions**,
their bindings and literal pools remain unchanged. The three existing assembly
fragments are preserved. No shared header or compiler executable changes.

The closed instruction proof accounts for three opening independent-load words,
four found-path output-register words, two independent address completions and
nine words in an A2/A3 loop-register permutation. Register-permutation induction
preserves every integer operation, memory access and HI/LO value under arbitrary
aliases. Incoming loop values are overwritten before use; only dead caller-saved
registers6/7/9 may differ at return. Five effective instruction/binding mutants
fail. The prior guard CSV remains an exact prefix; all18 new rows check their
expected instruction words and relocation identities before replacement.

Both whole-owner padders equal an independently assembled original-target
substitution every byte. The inherited global layout incorrectly extends the
terminal FC60 row468 bytes into the next owner. The **private generic fixture**
clips that row to the verified original ASM end1515FDA0. Its bounded baseline
then equals the production owner. The production generated padder already uses
this correct ASM extent; the global registry is unchanged. This explicit fixture
boundary is neither a neighbor repair nor an ELF comparison exclusion.

## Semantic and image evidence

- SDK32 native tests execute **13,824 cases** across O0/O2/O3, using declared
  u32 record objects, character color blocks, strict aliasing, no-inline and UBSan
  traps. The actual C color helper is connected; lookup is a typed bounded
  provider. Each case compares all224 public bytes against independent integer
  identities. Nine source mutants fail. The native end marker binds to byte3 of
  the same declared color object, matching D_800DCD23=D_800DCD20+3. Incoming-home
  and private stack aliases are qualified separately by guest execution.
- Guest tests execute **1,553 runs**:379 direct cases across original/raw/
  canonical streams,128 cases with the full original lookup across all3 streams,
  and16 original caller-window cases in original/canonical pairs. All113 target
  words are reached. The real66-word color helper always runs; connected cases
  also run the61-word lookup with a bounded predicate. Homed argument mutations,
  private color aliases, all7 root/all8 color arguments and query fields pass.
  Canonical complete state agrees; raw state differs only in the proved dead
  temporaries. Six instruction mutants fail.
- **16 actual GNU links** cover four independently moved placements, eight
  relocation sites and six HI/LO entries. Original, checked raw derivation and
  both padders agree. Arbitrary end-marker placements are link tests, not native
  array-execution domains.
- The fresh five-stage recipe predicts every raw object byte, including **39
  typed source/header timestamp records** with paths, sizes, hashes and process
  bounds checked. All35 functions/bindings and both padded owners agree.
- The independent original-ASM link and actual-C link predict the entire
  production ELF. **363 changed bytes =341 target-code bytes +22 metadata bytes**;
  zero growth and zero exclusions. The metadata ledger includes12.symtab and
  10.strtab bytes, the target size12->452, and a finite D_800DCD23/D_8008EA00
  symbol-name permutation. All other loaded bytes, definitions and addresses
  remain unchanged. All189088 GameData bytes and720 owners are retained. Four
  image mutants fail. Production ELF SHA256:
  `05582a7f6427d2d2e0d4c0233820c19b3f8baac1eb7eb8b543134b2340fc16ce`.

These tests do not establish FCSR, fault-prefix, full-parent, collision or gameplay
acceptance. No runtime visual claim is made.

## Package, storage and continuation

The ignored bank is `conker/build/game-point-color-shade-1515e278-n148-private/`.
It freezes5279 original live inputs,4858 copies and an independently verified graph
archive. Qualified replay artifacts have separate independent copies and hashes.
The twelve public task files use prefix `game_point_color_shade_1515e278`.
Both isolated tools roots pass two fresh preinstallation tests each, with seven
equal stable reports and exact imported code/data closure. Shared tools-check
passes. Tools are committed before installing the source, target-only guards
and owner profile. The real sibling's dirty dependencies remain untouched.

The production build compiles only this owner and matches the complete predicted
ELF. Two fresh installed tests in each tools root execute the actual source and
production guest words; their five reports agree. The unchanged private image
receipt is explicitly reused separately from the fresh production comparison.
Existing duplicate-recipe warnings remain; build success is not a warning-free
claim. Conversion rows and the global layout registry remain unchanged.

Authorized storage cleanup transparently compresses completed older build banks.
Its before/after audit verifies all143742 selected files by SHA256, size, mtime
and membership, retains both current evidence banks and leaves Git state unchanged.
No paths or evidence are deleted or moved.

Graphify's fail-closed retention check and scoped AST refresh cover32 current C
definitions, the three retained GLOBAL_ASM references and the task modules. Every
prior graph ID must be retained. This is scoped extraction, not a full-corpus
refresh. Exact commits, final graph counts, committed replay evidence and drift
controls are recorded in `final-checkpoint.json` and continuation audit receipts.

The 90% goal remains active. The unresolved `func_1500B8F4` interpolation family
stays private and uncredited. Continue the unmatched Game queue after this bank.
Codex made zero Claude calls. The host path contains archived outputs without
a root Git/CMake project; its archived target reference was inspected read-only.
Host transfer/runtime remains unqualified. No host or frozen Release was edited,
built or launched.
