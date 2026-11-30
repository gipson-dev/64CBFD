# Transformed actor quad vertices direct byte match - 2026-11-30

Accepted production is **4,756 / 5,527 (86.05%) total**, **4,083 / 4,854
(84.12%) Game**, Init **492/492**, Debugger **181/181**, zero drift and **771
different**. One additional C function matches; all conversion rows and
denominators are unchanged. **219 more** reach 90% at **4,975/5,527**. The wider
goal remains active. Tools packet is committed at `6345ec38bcfbb798aaf16a99c4ca0e3bb9e752c8`.
Its original qualification commit `e680cd2` precedes body installation; the
later manifest records the final EOF-only source normalization.

`func_150AE36C` in `conker/src/game/generated_DAFA0.c` replaces its zero-return
placeholder with the complete transformed, view-aligned vertex quad callback.
VA `0x150AE36C..0x150AE5AC`, ROM `0xDB81C..0xDBA5C`: **144 body words**, one
separate alignment NOP in its 145-word retail slot, original **168-byte frame**,
S0/RA lifetime and O2/g3/mips2/o32 profile. **All 144 words emit directly from C**;
there are zero guards, insertions or omissions. All 688 words of the complete
owner now equal retail, including its two handwritten assembly routines.
Those handwritten routines receive no additional C matching credit.

The supported ABI is **`Vtx *(u8 *actor, s16 view)`**. The only aligned literal
pointer is `D_80089E1C[21]`, VA `0x80089E70`, ROM `0x22E930`, in the 39-entry
vertex callback table. There are no aligned JALs. The actual 13-word caller
window supplies the actor in the JALR delay at `0x1513DC24`, sign-extends the
view, saves the returned pointer and branches on null at `0x1513DC30`.
This qualifies the window and pointer consumer, not the entire 295-word parent.

The callback asks `func_151D5D60` for 64 bytes using cache slots at actor+0x100.
It captures the first pointer, returns null on failure, and on a fresh bank
copies the 64-byte actor+0xC0 template into both cached pages. The cache slot is
reloaded for the second copy. A partial transform view at actor+0x160 exposes
scaleXZ/+0x18, scaleY/+0x1C, three orientation values/+0x20..28 and translation
at+0x38..40. These eight values go to the nine-argument matrix builder
`func_15142914`. The seven-argument `func_150A7960` then transforms the live actor
position at+0x34/+0x38/+0x3C into three local outputs.

Two live view-axis arrays, `D_800DD1E8` and `D_800DD1D8`, scale the actor's
reloaded width at+0x2C. All four vertex flags are cleared before paired
coordinate stores. The lower vertices use transformed Y; the upper pair adds
the late actor height at+0x30. Signed32 truncation precedes narrowing to each
16-bit coordinate. Template UV/color and all other bytes retain their original
values. Returning the captured first pointer remains distinct from returning
the current cursor when an escaped output parameter is changed by a helper.

The matrix workspace contains a semantic 4x4 float matrix followed by **eight
unwritten bytes**. Keeping those bytes restores matrix SP+0x44, fresh byte
SP+0x43, transformed XYZ at SP+0x8C/+0x90/+0x94 and captured/current pointers at
SP+0xA0/+0xA4. Nothing initializes the retained tail. The initial plain C body
had the right word count and frame but mismatched local homes; those rejected
probes remain private. Reversing the explicit multiply operand spelling also
recovers retail's two floating operand orders without guards.

Acceptance evidence:

- Complete raw and both padded owners preserve all **four neighbors**, including
  the 484-word interpreter, six-word unwind and47-word oscillator. Independent
  original target assembly equals all 144 C words and relocations. The complete
  688-word padded owner binds literally to ROM. Generic and generated padders
  agree in text, relocations and extents; their pre-existing jump-label symbol
  distinction is accounted for. Pools are unchanged and empty.
- The actual five-stage Make recipe preprocesses, compiles, postprocesses, pads
  and assembles the complete owner. The only private redirect is the source
  path; production automatically discovers its existing GLOBAL_ASM entries.
- **1,736 independent guest cases / 6,944 executions**, all 144 words, four
  rounding modes, exceptional/subnormal values under the bounded FP model,
  all 256 padding patterns, helper mutations, fresh/failure outcomes, view
  narrowing, cache reloads, output overlaps and escaped cursor changes.
  **625 access-cut triplets** agree in complete literal private state; eight
  effective instruction controls are rejected. Private-home corruption and
  overlapping typed objects are guest-only, not portable C guarantees.
- **128 actual caller-window cases / 512 executions**, real39-entry registry,
  signed views, pointer returns and null/non-null branch consumers. Two
  effective caller controls reject an unsigned view and inverted branch.
- **256 connected cases / 1,024 executions** run the original 40-word transform
  under every modeled rounding mode, with original 52-word buffer backend and
  11-word copy combinations. All 40 transform words are reached. The matrix
  builder remains a typed opaque provider; hardware FCSR and whole-renderer
  acceptance are not claimed.
- SDK32 exact source, separate target/caller/provider translation units,
  O0/O2/O3, binary32 SSE, strict aliasing, LTO ABI checks and trapping UBSan:
  **334 cases per wrapper/profile / 2,004 calls**. Two wrappers cover direct and
  typed registry calls. All public actor, two buffer, two context and view-axis
  bytes are compared. Legitimate escaped-cursor mutation is exercised, and
  seven compiled source regressions are rejected. Native cases use defined
  finite inputs and valid view indices; private-home/overlap cases stay guest-only.
- **Sixteen GNU links** qualify entry rebases and view-axis signed HI/LO seams,
  preserving every relative data binding across the complete mixed owner.
- Independent original-assembly and proposed-C full links agree. A separate
  predictor reconstructs **every ELF byte with zero exclusions**, replacing the
  original 580-byte slot and updating only the function extent from 12 to 576.
  The ELF size, section geometry, symbols/string order and all other definitions
  remain unchanged. **421 bytes change: 419 code bytes plus two extent bytes**.
  Protected 189,088 Game data bytes across 720 owners remain exact. The guard CSV,
  original ASM, layout, profiles and conversion rows are unchanged.
- Four fresh preinstall tests and three installed tests pass in each selected
  tools root. Code/data closures and printed reports agree without exclusions;
  shared `make tools-check` passes. All changed production objects are audited;
  only this owner rebuilds. Frozen bank: 4,980 inputs /4,551 immutable copies.

Source SHA-256:
`3fbb129b8e53e125e5c92b4ba318b946b7939a6def01f3b70f1926b74b6dbc6f`.
Padded owner:
`7f2819ab9b1659fffec0bccc808db55ce1226e3a1f376d543616245403a6bb86`.
Strict ELF:
`4781319cc6172c048df66b9e14d741b506a4e0b58c9f9a44cee8ea5dd0ff0fd4`.
Detailed receipts stay in ignored
`conker/build/game-actor-quad-vertices-150ae36c-private/`.

The final source removes exactly one extra blank line at EOF from the frozen
qualified source. All preceding bytes and the entire function body are
identical; the original qualified snapshot remains unchanged. The final
production rebuild and installed native checks cover the normalized file.

Graphify uses a scoped current-AST refresh with retained historical IDs and
preserved neighbor qualification. The root README receives aggregate rows only.
The real dirty tools sibling is preserved; no host-port or frozen Release work
is performed. Claude calls: 0. Commits are local, with no push.

Next: qualify `func_150A6760` from the committed bank. Keep `func_1514EECC`
parked and continue toward the full 90% goal.
