# Transformed vertex quad match

Date: 2026-12-14. Consumer baseline `07180abe096d8be15d7ccdcaf7f60e71aaf32a51`;
tools baseline `e960f8b2554c864d2d50473f3d04bd1999bb985e`.

`func_150CD59C` replaces its zero-return placeholder with the transformed
four-vertex builder in `conker/src/game/generated_FA360.c`. All **151 words /
604 bytes** match retail, VA **0x150CD59C..0x150CD7F8**, ROM
**0xFAA4C..0xFACA8**, with the original **216-byte frame**. Semantic C emits
**95 words directly**; **56 relocation-aware expected-word guards** derive
three closed schedules and the actor-to-loop saved-register lifetime. This
is a guarded match, with no inserted, omitted or alignment words.

Fresh ordinary production recount: **4,986 / 5,527 (90.21%)** total,
**4,313 / 4,854 (88.85%)** Game, Init 492/492, Debugger 181/181. Drift is
zero; 541 functions remain different. Conversion rows and denominators stay
fixed. The active 95% threshold is 5,251: **265 further matches** are needed.

## Recovered behavior and API

The actual callback is `Vtx *(void *, s16)`, slot17 of the original 39-entry
`D_80089E1C` table. The owner view retains all 336 bytes and names half width,
half height, position, rotations, velocity, the four template vertices,
four cached view buffers and the floating motion gate at +0x114. Unknown
members remain retained byte ranges. No shared declaration or compiler profile
changes. The constructor and adjacent tick function remain placeholders.

The buffer provider selects the view cache and active half of a double buffer.
The routine captures the first returned pointer; allocation failure returns
NULL. A fresh buffer receives two separately reloaded 64-byte template copies.
It constructs four signed XY corners, builds the rotation matrix, reloads
translation and conditionally adds velocity when the motion gate is negative.
Each transformed point is truncated through s32 into the vertex's three s16
coordinates. Flags clear; template UV and colour bytes remain. It returns the
captured first pointer, preserving later cursor redirection independently.

## Scheduling derivation and complete image

The first normalization derives two mutually exclusive zero initializations
and their common width load from the existing source instructions. The second
moves the counter's clear past the actor's last use, derives the original
false-branch annul and clones the clear into the true path. The third exchanges
S0/S1 only inside the closed loop and moves the byte-counter commit into the
loop branch delay while its prior cursor store executes before the branch.
Every memory event retains its order. These are explicit scheduling changes;
they are not described as a pure register permutation. Physical stack homes,
all entry/exit saves, floating arithmetic order and symbol bindings stay fixed.

Both generated and layout padders agree. Independent original substitution
produces the identical complete padded owner. All four raw/padded neighbors,
seven old owner guards, all old CSV bytes, Makefile and compiler flags remain
fixed. The global CSV receives only 56 target rows. After that scope proof,
installation retains its original timestamp; the fresh source forces its
sole owner, whose applicable guards changed.

Private and ordinary production Make each pass the unchanged three-stage
route with one IDO compile in the accepted run. All **1,455 objects** are
audited: **1,454 other whole objects** and **5,947 other named functions**
remain fixed. The complete ELF equals an independent original-substitution
link and a byte-for-byte prediction: **449 changed bytes, 447 code and two
size-metadata bytes**, zero symbol permutations, growth or exclusions. Five
predictor controls reject unrelated changes. All **189,088 protected bytes /
720 owners** remain exact. Ordinary Make is ready with zero further compiles.

## Qualification evidence and its boundaries

- Symbolic: eight allocation/freshness/motion combinations visit all 151 words
  of original and raw streams. Hash-consed ordered floating results and status
  are parameters, not hardware emulation. Complete final GPR/FPR/FCSR/HI/LO,
  physical private stack, public memory, access order, helper arguments and
  effects agree. Helpers preserve saved registers and do not depend on
  unpassed live S0/S1; retained cursor/fresh outputs may change. Seven controls
  reject concrete ABI, arithmetic, loop and return defects. Raw interrupted
  private state and hardware traps are outside that proof.
- Guest: **1,884 cases / 5,652 runs**, all 151 root words; independent public
  memory, calls, complete helper snapshots, ordered FP/FCSR and return checks.
  Raw memory and access order agree; original/padded complete machine states
  agree literally. **799 access cuts / 2,397 runs** qualify literal padded
  fault prefixes. All256 freshness bytes, signed views and four rounding
  modes are covered; aliases and private-home changes are guest-only.
