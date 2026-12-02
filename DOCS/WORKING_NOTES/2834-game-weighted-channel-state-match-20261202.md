# 2834 - Weighted vertex callback and channel-state C match

Accepted 2026-12-02. `func_1500B8F4` in `conker/src/game_36680.c` replaces its
zero-return placeholder with three-point weighted vertex publication followed by
channel state0x57. The six incoming words have named count, flags, channel,
texture, vertex-index and three-point descriptor parameters. All81 raw/padded
neighbors, including Notes2832/2833, and literal pools are unchanged. The original
caller `func_1500BEC0` and publisher `func_1500AF08` remain unrecovered/uncredited.

The complete **113-word/452-byte slot and frame0x50** match retail. Semantic C
emits114 words/frame0x50. **89 expected-word scheduling/register replacements
and one redundant positive-path return reload omission** produce the literal
retail payload and bindings. Twenty-four aligned words emit directly. No
insertion or alignment tail. This is a guarded semantic-C match, not a direct
compiler match. The stock O2/g3/mips2/o32 profile, headers, layout, conversion
rows and sole GLOBAL_ASM reference stay fixed.

Production **4,809/5,525 (87.04%) total**, Game **4,136/4,852 (85.24%)**.
Init492/492 and Debugger181/181 remain exact. Zero drift;716 different.
**164 more matches reach4,973/5,525 and the90% threshold.** Goal active.

## Behavior and measured input contract

VA1500B8F4..1500BAB8, prepared38DA4..38F68. Original SHA-256:
`3da21dde98d31dd7b52f6814b032992ec5f9d6804a0c7cefb62553d9a38b0743`.
Signature: `s32 (s16 count,u8 flags,s32 channel,s32 texture,s32 vertexIndex,
const InterpolationPoints36680 *points)`.

Each iteration reloads all three point pointers and their signed16 coordinates.
For each axis, preserve single-precision intermediate rounding:
`base = (second - first) * edge + first`, then
`coordinate = trunc((third - base) * blend + base)`.
The X helper argument additionally narrows through signed16. Advance the fixed
weight-pair cursor8 bytes per iteration. Submit nine physical words:
current index, channel, texture, x,y,z,0,low8 flags,current index. Use the helper's
returned index for the next iteration. After the final call, write the selected
channel byte0x57, then return the final helper result. Providers may mutate point,
descriptor and state-array memory between iterations; the final state write
must remain after every call.

The96 frozen coefficient bytes agree between ELF and prepared ROM23A724..23A784,
SHA-256 `fbd4ed514f3df99a249371bc9e93dc2686f313ea518bbc11fe2d79f0173b92b5`.
Only the first seven finite pairs in[0,1] are accessed under the callback's
measured contract. Float additions may commute only after finite interval
proof; no reassociation, FP trap/FCSR, asynchronous or MMIO claim is made.

There are no direct target JALs and exactly one aligned pointer at231990,
VA8008CED0, callback index2 in the twelve-byte-stride table at8008CEB8. Every
frozen descriptor selecting callback2 supplies a count in1..7. The caller masks
and rejects a zero channel nibble, then subtracts one: channels0..14. The state
object occupies16 bytes, so native/guest object-domain tests also exercise15.
This contract is inferred from valid frozen descriptors and the original caller;
forged indirect calls or corrupted descriptors are outside it.

**Zero-count C return equivalence is explicitly not claimed.** Retail skips the
loop without establishing V0, whereas the source returns its incoming index on
that extension. Raw word101, `LW V0,0x60(SP)` (`0x8FA20060`), reloads the final
helper V0 saved at raw word97 on every qualified positive-count path. No
intervening instruction changes V0 or that home; the reload is redundant there.
Its omission is proved before any normalization. The normalized zero path is
still literally retail and is separately checked against original machine/fault
prefix behavior; raw C is excluded from zero-return parity. No arbitrary-input
claim or silent zero equivalence is used to justify this match.

