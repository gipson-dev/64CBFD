# Extended point-effect configuration natural match - 2026-12-13

`func_1513A24C` replaces its zero-return placeholder in
`conker/src/game_161520.c`. All **144 words / 576 bytes** emit naturally,
including the original **176-byte frame**, every word and symbolic binding.
VA `0x1513A24C..0x1513A48C`, ROM `0x1676FC..0x16793C`. There are **zero
new guards**, inserted/omitted words, alignment words, pools, compiler-profile
changes or shared-header edits. All **63 main raw neighbors**, **64 padded
neighbors** and **63 previous owner guards** stay fixed.

The fresh production result is **4,982 / 5,527 (90.14%)**, Game
**4,309 / 4,854 (88.77%)**, Init **492 / 492**, Debugger **181 / 181**,
zero address drift and **545** different C functions. Active **95%** needs
5,251 matches, **269 more**. The conversion rows and denominator stay fixed.
The existing provider and callers receive no new C credit.

## Recovered record and argument boundaries

The eleven-argument interface is `void(Position161520 *, s32 *, f32 *, s32,
f32, u8, u8, u8 *, void *, u8, s32)`: position, selector table, scale table,
limit, scalar scale, effect kind, identity byte, actor, opaque transform,
channel byte and full context word. It copies three position words into a
68-byte configuration, sets count40/range0, angle0/range255, pitch-64/range12,
speed13/range5, lifetime480/range240 and mutable vertical/spread globals.
The two scalar components are multiplied by the supplied scale, preserving
the original sign of zero. Alternate chance starts at one; identity is a byte.

Kind13 substitutes pitch-46/range20, speed15/range8 and three alternate
globals. Kind19 clears alternate chance only at level60. Kind1 copies the
eight-byte table at `D_800A4258`, reads actor byte `+0x128`, clamps it to
0..3, and sets the modifier's unsigned halfword selection, command6 and
word3. The 12-byte modifier starts with word4 for every kind. The signed
variant is one for kind1 and minus one otherwise.

The fifteen-argument `func_1515080C` call receives configuration, selector
table, scale table, limit, modifier, size12, command6, mode1, signed-byte
variant, transform, float5, active1, the late boolean of `D_800BE616`, channel
and context. `func_15133E3C(0, 0x45)` follows regardless of provider result.
The root returns void; no particular V0 value is promised to callers.

Modifier bytes beyond its first word remain unset outside kind1. Its padding
byte7 and configuration padding65..67 remain unspecified in portable C.
Guest checks preserve and inspect the original seeded object representations;
native providers inspect only initialized bytes. No fabricated initialization
or private stack padding was introduced.

## Natural source shape and owner build

The original source shape uses double literals `1.0` and `0.0` followed by
the genuine scalar updates. The f-suffixed probe was folded by IDO, losing
the original negative-zero product. Ordering the actual identity and constant
assignments recovers all GP/FP roles. Initializing the table inside its case
recovers its instruction schedule; declaring the selector after that table
recovers its exact SP+0x54 home. The final complete routine needs no normalizer.
Rejected scalar, declaration, switch-order and literal-array probes remain
private. An early switch-search probe accidentally selected a different
private function and was rejected; production was unchanged throughout screening.

The owner retains its special **six-stage / two-IDO** build: ASM preprocessing,
main O2/g3 compilation, ASM postprocessing, unchanged actor-point-effect
translation unit, C padding with the existing `func_15138BC0` override, then
GNU assembly. The complete actual C-padded owner equals an independent
original-body substitution. A lossless single-function view, checked against
every original raw byte and relocation, also passes the generated slice
padder with its independently empty target guard set. A generated full-owner
audit is not claimed. The effects object's output paths change only audited
nonallocated ECOFF debug data; every runtime section, function and binding
remains fixed, and the final padded owner has no debug payload.

## Validation and limits

Independent guest checks pass **1,264 cases / 3,792 raw, original and natural
runs**, visiting all **144** words. They cover all256 kind, identity, actor
index, channel and enable byte values; selector boundaries3/4/255; level60;
signed zeros, subnormals and finite scale extremes; copied raw position/global
float representations; effectful providers; and saved O32 state. Scalar
arithmetic is finite binary32/RNE without an FCSR or hardware trap model.

