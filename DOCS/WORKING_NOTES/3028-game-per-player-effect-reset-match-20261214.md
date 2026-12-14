# Per-player effect reset match

Date: 2026-12-14. Consumer baseline `bfb60633dc6ffb3876209f3e97dacdb71e2289f2`;
tools baseline `7288df4b17783710bd902ab56455707fddd27046`.

`func_150006E0` replaces its zero-return placeholder with the per-player effect
and palette-state reset in `conker/src/game_2D4B0.c`. Its **150-word body,
two retail alignment words and original 48-byte frame** match the entire
152-word / 608-byte slot, VA **0x150006E0..0x15000940**, ROM
**0x2DB90..0x2DDF0**. **136 words are unguarded**; 14 expected-word rows cover
ten scratch-register words and four relocation-alias rows. Before applying
those guards, 140 bound raw words are literal; two alias rows change only
relocation names. There is no insertion or omission of a C instruction.

Fresh ordinary production recount: **4,988 / 5,527 (90.25%)** total,
**4,315 / 4,854 (88.90%)** Game, Init 492/492 and Debugger 181/181. Drift is
zero; 539 functions remain different. Conversion rows and denominators stay
fixed. The active 95% threshold is 5,251: **263 further matches** are needed.

## Recovered behavior and interfaces

The actual interface is `void func_150006E0(s32 category)`. The category reaches
`func_15000940(s32)` unchanged; the original helper stores that incoming word
even though its recovered C names it unused. The reset captures both unsigned
16-bit values from `D_800B0DF0`, converts them to floats and stores the original
`100.0f - near` result before that helper runs.

It clears two four-by-three byte tables, clears two three-byte tables, writes
the two 255 sentinels and mode11, allocates one handle per signed player index,
and reloads the count and mode around every allocation call. It fills the two
six-byte channel masks per player in the original interleaved order, writes
the -1.0 markers in the 12-byte and eight-byte records and clears the final
status bytes. Negative counts skip the per-player loops. Provider changes to
the count and mode affect the remaining work exactly as in retail.

The allocator's existing API is **`u8 *func_1515D480(s32)`**. Its pointer result
is explicitly cast to the existing SDK32 s32 handle array. The source retains
the existing shared struct104, struct17, struct200 and array declarations.
Only the target's placeholder declaration, body, local helper prototypes and
superseded commented draft change; all three other owner functions stay fixed.

## Guard derivation and relocation order

Two scratch ranges use closed bijections: words115..126 exchange registers
9/12 and10/13; words132..135 exchange11/14 and12/15. Every mapped read follows
its definition. The values have no observable live-in or live-out, and the
loop bodies subsequently use the common v0/v1/at/f0 values. The induction
permits arbitrary data and ordered memory, FP and ABI effects. Physical stack
homes, all saves/restores, memory event order and branch/delay structure stay
fixed. Raw interrupted or final caller-clobbered physical-register identity
is not claimed. Eight deliberate transport controls are rejected.

The array ends have fixed layout aliases: `D_800D9B78 + 12 == D_800D9B84`
and `D_800D9B88 + 3 == D_800D9B8B`. Four guarded HI/LO rows canonicalize those
end labels and low addends; the conventional typed C loops remain intact.
Five independent GNU layouts transport each alias group together, including
carry crossings. All **15 linked images** agree with the object-order binder;
raw register transport yields the complete original and padded bodies.

The older shared test binder sorts relocation offsets, which loses IDO's
recorded pairing when a symbol is reused with two addends. The carry audit
exposed that fixture limitation. The focused binder preserves ELF relocation
table order and agrees with GNU in every layout. The shared helper stays
unchanged; a sorted-binder result is not substituted for a GNU-linked result.

Both padders agree on every function payload and binding. The complete padded
owner equals independent substitution of the original function. All three
raw/padded neighbors, pools and every old guard CSV byte stay fixed. The CSV
gains only 14 target rows. After scope qualification, installation retains its
original timestamp and the fresh source forces its sole owner rebuild.

## Qualification and complete-image evidence

- Guest: **1,440 cases / 4,320 runs**, all 144 reachable root words, four
  rounding modes, every mutated mode byte, signed negative and all valid player
  counts, pointer-handle bit patterns, helper count/mode changes and complete
  state/header/control/output memory and helper snapshots. The six unreachable
  unsigned-conversion correction words are separately proven static and exact;
  both retail alignment words remain. Original/padded complete literal private
  states agree. Raw memory, access order, calls and FP/FCSR agree.