## Qualification

- Symbolic positive-path proof and loop induction compare every ordinary point
  halfword, all nine call words, index/count/weight roles, final state byte,
  last-provider return and saved registers/SP. All private reads are initialized.
  Public point memory can change each iteration; nine outgoing homes and volatile
  GPRs/FPRs may be clobbered. All114 raw and113 original words are covered.
  Five independent weight/state/helper placements pass, including carry
  boundaries; eight deliberate instruction mutations are rejected.
- 736 guest cases /2,944 executions compare original/raw/two-padder streams.
  Counts1..7, channels0..15, signed extrema, upper argument junk, point aliases,
  descriptor/point/state mutation, arbitrary helper returns and two stack phases
  pass. Original and both normalized streams agree in complete machine state.
  The actual JALR callback window passes28 executions;255 access-cut executions
  compare original and normalized fault prefixes, including the zero path.
- 400 SDK32 native cases /1,200 executions pass O0/O2/O3, strict aliasing, SSE
  single precision, disabled FMA contraction and trapping UBSan. Nine helper
  words, returned index, point bytes, pointer identities, marker and all sixteen
  state bytes agree. Each provider checks the state before mutating it, making
  an early write observable. Eleven bad source variants are rejected, including
  missing/wrong/early state writes. Assembly kernel entry aligns the stack and
  calls the C fixture using a real ABI call; fresh entry disassembly is audited.
- Both complete padders equal independent original-ASM substitution byte for
  byte. All81 neighbors and pools are preserved. Twelve stale/missing/wrong
  word, omission and relocation controls are effective. Sixteen real GNU links
  qualify five relocation sites with independently moved weights/state/helper.
- All five actual Make stages pass. Every compact owner byte is predicted,
  including44 timestamp records, and all82 raw function bodies/bindings agree.
  Independent original-ASM and actual C full links equal production. Exactly357
  ELF bytes change:355 target code bytes and two symbol-size bytes,12->452.
  No symbol permutation, string change, move, growth or exclusion. All720
  protected owners /189,088 bytes retain SHA-256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Both tools roots pass four fresh pre-install and four fresh installed tests,
with equal canonical reports and closed imports/data. The packet pins
5861 inputs,69 independent qualified artifacts,104 initial-screen
files,3,739 isolated twin dependencies and13 copied task files. The first replay
wrapper retained two ancestor sound/count assertions; their failure is banked
separately, the assertions are corrected, and both replays pass. The production
source did not change for that correction. Shared tools-check passes. Historical
broad suites are not called fresh. The real dirty sibling audit is preserved.
Claude calls0. No complete gameplay or hardware acceptance is asserted.

Source SHA-256: `16fd787ac956661389ba7d1a78c16b22e6252a7e6523cd433fcf5784729d3259`.
Raw owner: `6c338e916874250e42330ce5600ccccf5fe3648d8d853501361dcdc360d8d3d1`.
Padded owner: `3bde85d39090dab43e3f035de072a41e56f667338fab32d6a39d664579780b64`.
ELF: `1c43dfdbbfce415d3cf827c4adb2602c51049e296f170e20c19996a30ef31f62`.
Tools commit: `97a9c3b4f7b7cda9f0c95ada5f9858d581653d94`.

Evidence: `conker/build/game-weighted-channel-state-1500b8f4-n184-private/`.
Graphify scoped AST reconciliation retains every old node ID. Root README gets
only two aggregate-row updates. Parked N138/N147, real saves, dirty sibling tools
and frozen host Release remain protected. No host edit/build/launch or push.

Authorized cleanup removed18 additional byte-identical completed replay ELFs
from accepted N183:58,579,488 logical bytes /30,007,296 allocated bytes. Retained
independent canonical copies were verified before and after deletion. No source,
qualified/committed bank, original screen or current-candidate input was removed.
Inventory/removal receipts remain in
`conker/build/_cleanup-20261202-duplicate-replay-ELFs/`.