SDK32 native tests pass **1,264 freshly guest-checked vectors / 7,584 direct
or indirect entries**, four translation units, O0/O2-LTO/O3-LTO, strict
aliases, trapping UBSan and fatal LTO type mismatches. Ten effective source
controls fail. Four quiet definition compiles and **76 hard API/layout
rejections** check the real root and existing command definitions. Every public
byte and canary is checked; native aliases with separate globals and deliberate
guest incoming-home writes are excluded. The vector stream has SHA-256
`078edf9433f896fd4ea65fed573a9a780998a20277b3813b234fc15119022689`.

Sixteen GNU links cover four low-half layouts0/7FFC/8000/FFF8, with the
genuine four-byte entry alignment. **858 literal access-cut sets / 2,574
runs** preserve complete original/raw/natural guest state. Portable C fault
semantics are not claimed. The initial link fixture incorrectly assumed a
16-byte-aligned entry; the corrected link explicitly retains the retail entry.

Connected execution passes **160 provider cases / 480 runs**, including
allocation failure, zero count, positive1/3/4/5-particle paths and **32**
nonempty modifier-copy cases. The complete original 324-word provider is
pinned; these paths visit **313** words. All **18** original command words
execute and its existing canonical body stays exact. External allocation,
RNG, vector and constructor contracts are bounded fixtures. This does not
recover the provider's still-placeholder C body or establish graphics/gameplay.

Both full caller bodies are frozen: `func_15136C3C`197words/frame184 and
`func_1513783C`266words/frame224. The actual aligned JAL sites are ROM164200
and164E6C; no aligned tail jump, pointer literal or bounded17-word address
materialization is found. Arbitrary computed use is unresolved. Executed
setup windows are VA15136CA8..15136D5C (**45 words**) and
15137950..151379C4 (**29 words**), **160 cases / 480 runs**, with120 root
entries. They check all eleven incoming words and skip/count/table-pointer
paths. The first caller can subtract two from the count without shifting its
selector pointer; the second shifts that pointer by eight. Complete caller
execution is not claimed.

All early fixture failures are preserved: the constructor takes the transform
pointer while the signed variant travels in its private byte record; named
caller return boundaries require owned markers that stop before dispatch;
decoder fetch-attempt visits do not imply instruction execution. The native
omitted-command control correctly reaches its distinct exit92 gate. The SDK
summary print error happened after its successful receipt; logs were checked
and cold replays use the corrected printer. None changed production C.

Both final tools copies pass **eight tests / six fresh roles / four fresh
IDO calls** each. An initial copied image-check path named a nonexistent
earlier ELF; all semantic roles had passed. All eleven original package files
are retained independently, and both complete suites were rerun after fixing
only that path and seal metadata. The final seal is `task-seal-v34.json`.
Shared checks pass with **10,951** prior helper/fixture hashes. The independent
sibling overlay preserves2,972 matching copies,8,152 frozen links and all358
real sibling dirty states. Routine Claude calls are zero.

## Complete image, production and checkpoint

Private actual Make, the independent original-substitution link and complete
prediction agree: **517 changed bytes**, **447 code / 70 metadata**, including
six exact named-symbol permutations. Growth and exclusions are zero. All
**1,455** recorded objects, the other **1,454** whole objects, **5,947** other
named functions and **189,088 protected bytes / 720 owners** are audited.
After read-back banking and output detachment, ordinary production performs
exactly **two planned IDO calls**, no forced old targets, in
**71.0 seconds** and reproduces the complete predicted ELF,
map and conversion rows. Ready compiler work is zero.

Selected source SHA-256: `bd2959db995f2d668b5f2735f4e1f2b77b78c176f24c3981637eae41c6987f51`.
Padded owner SHA-256: `26879bb04482d1f3758e74c6223f16c82dc829b744b01d6b7b339825d8119a08`.
Production ELF SHA-256: `b0ab690afac395ed14cb4d740c613eacd09ee164ab4e1abdc893862437688e3d`.
Read-back private bank SHA-256: `734cea1d4cc56444d8c097d6940a00bce2ae5a7e0e2ef7c2bd407286f833097c`.
The final committed bank records production, documentation, both tools and graph.
The scoped AST refresh retains every prior graph ID and all33 N327 annotations;
full-corpus extraction is not claimed. README changes only two aggregate rows.
Host active-build provenance is unestablished; sampled source, frozen Release
and saves are unchanged. All seven private holds, C deferrals and the27-function
original ASM boundary audit remain open.

- [x] Qualify, bank, adopt and recount `func_1513A24C`.
- [x] Qualified `func_1509EFF0`; see [Note3023](3023-game-script-sound-dispatcher-natural-match-20261213.md). Active95% continues.
- [ ] Continue private holds, C deferrals and the original ASM boundary audit.
