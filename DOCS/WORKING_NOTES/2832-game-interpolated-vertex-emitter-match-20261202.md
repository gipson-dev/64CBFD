# 2832 - Interpolated vertex emitter C match

Accepted 2026-12-02. `func_1500B1F4` in `conker/src/game_36680.c` replaces its
zero-return placeholder with a complete three-point interpolation loop. Named
count, flags, channel, texture, vertex-index and point-descriptor arguments,
`InterpolationPoints36680`, and comments describe the recovered interface.
The obsolete target stub declaration/comment are removed. The existing
`func_1500AF08` publisher and `func_1500BEC0` caller remain unrecovered and
uncredited; all81 raw and padded neighbors and literal pools stay unchanged.

The complete **111-word/444-byte routine and frame0x50** match retail. Semantic
C emits111 words/frame0x50. This is a **heavily guarded semantic-C match**:
88 expected-word replacements restore integer/FP register allocation and
independent scheduling;23 words align directly. There are **no insertions,
omissions, padding words, fake locals or volatile accesses**. It is not a direct
compiler match. Existing O2/g3/mips2/o32 flags, layout, headers, conversion rows
and the one GLOBAL_ASM reference remain unchanged.

Production **4,807/5,525 (87.00%) total**, Game **4,134/4,852 (85.20%)**.
Init492/492 and Debugger181/181 stay exact. Zero drift;718 different.
**166 more matches reach4,973/5,525 and the90% threshold.** The goal stays active.

## Original routine and ABI

VA1500B1F4..1500B3B0, prepared386A4..38860. No alignment tail. Original SHA-256
`6c7a90131adfb15f5dfbcabf9bc998ac873da0f623a8347ef54619f4650f27cc`.
Signature: `s32 (s16 count,u8 flags,s32 channel,s32 texture,s32 vertexIndex,
const InterpolationPoints36680 *points)`. Count zero returns the incoming index
without reading points or coefficients; null points are qualified on this path.
The nonzero do/while retains retail's unsigned equality termination rather than
silently skipping negative counts with a less-than loop. Complete native C is
qualified only for valid counts0..12; symbolic induction also covers each valid
iteration prefix without claiming invalid pointers or unbounded negative loops.

Each iteration reloads the three point pointers and signed16 xyz coordinates.
For each axis, form `base=(second-first)*edge+first`, then truncate
`(third-base)*blend+base` using single-precision operations. D_80095C64 is the
frozen96-byte rodata symbol, twelve pairs of finite coefficients in[0,1]. The
final pairs include very small positive bit patterns; the exact original96 bytes
are retained, not replaced by a guessed coefficient table. Frozen callback-table
entries selecting this routine supply counts1,2,3,4,6,8, all within its extent.

Publish nine physical words through the existing unprototyped helper declaration:
current index, channel, texture, signed16-canonical x, full truncated y and z,
alpha128, low8 flags, current index. The real helper reads low16 y/z and low8
flags, and returns the next/clamped vertex index. That result feeds the next
iteration and the final return. A typed nine-parameter stub attempt changed the
helper from3 to7 words and was rejected. No conflicting prototype repair or
neighbor exception is installed; eventual helper recovery owns its typed body.

The prepared image has no direct target JAL and one pointer at231978/8008CEB8.
The complete198-word original caller and its real JALR/delay window establish
all six inputs and subsequent use of V0. Its production placeholder remains
unchanged. Connected window tests exercise several selectors and boundary counts;
they are not full-caller or gameplay acceptance.

## Qualification and limits

- Symbolic zero-path, one-iteration and loop-induction checks use arbitrary point
  halfwords, argument bits, saved registers and helper results. The provider may
  replace the point descriptor and coordinate memory between iterations and
  clobber volatile registers/FPRs and all nine outgoing homes. Final loop roles,
  return and saved-register restoration agree. Conservative intervals prove all
  interpolation nodes finite before canonicalizing commutative FP additions;
  no reassociation occurs. Ordered arithmetic dependencies and nontrapping sticky
  operation multisets remain equal. Five coherent placements and seven effective
  bad-source controls pass. No enabled FP-trap/FCSR observer, MMIO, asynchronous,
  private-frame observer or portable-C fault guarantee is claimed.
- 1,312 guest cases /5,248 complete executions cover all111 words in every
  original/raw/two-padder stream. Flags with upper junk, signed limits, all valid
  counts, point aliases, mutating descriptors/coordinates, arbitrary provider
  returns and both stack phases pass. All public bytes, nine call words, return
  and saved state agree. Original and both normalized streams agree in complete
  machine state. The real callback window passes28 executions;255 instruction
  access-cut executions qualify original/normalized fault prefixes.
- 688 typed SDK32 cases /2,064 native executions pass O0/O2/O3, strict aliasing,
  SSE single precision, FMA contraction disabled and trapping UBSan. Full publisher
  words, mutable coordinates, pointer identities, marker and return agree. Seven
  independent source mutations are rejected. Native input markers are independent
  seeded row fields, and zero-count paths use null point pointers. SDK two-complement
  halfword and signed32 conversion behavior is an explicit platform property.
- Both complete padders equal independent original-ASM substitution byte for byte.
  All81 neighbors and pools stay fixed. Eight stale/missing/wrong word or binding
  controls are effective. Sixteen real GNU links qualify moved helper JALs and
  HI16/LO16 carry placements at all three relocation sites.
- Actual Make executes five stages: asm-processor preprocessing, IDO, asm-processor
  postprocessing, pad_c_object, GNU assembly. All82 raw function payloads/bindings
  agree, and every fresh compact metadata byte is predicted, including44 timestamp
  records. The padded owner equals both independent padder results.
- Independent original-ASM/C full links equal installed production. Exactly359 ELF
  bytes change:347 target-slot bytes and12 metadata bytes. Target size12->444 is
  the sole definition change; two symbol-order positions and related string offsets
  are reconstructed from the original link. No moves, growth or exclusions.
  All720 protected data owners /189,088 bytes retain SHA-256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Both tools roots pass four fresh pre-install and four fresh installed tests with
equal canonical reports and closed imports/data. The packet pins5831
inputs,66 independent qualified artifacts,85 original-screen files,3,713 isolated
twin dependencies and13 copied task files. Shared tools-check passes. The real
dirty sibling's established dependency/extra-state audit is retained. Historical
broad suites are not reported as fresh. No Claude calls were needed.

Source SHA-256: `804ff848abb2ec98448f9ba61a28e9125f7818bad3353bb66427d67aac5f9cf4`.
Raw owner: `e46d47d3b1c278d80ba6212752cb805a3f8d61045417f430b51a2eaa2867c8f0`.
Padded owner: `a3ab199abb9ebee8f2d84a6caaa62760645543b5d8f8b8dbd89d966bddeceb42`.
ELF: `33da0a012760843fede87d8081626312359d0a893fe3a71ae2efbaab749c36ca`.
Tools commit: `942100c46c808c056b018f602b95b0b1046056da`.

Evidence: `conker/build/game-interpolated-vertex-emitter-1500b1f4-n182-private/`.
Graphify uses scoped AST reconciliation retaining every old ID, not full-corpus
extraction. Root README updates only the two aggregate matching rows. Old-build
cleanup compressed755 independent transient files in23 accepted N150..167 and
N177..181 banks, reclaiming130,166,784 bytes while preserving contents, sizes, mtimes and file IDs;
frozen snapshots were excluded. Parked N138/N147, real saves, sibling changes and
the frozen host Release stay protected. No host edit/build/launch or push.
