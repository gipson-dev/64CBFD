# 2817 - Ten-effect burst guarded C match

Date: 2026-12-01. Target `func_1515B674`, owner `generated_188440`.

The former zero-return placeholder is replaced with its complete semantic C
ten-effect burst. Its **200 words / 800 bytes** now match retail in the original
**248-byte frame**. Raw C emits 196 words; 85 expected-word/relocation guards
normalize private initialization, temporary registers, fixed-count loop setup
and verified literal bindings.111 aligned words are direct. Four insertions
retain retail's count load, decrement, narrowing shift and redundant initial
zero check. There are no omissions or copied assembly bodies.

Production: **4,792/5,525 (86.73%) total**, Game **4,119/4,852 (84.89%)**.
Init 492/492 and Debugger 181/181 remain exact. Zero drift, 733 different;
**181 more matches to 4,973/5,525 for 90%**. Conversion rows, denominator and
converted-byte statistics are unchanged. The broader 90% goal remains active.

## Interface and recovered behavior

Entry: `void func_1515B674(s16 slot)`. Retail caches the signed low halfword
before its unused opening integer RNG call. That RNG advance remains before
packet initialization. The sole original direct caller is the complete 11-word
func_1515BA54 wrapper; the camera's func_151236D0 ignores its return. Target and
wrapper definitions and the camera's declaration now correctly return void.
Both complete five-stage caller-owner recipes preserve all 45 raw functions,
bindings and pools. The entire dependent padded object stays byte-identical.

A 116-byte workspace holds a 24-byte payload, four-byte gap and 88-byte
descriptor. Their escaped spans remain at entry-SP-120 and entry-SP-92.
The descriptor has 66 initialized input bytes and 22 opaque bytes; the payload
has 18 initialized and 6 opaque bytes. Guest execution compares every physical
byte, including opaque bytes. Native C observes only initialized bytes until a
provider fills an escaped span. Retained bytes and gaps are not invented data.

The routine emits ten times. The signed16 post-decrement loop starts with
counter 9 inside its first iteration and tests the old count. Flags begin at 25
once, then retain OR 2/OR 4 updates across iterations. Six float RNG calls precede
the indirect callback each time. In their exact operand order they generate:

- payload+4: `(random*105+105)*0.001`;
- payload+8: `(random*3008)*0.001`;
- descriptor scales and payload+12: `(random*1579+489)*0.01`;
- payload+16: `(random*301+94)*0.01`;
- descriptor X/Y: `random*200-100` and `random*148-100`.

The selector returns an index into 13 adjacent pointers at D_8008FD04. These
span three data labels and 12 distinct u8(void) callbacks; a declaration of the
first pointer alone was not used as an array-bound proof. Unsigned RNG
remainders produce lifetime modulo 51 plus 50 and opacity modulo 101 plus 100.
Two more integer calls determine the persistent flag updates.

The original descriptor factory receives `(descriptor,2,NULL,0,24,255,1)`.
Its fixed NULL pair skips geometry checks. It allocates 136 bytes, copies all 88
descriptor bytes to created+0x10 and sets the callback byte at+0x68 to 2. On
success the burst copies all 24 payload bytes to created+0x70. No additional
gameplay or rendering behavior is inferred from these bounded execution tests.

## Literal gate and verification

The compiler introduces a 32-byte compact pool: 20 bytes of five exact float
literals and 12 bytes of zero alignment. A new owner-specific gate checks all
pool bytes/flags/extents, all 12 function extents and code hashes, every text
relocation and the ten literal sites. The plain-C generated recipe now invokes
that gate before padding, using a target-specific variable; other owners keep
the same commands. Guards bind those values to retained D_800A6458..D_800A6468.
Only the qualified compiler pool is discarded. Shared retail data is retained.
All 11 prior raw and padded neighbors and their bindings stay unchanged.

