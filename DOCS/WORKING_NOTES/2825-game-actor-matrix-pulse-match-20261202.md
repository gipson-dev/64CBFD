# 2825 - Actor matrix pulse C match

Accepted 2026-12-02. `func_1512D070` in `generated_159940.c` replaces its
zero-return placeholder with the complete pulse-phase, amplitude and matrix
update. The **114-word /456-byte body and slot**, **184-byte frame**, saved
register lifetime and both private matrix homes match retail. **112 words emit
directly from C**; two expected-word guards swap only finite binary32 multiply
operands. No insertions, omissions, alignment tail or compiler-profile changes.

Production: **4,800/5,525 (86.88%) total**, Game **4,127/4,852 (85.06%)**.
Init remains492/492, Debugger181/181; zero address drift,725 still different.
**173 more matches to4,973/5,525 for90%.** Conversion rows and converted-byte
coverage remain unchanged. The wider90% goal stays active.

## Interface and recovered behavior

VA `1512D070..1512D238`, prepared `15A520..15A6E8`; original body SHA-256
`682550dd5955efddc9467ed178c864920ab7aaf1499dac18dd35d5d785eefd39`.
The interface is `void func_1512D070(u8 *actor)`. The source preserves the
original function name, names the two matrices and scale, and comments its
recovered role. Unknown actor fields retain the existing byte-pointer convention.

Select the target amplitude from constants D_800A36C0/C4/C8 according to
flags+0x2C bit19 and signed halfword+0x298. Advance phase+0x7B0 by
D_800A36CC times D_800BE9E4 when bit19, state+0x5F0 bit0, or state bit3
with flags unequal to0x40000 enables the pulse. Subtract D_800A36D4 once
when the phase exceeds D_800A36D0. Otherwise target amplitude is zero.
Byte+0x23C or state bit2 selects a direct amplitude store at+0x7DC; the
remaining path uses the existing spring helper with velocity+0x7D8,
delta+0x7B4, damping0.2 and D_800A36D8.

Create an identity float matrix atSP+0x38; set its first diagonal to
`2*a + (sin(phase)*a + sin(phase)*a) + 1` using one sine call and the original
binary32 operation grouping, and its second diagonal to
`a + cos(phase)*a + 1`. Convert into the fixed matrix atSP+0x78, then concatenate
in place at `D_800DC2A0[D_800BE9C0] + actor[0x23D]`. Live actor/global/table
reloads and provider mutation boundaries are retained.

All three prepared JALs are in the original760-word `func_1512C490`:
VA1512C93C/1512C9A8/1512CF9C, prepared159DEC/159E58/15A44C. Each
actual JAL delay passes savedS0 inA0; following instructions ignoreV0.
No aligned prepared-image target pointer literal was found. The current parent
remains its untouched placeholder; these windows do not qualify its complete body.

All six complete helper bodies already match production: func_150495B0
(54words), guMtxIdentF(19), func_150AD780(3, fallthrough), func_150AD78C
(70, shared internal return), guMtxF2L(115bodywords) and guMtxCatL(24).
Their original bytes and ABI roles are pinned. guMtxCatL is derived from the
retail layout and prepared ROM; asm/21D1B0.s contains underlying conversion
providers, not guMtxCatL itself. No caller/provider/header edits.

## Source shape and normalization proof

The initial source had the correct114 words but frame192 and24 word differences.
Compiler debug records separated named scalar homes from compiler temporaries.
Removing redundant integer/pointer homes together with reuse of the single scale
scalar recovered frame184 and102 direct words. Restoring commutative floating
and pointer operand order recovered112 direct words. Neither step alone was
sufficient. The selected full owner was freshly recompiled before freezing it.

At indices79/90 (offsets13C/168), raw46001382/46001282 become retail
46020382/46020282. Only the F0/F2 source operand order changes; F14/F10
destinations, MUL.S format/opcode and all relocations remain. For finite binary32
multiplicands, sign XOR, exponent sum and integer-significand product are
symmetric, so rounding and nontrapping status are preserved, including signed
zero, subnormals and overflow/underflow results. This proof excludes NaN payload
selection, enabled trap handlers, asynchronous observations and full hardware
FCSR behavior. Three wrong-destination/multiplicand/operation controls fail.
Both padders also reject a stale expected word. The previous guard bytes are
retained as an exact prefix; precisely two rows are appended.

## Qualification and practical limits

- Both complete padders equal an independent original-ASM substitution byte
  for byte. All six owner functions are present, all five raw/padded neighbors
  and literal pools stay unchanged, and there are no GLOBAL_ASM references.
- **1,156 guest cases /4,624 executions** compare original, rawC, generic and
  generated streams against an independent binary32 memory reference. All114
  instructions are reached in each stream. Public bytes, calls, private matrix
  packets and ordered accesses agree across eight helper mutation modes and
  three table alias placements, all active-byte values, flag/state gates,
  phase-wrap boundaries, signed tick values and finite provider returns.
