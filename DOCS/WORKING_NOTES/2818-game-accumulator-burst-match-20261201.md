# 2818 - Accumulator burst guarded C match

Date: 2026-12-01. Target `func_1515B21C`, owner `generated_188440`.

The former zero-return placeholder now contains the complete semantic C
accumulator-driven emitter. All **246 words / 984 bytes** match retail in the
original **264-byte frame**. Raw C already emits246words;130 checked expected-word
and relocation guards normalize private initialization, temporary registers,
literal bindings and scheduling.116 aligned words emit directly. There are
**no insertions or omissions** and no copied assembly function bodies.

Production: **4,793/5,525 (86.75%) total**, Game **4,120/4,852 (84.91%)**.
Init492/492 and Debugger181/181 remain exact. Zero drift,732different;
**180 more matches to4,973/5,525 for90%**. The conversion denominator and
converted-byte statistics are unchanged. The90% goal remains active.

## Interface and recovered behavior

Entry is `void func_1515B21C(struct260 *owner)`. Retail pointer data at
prepared offset0x22EFD8 / VA0x8008A518 is entry12 of `D_8008A4E8`.
The original45-word dispatcher `func_15149264` passes the same owner pointer
and ignores the return. Its existing C table declaration already has the
correct void(struct260*) ABI, so no caller source repair is required.
The preceding matched `func_1515AF90` creates kind12 records with a24-byte
GroundPayload1515AF90 at owner+0x28. This routine reuses that exact type:
position occupies owner+0x28..0x33, scale at+0x34 is the emission rate,
the historically named zero at+0x38 is the accumulator, and upperHeight is+0x3C.

The routine adds rate times D_800BE9A4 to the accumulator. It initializes its
workspace only when **1.0f < accumulator**, caches the initial position and
upper height before two opening integer RNG calls, and retains the resulting
OR0x40/OR0x80 descriptor flags across emissions. Each emission performs seven
float and six integer RNG calls in their original order. Unsigned remainders
produce lifetime modulo152 plus150, opacity modulo151 plus55, and two payload
choices modulo5 plus4. Two other choices use low two bits plus2.

The independent reference preserves every binary32 operation and operand order:

- angle: `(random*12)*0.1`;
- common scale: `random*200+100`, shared by both descriptor scales and payload;
- two rates: `(random*0.25+0.15)*scale`;
- two velocities: `(random*0.07+0.06)*scale`;
- descriptor+0x54: `(random*1005+600)*0.001`.

The literal bits, rather than decimal approximations, are qualified against
D_800A6438..D_800A6454. Payload constants1.2 and0.8333333 retain their retail bits.

The152-byte workspace holds the entire40-byte payload followed by the112-byte
descriptor at entry-SP-156 and entry-SP-116. All40 payload bytes are initialized.
The descriptor initializes96 bytes;16 bytes at+0x5C..0x5F and+0x64..0x6F remain
opaque. Guest tests compare every physical byte. Native tests observe only
initialized bytes until the modeled provider initializes the opaque spans.

The original12/18-word factory wrappers lead to the61-word core with a NULL
matrix, mode2, extra size40, priority255 and context0. The allocator receives
kind0x47 and208bytes. On success the core copies all112 descriptor bytes to
created+0x10 and clears created+0x9C. The emitter copies40 payload bytes to
created+0xA8, then reloads, decrements and reloads the live owner accumulator.
Allocation failure still decrements it. Helper mutations of the accumulator
must affect subsequent iterations; the implementation does not invent a fixed
integer emission count. NaN fails the strict comparison. Positive infinity or
a large precision-stagnant accumulator can loop indefinitely, as in retail;
there is no unconditional termination claim.

## Lifetime, literal pool and verification

The all-path symbolic prefix/loop induction passes21 cases, including arbitrary
later-iteration contents. Every public value and previously escaped descriptor
byte may change at helpers. The separate private payload is only passed as a
read-only source to original memcpy: its exact11-word body writes only the
destination, makes no calls and retains no source pointer. The factory sees
only the adjacent descriptor112-byte span. Raw F20 caches the private scale;
its incoming loop value is arbitrary, dead and overwritten before use. Retail
reloads that same private scale from its stack slot. This lifetime argument is
checked alongside FP operands/operations, per-helper observations, mutable
reads, branch conditions and restored GPRs, all12 saved FPRs, SP and entry RA.
It is scoped to ordinary valid disjoint storage and nontrapping FP, without
MMIO, asynchronous-memory, enabled-trap or portable fault-prefix claims.