- All-path prefix and first/arbitrary loop-step proofs cover 16 path cases,
  all 88/24 escaped bytes, helper arguments/order, ordered FP expressions and
  per-call operations. Providers may observe and rewrite previously escaped
  spans. All saved GPRs, twelve saved FPRs, SP and entry RA are preserved.
  Ten effective word/binding controls reject semantic mistakes.
- 141 guest cases /564 executions agree across original, raw, generic-padded
  and generated-padded streams. All 198 reachable retail words are reached.
  The remaining two BREAK 7 words are guarded by nonzero divisors 51 and 101.
- Actual typed C passes 141 cases at O0/O2/O3:423 native32 executions with
  UBSan, strict aliasing and no inlining. All six deliberate C errors fail.
- 156 connected cases /624 executions use the original RNG pair, selector,
  all callbacks, descriptor factory, memcpy and direct wrapper. Independent
  seed transitions, callback values, durations, opacity, sticky flags and every
  generated float agree.360/376 helper words are reached; the fixed NULL pair
  excludes 14 geometry words and initial flags 25 exclude two alternate-kind
  words. Allocator and selector-query services remain bounded.
- Eleven deliberate pool/code/binding corruptions are rejected. Both complete
  padders equal independently assembled retail substitution byte for byte.
  Stale guards and a removed count decrement are detected.
- The actual four-stage stock O2/g3/mips2/o32 Make recipe passes. Every compact
  byte is explained, including 39 source-record timestamps. Sixteen real GNU
  links check 26 relocation sites, including 12 HI/LO sites and carry boundaries.
- Independent original-ASM and actual-C full images are identical. Exactly 755
  baseline bytes change: 609 target-code bytes and 146 metadata bytes. The only
  definition change is target size 12 to 800. Sixteen symbol-order positions and
  the corresponding string permutation come from the independent ASM link.
  There is no ELF growth or comparison exclusion. Protected Game data remains
  189,088 bytes across720owners, SHA-256
  0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670.
- Fresh primary/isolated preinstall suites pass four tests with 11 equal reports;
  installed suites pass four tests with seven equal reports. Shared tools-check
  passes. Historical neighbor checks are not counted as fresh execution.

Source SHA-256: 13f1538580bcffbb68abd1457a8b546e7fe08f0fc60fa3891e9c6f2ebaa73bd8.
Raw owner: 5297c9609b38f677ff5ee351b08382b15767a70395001ea6c1024c9d0e2cbead.
Padded owner: 269a03637b427698b7d0428ba5680d17a99e737c34b0f7716ef163d53b29be04.
Strict predicted/production ELF: baf9a5c32bac6a44577e6c2166248a2e1f0e00082260dcd47587275427bbca8a.
Tools commit: 5df4db2973ad52bf258512fa345f7bf22f7d49a9.

Evidence: conker/build/game-ten-effect-burst-1515b674-n167-private/.
The baseline has 5,556 pinned inputs and 5,138 copied snapshots. One generated
callback-data owner was added after independently checking all 40 words against
ROM, frozen ELF and symbol bindings; no old pin was refreshed. The 66 qualified
artifacts and 18 public task files are separately fingerprinted. Frozen banks
remain immutable. Tools commit precedes consumer; commits are local.

Graphify retains all prior IDs and audits the current C definitions in both
affected owners. The refresh is scoped AST reconciliation, not full corpus
extraction. README changes are aggregate rows only. The real dirty sibling tools
checkout is preserved. No host edits/builds/launches; Release remains frozen.
Claude calls 0. Next qualify func_1515B21C in the same owner; preserve parked
candidates and all evidence banks while continuing the 90% goal.

Build storage maintenance: transparently compressed 96 independent native probe
executables in seven completed build directories, reclaiming 78,332,988 allocated
bytes. Hashes, sizes, mtimes and Git states are unchanged. No evidence bank was
traversed and no file was deleted or moved. The receipt is
conker/build/_cleanup-20261201-completed-native-followup/compression-audit.json.