- **72 connected cases /288 executions** execute original spring, identity,
  sine/cosine fallthrough/shared-return and fixed-converter instructions.
  Conversion uses nearest-even with finite in-range values; guMtxCatL remains
  an opaque read/copy/write provider. **48 original caller-window executions**
  check the three entry sites; **312 fault-prefix executions** qualify emitted
  access order, not portableC fault behavior or the complete surrounding parent.
- **1,084 actual typed SDK32 C cases /3,252 executions** pass atO0/O2/O3 with
  UBSan, strict aliasing and no inlining. Static assertions bind actor/Mtx layout,
  widths, offsets and signature. All2,304 actor bytes,1,024 matrix-bank bytes,
  constants, ticks, page, four table pointers, call arguments and packet hashes
  are checked. The actual recovered spring C body executes. Six defective C
  variants fail. Native identity/convert/concatenate fixtures validate pointer
  roles and packets; conversion/concatenation use deterministic bit-packet
  copies, so their arithmetic evidence comes separately from the connected
  guest converter. No hardware or gameplay acceptance claim.
- A native fixture initially required8-byte alignment of host stack matrices;
  it now checks the actual native type alignment. Literal MIPS stack offsets
  and8-byte alignment remain independently checked in guest execution. Candidate
  C was unchanged by this fixture correction.
- All three actualMake stages retain stockO2/g3/mips2/o32. Exactly37 source
  timestamp fields account for every fresh compact metadata byte. **16 actual
  GNU links** at four placements cross HI/LO carries while preserving constant
  family deltas; all114 words and26 relocation sites (20HI/LO,6JAL) agree.
- Independent original-ASM and actualC complete links equal production:
  **509 changed bytes =377 code +132 symbol/string metadata**, ten symbol-order
  positions, no ELF growth or comparison exclusions. All other loaded bytes,
  definitions and addresses, and720 protected data owners /189,088 bytes remain
  unchanged. The production rebuild compiles only this owner; conversion rows,
  profiles, layouts and headers are unchanged.
- Both tools roots pass four fresh pre-install tests with eight equal reports,
  then four fresh installed tests with live production C/object/ELF inputs.
  Shared tools-check passes. The isolated tools twin is pinned independently;
  the real dirty sibling remains untouched. Its first replay exposed one missing
  existing matrix-oracle dependency; that dependency was copied, Git-verified and
  appended to the input pins, then both suites reran. Historical unchanged suites
  are fingerprinted reuse, not fresh tests.

Source: `9db64066252d80d33536547849a6c6cd93d10d0678b5cf49317113c650f24d36`.
Raw owner: `738b90cbd02f4dac81ab65831ea5c7f530d6b8d5e968555b96dcbc703ba98102`.
Padded owner: `92c255e8be026d36f3c69d09b1564bbae92bfe0e8ece1e7b3969485886a24273`.
Production ELF: `ed9bef48b004f2cd254067663cbdafad9f8661a8999c9dab5e956bfb89101785`.
Tools commit: `c609f73e59fd84e46c98602744d6b79451315f9c`.

Evidence: `conker/build/game-actor-matrix-pulse-1512d070-n175-private/`.
Replay baseline5,698 inputs /5,283 copies;57 independent qualified artifacts and
13 public task files. Graphify retains old IDs with scoped AST reconciliation
for all six C definitions; this is not full-corpus re-extraction. Root README
gets only two aggregate rows. No host edits/builds/launches; Release stays frozen.

## Bounded Claude review

One attempted/completed tools-disabled, strict-empty-MCP, isolated-CWD advisory
review addressed frame layout. Packet SHA-256
`4117021ea615af42f2ad93746727e3c8f7c1bc782bc668d1e29899f152af54a2`;
packet/answer/receipt and reconciliation are frozen in the evidence directory.
The reviewer suggested a single-float collapse already tested without recovering
the frame. That primary hypothesis was rejected against candidate09. The combined
home-removal/single-scalar experiment and subsequent operand-order experiments
were independently compiled and qualified by Codex. Claude made no tool calls or
repository edits; no second review was needed. Call counts1/1 are not token usage.

Continue the remaining Game inventory while preserving parked candidates,
frozen evidence and host Release. The90% goal remains active.

## Committed replay checker correction

The first post-commit replay failed closed before execution because its copied
checkpoint assertion still named func_1512D390. The production body/image and
pre-commit installed suites were unaffected. The original checker and receipts
remain immutable; a separately pinned preflight_native_v2.py names func_1512D070,
and the packet binds receipts to the selected checker. Both installed tools
roots pass with the corrected checker before its follow-up commit. The original
committed bank is preserved alongside a new replay bank; final committed replays
and six process-local drift controls qualify that new checkpoint. No production
C, guards, object, ELF or matching totals change. Replay tools commit: `3e4cad6a5148b190cab82b414cb536a776e6040b`.