The new64-byte compact pool is52 literal bytes plus12 zero alignment bytes.
The first32 bytes belong to this emitter; the remaining32 bytes are exactly
N167's five-float pool and its alignment. A new current-owner gate checks all
64bytes, flags/extents, all12 raw functions, all text relocations and all26
literal references. N167's historical checker and packet remain immutable.
Only five raw LO16 literal offsets in func_1515B674 move by32; each effective
literal value and the whole normalized196-word stream remain equal. Exactly
five historical guard expected words are adjusted; their replacement words,
bindings and every other historical guard remain unchanged. Both complete
padders preserve all11 padded neighbors, including the previous200-word match.

-606 guest cases /2,424 executions agree across original, raw and both padded
  streams. All242 reachable retail words are reached. The four unreached
  BREAK7 words are guarded by immutable nonzero divisors152,151,5,5.
-606 original-ISA-checked fixtures pass the actual typed C at O0/O2/O3:
  1,818 native32 executions with UBSan, strict aliasing and no inlining.
  Six deliberate C errors fail; eight independent word/binding errors fail.
-288 connected cases /1,152 executions run original RNG18/25words, factory
  wrappers12/18words, core61words, memcpy11words and the45-word dispatcher.
  Independent reference descriptors, payloads, all public state and final RNG
  seed agree. Seed advances are two opening calls plus13 per emission.
  Dispatch expiry decrement and terminal deletion are checked.125/145 helper
  words are reached; six alternate-mode setup words and fourteen optional
  non-NULL matrix words are outside this fixed mode2/NULL path. Only allocator
  and terminal deletion remain bounded services. This is not a gameplay test.
- Nineteen pool/code/relocation corruptions fail. Both complete owner padders
  equal independent original assembly substitution into the frozen N167 raw
  owner, byte for byte. Four stale/incorrect guard controls are effective.
- The actual four-stage O2/g3/mips2/o32 recipe passes with every compact byte
  explained, including39 source-record timestamps. Sixteen real GNU links
  verify35 relocation sites, including18 HI/LO sites and carry boundaries.
- Independent original-ASM and actual-C full images are identical. Exactly
  1,019 baseline bytes change:748 target-code and271 metadata bytes. The only
  definition change is target size12to984. Twenty-one symbol-order positions
  and the corresponding string permutation are derived from the independent
  ASM link. There is no ELF growth or comparison exclusion. Protected Game data
  remains189,088bytes across720owners, SHA-256
  0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670.
- Fresh primary/isolated preinstall suites pass four tests with ten identical
  reports; installed suites pass four tests with seven identical reports.
  All tool imports and data are checked against their selected root, with
  no foreign-root imports or unpinned dependency extensions. Shared tools-check
  passes. Historical neighbor execution receipts are not counted as fresh.

Source SHA-256: 5f9c0c40db5ff89d7d728ec057e8b26656dd262e021ea12f6e72505b84d555a0.
Raw owner: 424b2418ba5aa45662a0ca78fd5eaa9e385390cf9df1aef129d0f40091de6e02.
Padded owner: eae97f4687f1b2f9cacd125783c4a231ee0e50486202523ead0f7e8fb4944810.
Strict predicted/production ELF: aae100ef06e0ab4c749a4fdc42e6d9f18b0187d126fcefba1e15fe81f236f1f3.
Tools commit: d25d7ac8f667a5c9eb5c7d9ffc4d727fc8dcf674.

Evidence: conker/build/game-accumulator-burst-1515b21c-n168-private/.
The baseline has5,575 pinned inputs and5,157 copied snapshots;60 qualified
artifacts and17 public task files are separately fingerprinted. Both old
evidence banks and the real dirty sibling tools checkout remain preserved.
Graphify retains every prior node ID through scoped AST reconciliation of
current definitions; this is not a full-corpus extraction. README updates are
aggregate rows only. No host edits/builds/launches; Release remains frozen.
Claude calls0. Continue the remaining Game inventory toward90%.
