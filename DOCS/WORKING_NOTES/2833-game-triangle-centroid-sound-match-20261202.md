# 2833 - Triangle centroid vertex and sound C match

Accepted 2026-12-02. `func_1500B714` in `conker/src/game_36680.c` replaces its
zero-return placeholder with a triangle-centroid vertex submission followed by
a positional sound request. Its named amount, flags, channel, texture,
vertex-index and three-point descriptor parameters preserve the six-word ABI.
The target stub declaration/comment are removed. All81 raw/padded neighbors,
including accepted func_1500B1F4, and the literal pools stay fixed. The publisher
func_1500AF08 and original caller func_1500BEC0 remain unrecovered/uncredited.

The complete **120-word/480-byte slot and frame0x58** match retail. Semantic C
emits119 words/frame0x58. **75 expected-word replacements plus one redundant
x-argument register-copy insertion** restore the private-home/register schedule;
44 words align directly. No omission or alignment tail. The inserted retail
word71, `0x01C03825`, copies the prepared x value to A3. It introduces no store,
call, branch, fake local or volatile access. This is a **guarded semantic-C
match**, not a direct compiler match. The stock O2/g3/mips2/o32 profile, headers,
layout, conversion rows and sole GLOBAL_ASM reference are unchanged.

Production **4,808/5,525 (87.02%) total**, Game **4,135/4,852 (85.22%)**.
Init492/492 and Debugger181/181 stay exact. Zero drift;717 different.
**165 more matches reach4,973/5,525 and the90% threshold.** The goal stays active.

## Recovered behavior and interfaces

VA1500B714..1500B8F4, prepared38BC4..38DA4. Original SHA-256:
`c71cf666ddbdfd3909e06bd56a721d8e4a5f6b40790e177bce98284894747533`.
Signature: `s32 (s16 amount,u8 flags,s32 channel,s32 texture,s32 vertexIndex,
const InterpolationPoints36680 *points)`.

Load three point pointers, then three signed16 coordinates from each point.
For each axis sum the three values in signed32 and divide by3, truncating toward
zero. The sum lies in[-98304,98301], so both sum and quotient are defined; each
centroid lies in signed16 range. Submit nine physical words to the existing
publisher: index, channel, texture, x,y,z,128,low8 flags,index. Preserve its return.

Capture intensity as the unsigned low16 bits of amount, even when the signed16
parameter is negative. The retail comparison converts that unsigned value to
float and tests against62.5f; larger intensities become62. Preserve that literal
conversion/predicate rather than silently changing the source to an integer
comparison. Request Init sound0x4D at the captured centroid through the existing
twelve-word typed interface: id,x,y,z,0x8000,intensity,intensity>>3,0,NULL,0,0,0.
Its return is ignored; return the earlier publisher result. Neither helper
receives an address into this routine's private frame.

The ordinary source keeps short coordinate locals. Retail saves their canonical
values in full private words; the compiler packs the source's halfword homes.
These distinct private layouts are proved before normalization. Full-word local
and register/aggregate screens emitted120 words but frame0x68; they were rejected.
Scoped typed-pointer calls also failed the measured shape and were rejected.
No shared helper-prototype or existing match repair is installed.

The prepared image contains no direct target JAL and exactly one pointer at
231984/8008CEC4. The original198-word caller reaches it through the real JALR
table at8008CEB8 with function-index stride12, passes all six words, then uses V0.
Frozen descriptor entries selecting this routine contain amounts15,31,46,62,
125,250,500. The connected tests also include an injected intensity1 boundary;
that fixture is not described as another frozen descriptor entry. The caller's
production placeholder remains unchanged. The sound helper's declaration and
definition agree on all12 types, including u16 intensity, s16 auxiliary value,
and the null pointer argument.

## Qualification and scope

- A symbolic proof covers both intensity branches, arbitrary point halfwords,
  all argument bits, aliases and arbitrary provider returns. Providers may mutate
  ordinary point/descriptor memory and volatile registers/FPRs, plus their9/12
  outgoing homes. All21 call words, centroid/intensity snapshots, first-helper
  return, saved registers and SP agree. Every private read is initialized.
  Five independent helper placements and seven effective mutations pass.
  The division-by-zero/overflow checks and unsigned32-to-float correction are
  statically unreachable; all16 original unreachable words remain in the match.
  Public paths cover104 original and103 raw words. No hidden/private-frame,
  MMIO, asynchronous, enabled-FP-trap or portable-C fault observer is modeled.