- Connected original helpers: all 52 buffer-provider, 11 memcpy, 40 point and
  83 matrix instructions execute. Eight separate NULL-fresh-pointer helper
  probes cover its optional fallback, which the root never requests. Six trig
  calls use bounded leaf providers; their full implementations and R4300
  hardware exception behavior are not qualified.
- Native32: **998 guest-checked vectors / 5,988 direct and registered entries**,
  four source translation units, O0/O2-LTO/O3-LTO, strict aliasing, UBSan and
  fatal LTO type checks. Complete512-byte actors, both 320-byte buffers and every
  helper snapshot agree with explicit pointer representation handling. All
  four rounding modes, valid views and finite s32 conversions are used.
  Seven C controls fail explicitly in all three profiles (21 runs).
- Actual caller: **512 cases / 1,536 runs** execute all 26 original words from
  `func_1513DB00` at0x1513DC00 through its NULL/free-cache path or nonnull
  boundary0x1513DC68. Slot17, signed-view forwarding, stored return, optional
  free and cache clear agree. Two wrong-slot controls fail. Its complete
  295-word parent and39-entry table are pinned; a fresh whole-parent execution
  or restoration of that parent's C is not claimed.
- Interfaces: 12 GNU links across four independent carry layouts, two quiet
  SDK compilations and52 effective ABI/member/offset rejections.
- Both embedded and independent tools namespaces pass nine focused tests,
  seven fresh roles and two fresh IDO compiles each. Fresh post-install image
  and input gates reuse those cold semantic receipts explicitly. Shared tool
  checks pass; 10,995 unchanged helpers/fixtures are freshly fingerprinted.

Failed local fixtures remain retained: unbound/bound symbolic comparison,
symbolic byte narrowing, an overbroad O32 home-writing trig provider, the
optional-buffer expected result, a native Python syntax typo, the first raw
capture reading the old padded output instead of `.compact`, and a sibling
replay started before its overlay finished. Corrections change validation
fixtures, not production C. The accepted Make rerun captures `.compact`
before assembler execution. No routine Claude call is used for this target.

Source SHA-256: `62b3c63a27930736f2141d573de94c7674eda35023d7d0ecf70dca44fc0f46d7`.
Padded owner SHA-256: `0080c784d64c6d32f2fa4771c0be9caa2be4d7ca1cb54a1f91176c679647ef71`.
ELF SHA-256: `3ca280fd83c96a0b6f0db166bf12584358a88048cd7e393a2c793ac2e9dafe84`.
Read-back private bank: `390f13f81278dbb69d5719684f48840aa3a6956c0c34141bce7460b8c7b9e6af`.

## Deferred screen, storage and continuation

The prior N384 screen of `func_15198570` remains private and uncredited. None
of fourteen bounded O2 forms satisfies the original151-word/frame 160 shape;
the nearest named-role form has 146 words/frame 160. An O1 probe changes 44
neighbors; a no-constant-register probe changes 12. Both are rejected. One
bounded Claude advisory's proposed scalar alias was independently disproved:
the array and scalar views emit identical whole-owner text. No source, guard,
profile or shared-header changes were installed for that target. Its checked
private bank `9ff75924964e415a9aceafba31a79a61021aabc2534e67093f60d22b35b3e2e1`
and `CURRENT_STAGE.md` remain protected.

The requested old-build cleanup reclaimed approximately 17 GiB earlier in this
continuation, plus411,302,084 bytes through verified compression of sealed N380
outputs. Active candidates, frozen baselines and banks remain. The real sibling
tools checkout's 358 dirty states, all seven formal private holds, C declaration
deferrals and 27-function ASM audit remain preserved. The host scene's sampled
routine is an empty stub; active build provenance is unestablished. Release,
saves and host files are unchanged. No gameplay, rendering or hardware claim.

Scoped Graphify refresh retains all 106,615 prior IDs and 33 N327 annotations,
covering the five owner definitions and 11 task AST files. The prior fail-closed
full-update receipt is reused explicitly; this is not full-corpus extraction.
Commit tools before the consumer; keep both commits local. Root README gets
only its two aggregate status rows.

- [x] Qualify, bank, adopt and recount the transformed vertex quad.
- [ ] Continue ordinary Game matching toward 95%; preserve N384 and all holds.