- **392 access cuts / 1,176 runs** qualify literal original/padded fault
  prefixes. Guest-only incoming-home mutation remains separate from native C.
  Seven semantic controls reject signed loads, wrong clears, modes, bounds,
  handle slots, strides and the final flag.
- Connected original helpers execute all **95 palette-helper instructions**
  in its 96-word slot and all **21 allocation-wrapper words**. The allocator
  and bzero are bounded providers. The palette selector tables are read from
  the pinned original ELF. No allocator implementation or hardware acceptance
  is inferred from these protocol checks.
- Native32: **239 guest-checked vectors / 1,434 direct and indirect entries**,
  four translation units, O0/O2-LTO/O3-LTO, SDK32, strict aliasing, UBSan, fatal
  LTO type checks and all four rounding modes. Full **1,580-byte state** and
  every helper snapshot agree, including all retained padding bytes and
  opaque guest pointer-handle bits. No output bytes are excluded. Eight C
  controls fail explicitly in all three profiles (24 runs); two quiet SDK
  compiles and 62 type/size/offset rejection checks pass.
- Actual callers: **576 cases / 1,728 runs** execute the five-word original
  `func_15007B3C` window and four-word `func_1501A220` window. Both delay-slot
  category loads, ignored void result, following zero argument or count reload
  and full original/padded window states agree. Two wrong-category controls
  fail. The complete 426-word and 95-word parents are pinned; full-parent
  execution or restoration of the first parent's placeholder is not claimed.
- Both tools namespaces pass **nine focused tests**, seven fresh roles and two
  fresh IDO compiles each. Post-install complete-image/input checks explicitly
  reuse those cold semantic receipts. Shared checks pass and **11,020** unchanged
  helper/fixture inputs are freshly fingerprinted. Broad suites are reused.

Private and ordinary production Make each use the unchanged three-stage plain-C
route with one IDO compile. All **1,455 objects**, **1,454 other whole objects**
and **5,947 other named functions** are audited. The ELF equals the independent
original-substitution link and the complete prediction: **509 changed bytes,
507 code and two size-metadata bytes**, no growth, symbol permutations or
exclusions. Five predictor controls reject unrelated changes. All **189,088
protected bytes / 720 owners** remain exact. Ordinary Make is ready with no
further compiler work.

Retained fixture corrections include the missing original-ASM inventory for
already recovered owner functions, the fingerprint-only original ROM path,
the static second-load index and an unmapped negative stride control. The
last control now uses a mapped but incorrect positive stride. No production C
was changed to accommodate a fixture error. Failed shape/ABI/sentinel trials
remain banked; 152-body-word variants were rejected despite fitting the slot.
No Claude call was needed for this target.

Source SHA-256: `0d84e913b7bb639aa889a5577d9b0453a4ceb81721dc7f10f1aae4cb40ec201f`.
Padded owner SHA-256: `5d3760bd148ef3fc5af82c067557b051cd7f15cfed1fed67a330a4d4098d1754`.
ELF SHA-256: `101faca2997ee2ca643b2aac7817df0123b08faff996184815e83aa0cb352363`.
Read-back private bank: `ff5fff6177a9bb8913c88c5469f7ac19b0d65594d93a4e934f9c60e3b93acce5`.

## Preservation and continuation

Scoped Graphify reconciliation covers four C definitions and 11 task AST files,
retains all **106,878** old IDs and the 33 N327 annotations, and adds no credit
to existing callers or helpers. The prior fail-closed full-update receipt is
explicitly reused; no full-corpus extraction is claimed. Commit tools before
the consumer, locally. Root README receives only two aggregate status rows.

The old-build cleanup remains complete. Active baselines and evidence banks,
the real sibling tools checkout's 358 dirty states, seven formal private
holds, the private N384 screen, declaration deferrals, the 27-function ASM
audit and OLD383 junction backing remain protected. The sampled host routine
is an empty stub and its active build provenance is unestablished. Host
Release, saves and files remain frozen; no gameplay or hardware claim.

- [x] Qualify, bank, adopt and recount the per-player effect reset.
- [ ] Continue ordinary Game matching toward 95%; preserve the private holds and ASM audit.