- 1,600 guest cases /6,400 executions compare original/raw/two-padder streams,
  with signed extrema, rounding remainders, amount62/63, unsigned intensity
  extremes, upper argument junk, six point-alias arrangements, public mutation,
  arbitrary first returns and two stack phases. Public bytes, both call packets,
  return and saved state agree. Original and both normalized streams agree in
  complete machine state. The real callback window passes32 executions;300
  access-cut executions qualify original/normalized fault prefixes.
- 832 typed SDK32 cases /2,496 native executions pass O0/O2/O3, strict aliasing,
  SSE single precision and trapping UBSan. Both physical argument packets, point
  bytes, pointer identities, marker and retained first return agree. Eight bad
  sources are rejected. Native signed narrowing follows measured SDK properties;
  the sound function uses its exact12-word C prototype.
- The first O2 native attempt exposed a fixture-entry fault. GDB stopped on
  `movaps %xmm0,0x30(%esp)` with ESP=FFFFD224, a four-byte alignment error. The
  freestanding kernel entry had been a C function without a normal pushed return
  address. The corrected assembly entry aligns ESP, clears DF and calls C using
  the required ABI. Dataset rows also have their actual Fixture declaration.
  Target C is unchanged. Initial source/rows/binaries and GDB evidence are retained
  independently in `native-startup-failure/`; all three corrected profiles and
  controls pass. The ABI audit inspects each fresh native entry.
- Both complete padders equal independent original-ASM substitution byte for byte.
  All81 neighbors and pools are unchanged. Twelve stale/missing/wrong word,
  insertion or binding controls are effective. Sixteen real GNU links qualify
  both moved helper JAL sites and all120 linked words.
- The actual five-stage Make route preserves all82 raw function payloads/bindings.
  Every compact byte is predicted, including44 timestamp records. The padded
  owner equals both padder results. Independent original-ASM and actual C full
  links equal production. Exactly339 ELF bytes change:337 target bytes and two
  symbol-size bytes,12->480. No symbol permutation, string change, move, growth
  or exclusion. All720 protected owners /189,088 bytes retain SHA-256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Both tools roots pass four fresh pre-install and four fresh installed tests with
equal canonical reports and closed imports/data. The packet pins5846
inputs,78 independent qualified artifacts,158 initial screen files,3,726 isolated
twin dependencies and13 copied task files. The startup failure bank is immutable.
Shared tools-check passes; the real dirty sibling's established dependency and
extra-state audit is preserved. Historical broad suites are not called fresh.
Claude calls0. No real sound playback or complete gameplay is asserted.

Source SHA-256: `2b56733df0f917d82ee4e8995b696de8928085609dde98f22aa0814270ec9b1e`.
Raw owner: `e1d2f0ac5776074ce5f7ae65c60256a57c5aefef751124403dcb19f5c23be7ec`.
Padded owner: `86e3059837b7b5d5ba8c42a3d1114c154109b2edffca50a1966c8871d14fad37`.
ELF: `73dc0ebad22b12023120bb814eb9525570b60b5cd591f174ed3525c2be84c8cb`.
Tools commit: `cca5ba67de08c4119e93e8cc6857327ca48824d3`.

Evidence: `conker/build/game-triangle-centroid-sound-1500b714-n183-private/`.
Graphify uses scoped AST reconciliation retaining every prior ID. The root
README receives only two aggregate-row updates. Parked N138/N147, real saves,
dirty sibling tools and frozen host Release remain protected. No host edit,
build, launch or push. Continue the90% matching goal from this committed bank.

Authorized build cleanup also removed114 byte-identical completed replay ELF
duplicates from six accepted N177..182 banks:371,003,424 logical bytes and
190,046,208 allocated bytes. Every deleted file was independently matched to,
and then reverified against, a retained frozen canonical copy. Originals,
qualified/committed banks, initial screens and this candidate were excluded.
Exact paths/hashes/canonical copies are retained under
`conker/build/_cleanup-20261202-duplicate-replay-ELFs/`; the removal receipt
records196,591,616 net free-byte improvement during that cleanup pass.
