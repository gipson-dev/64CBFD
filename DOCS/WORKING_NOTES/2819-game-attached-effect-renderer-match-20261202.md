# 2819 - Attached-effect renderer guarded C match

Accepted 2026-12-02. `func_15155CFC`, in `generated_182C30`, now contains its
complete semantic SDK C renderer. Its **127 words / 508 bytes** match retail in
the original **104-byte frame**. **123 words emit directly**; four checked
expected-word/relocation guards normalize one private heading spill/reload pair
and two independent scheduled instructions. There are no insertions or omissions.

Production: **4,794/5,525 (86.77%) total**, Game **4,121/4,852 (84.93%)**.
Init remains 492/492 and Debugger 181/181. Zero address drift, 731 different;
**179 more matches to 4,973/5,525 for 90%**. Converted rows, denominator and
converted-byte statistics are unchanged. The broader 90% goal remains active.

## Registration and recovered behavior

Original VA `15155CFC..15155EF8`, prepared `1831AC..1833A8`, SHA-256
4876037c33257942b0ba7cd580d57e6dd506f0532612ddadc50b97f2c7940511.
There are no direct Game JAL references and one aligned function-pointer literal,
at prepared `230FB0` / VA `8008C4F0`. It is draw slot +8 of resource type
**0x50 / 80** in the 52-byte `D_8008B4A8` descriptor table. The original
31-word constructor `func_15155780` allocates the same type and 0xA0-byte owner.

The measured ABI is
`Gfx *func_15155CFC(Gfx *, AttachedEffect15155CFC *, s16)`.
Both draw windows in the original 348-word `func_151674F8` dispatcher pass the
same owner pointer and consume the returned cursor. The dispatcher explicitly
sign-extends the low halfword of its view register. A high-register-bit test
initially expected the full raw view word; the original caller showed that the
fixture needed this narrowing. No caller source or shared-header repair is needed.

The 160-byte owner has actor slot/state/phase bytes at +0x10/+0x11/+0x12,
two 64-byte matrices at +0x18, and height at +0x98. The routine reads state and
actor slot once before testing states 1 or 3. Other states return the original
graphics cursor. The active path caches the selected actor pointer (0x32C stride),
an 85.0 height offset for actor kind 5, and the signed-view player's heading
(0x9A0 stride, field +0x380) before either drawing helper.

`func_15096934` appends the existing setup display list, advances the cursor by
eight bytes and clears its render-state byte. The phase byte is then read live
for `func_15048A40`. After that helper, the routine reads live actor coordinates,
owner height and current frame. `func_15043D90` receives zero X/Z rotation, the
cached heading, scale 2.25 in all three axes, actor X/Z and this ordered height:

`wave * 15 + (((actorY + 160) + cachedHeightOffset) + ownerHeight)`.

SDK macros append four commands: load the current model-view matrix without
pushing, clear `G_ZBUFFER`, submit the display list obtained through the live
double pointer `D_800E03E0`, then restore `G_ZBUFFER`. The frame index is reloaded
after matrix construction; it is not reused from the earlier destination choice.
The active path returns the setup helper's cursor plus 32 bytes, for a total
40-byte advance when the original setup helper is connected.

## Four-word normalization and evidence

The raw C heading home is SP+0x58; retail uses SP+0x5C. Both store/reload sites
move together, the home never escapes, and the frame and saved registers already
match. The other two guards exchange a frame-byte load with a zero-to-F14 move.
Their relocation moves with the load. Every other public access, helper argument,
FP operation/operand, branch predicate and cursor result remains in retail order.

- Five symbolic branch paths pass with independent values for every ordered
  public read. Providers may change public memory and volatile state. No public
  nonaliasing assumption is needed; saved GPRs, all saved FPRs, SP and entry RA
  are checked. Six instruction/binding controls reject defects. Scope is ordinary
  valid storage and nontrapping FP, without MMIO, asynchronous-memory or portable
  fault-prefix claims.
- **704 guest cases / 2,816 executions** pass across original, raw C, generic
  padding and generated padding. All 127 retail words are reached, including
  all 256 state and phase bytes, signed views/high register bits, both frame
  slots, all eight helper-mutation masks, exact public access traces and returns.
  Both original dispatcher windows pass six cases / 24 executions. Two additional
  output/actor or output/matrix alias cases pass at emitted-instruction level.
- **2,112 executions of the actual C** pass SDK32 GCC O0/O2/O3 with UBSan,
  strict aliasing and no inlining. Every native fixture is checked against the
  original ISA. All owner, selected actor, output and relevant global bytes
  agree. Six deliberate C errors fail. Native storage and view indices are valid.
- **512 connected cases / 2,048 executions** run the original setup, cosine,
  sine and matrix-builder instruction bodies. All 256 cosine phases agree with
  an independent lookup-table reference. All 114 reachable helper words are
  visited; three zero alignment words in the setup slot are unreachable. The
  matrix builder's complete 16-float result is checked independently, including
  nine scale operations and three translation stores. Euler construction and
  final fixed-point packing remain bounded providers; dummy packed output is
  not presented as a rendering or gameplay acceptance claim.
- Both complete padders equal an independent original-assembly replacement,
  byte for byte. All eight raw and padded neighbors, literal pools and every
  historical guard are unchanged. Both stale-expected-word controls fail.
- The actual three-stage stock O2/g3/mips2/o32 owner recipe passes. Every raw
  object byte is explained, including 38 source-record timestamps. Sixteen real
  GNU links exercise 13 relocation sites, including ten HI/LO sites and carry
  boundaries.
- The independent original-ASM and actual-C full images are identical. Exactly
  441 baseline bytes change: 411 target-code and 30 metadata bytes. The sole
  definition change is target size 12 to 508. Five symbol-order positions and
  the string permutation are derived from the independent assembly link.
  There is no ELF growth or comparison exclusion. Protected Game data remains
  189,088 bytes across 720 owners, SHA-256
  0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670.
- Primary and isolated tools copies pass four fresh preinstall tests with nine
  identical reports, then four installed tests with six identical reports.
  Selected-root imports/data are fingerprinted with no dependency extensions.
  Shared tools-check passes. Historical neighbor receipts are not called fresh.

Source SHA-256: ce5c5a00f18c25992a0e7189433d07920da79ec9891e7d5e3f678533b79db196.
Raw owner: d33cb125f80a0e49b1bbc1b12e801085cdfff1a1182f2c7567cdb11dbd229476.
Padded owner: a0b3f3d648fad7fa2278d5b6ab3beedc5861f210ea02c3a104206237cb4abac5.
Strict predicted/production ELF: 42091e7961de376d1e9c1421bea93f3f57e9cc7eae3150b89ec3f84b5a64e7cf.
Tools commit: 76a11d358fa1d3c49f6c27e7c85a79c9870e0e96.

Evidence: `conker/build/game-attached-effect-renderer-15155cfc-n169-private/`.
The frozen baseline has 5,594 inputs and 5,176 copied snapshots. A missing
original owner-ASM copy was added and verified without changing prior pins.
The 53 qualified artifacts and 14 public task files are separately fingerprinted.
Old banks and the dirty sibling tools checkout are preserved. Graphify retains
all prior IDs through scoped AST reconciliation, not full-corpus extraction.
README changes are aggregate rows and verification date only. No host edits,
builds or launches; Release stays frozen. Claude calls 0. Continue with the
adjacent resource updater `func_1515589C` while pursuing 90%.
