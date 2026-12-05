# Directional randomized particle - guarded byte match

`void func_150E03F8(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, u8 *owner)`
replaces the zero-return placeholder with the full directional particle
submission. All **128 words / 512 bytes, frame 144**, match retail using
**16 proved guards**, with no inserted or omitted words. Raw semantic C is
also 128 words/frame 144; this is a guarded match, not a direct compiler match.

The installed linked-ELF recount is **4,870 / 5,525 (88.14%)**, Game
**4,197 / 4,852 (86.50%)**, Init 492/492 and Debugger 181/181, with zero
address drift and 655 still different. This change adds one accepted match.
Another **103 matches** reach 4,973, the established 90% threshold.

## Original interface and recovered behavior

Owner `conker/src/game/generated_10CD70.c`; original
`conker/asm/10CD70.s`, VA `0x150E03F8..0x150E05F8`, ROM
`0x10D8A8..0x10DAA8`. The actual `vertex` type from `structs.h` supplies
three floats in 12 bytes. The three local vectors are fully initialized.
The owner is read only at bytes 0xC and 1, after the RNG calls.

The sole aligned function-pointer literal is ROM `0x22E55C`, table
**D_80089A70[11]**, VA `0x80089A9C`. The bounded whole-ROM census finds no
aligned direct J/JAL encoding to this entry. This does not rule out computed
indirect routes. Original 261-word/frame-184 parent `func_151342BC` invokes
the callback at **JALR `0x151345FC`**, return PC **`0x15134604`**. It supplies
F12/F14=x/y, A2/A3=z/dx bits, SP+0x10/+0x14=dy/dz bits and SP+0x18=owner.
It ignores the callback result. The corrected source interface is void.

Four integer RNG and four float RNG calls retain their exact order. The
first two integers choose the low-byte azimuth and unsigned remainder-65
elevation minus 32. The first float, scaled by D_800A0FBC, feeds the real
four-word `func_15143794` vector-provider interface. The second float derives
a speed using D_800A0FC0/C4; each output component adds
`(-inputDirection * D_800BE9A8) * speed` to the provider's vector.

Two further float samples and two integer results supply the final scalar
values and unsigned remainder-26/remainder-201 parameters. The complete
**17-word** `func_151A26EC` call contains the three vector pointers, exact
coefficient **0x3F7CA4E3**, both computed scalars, both randomized integers,
the fixed parameters and the live owner bytes. Its existing void prototype
and the vector-provider prototype are explicit in the recovered source.
Offset-based symbols retain their original names where their meaning is unknown.

## Closed compiler and object correspondence

The first complete semantic screen already had the retail extent/frame.
Changing only the local vector declaration order put all three exposed
vectors at their retail stack locations. The remaining 16 words implement
one closed FPR2/FPR12 role swap over words 34..63 and a five-cell bijection:

| Raw private cell | Retail cell |
| --- | --- |
| SP+0x54 | SP+0x60 |
| SP+0x60 | SP+0x68 |
| SP+0x68 | SP+0x58 |
| SP+0x58 | SP+0x5C |
| SP+0x5C | SP+0x54 |

These cells are unpassed and disjoint from the outgoing argument area,
saved RA, exposed vectors and incoming homes. No dummy padding, physical
register binding or compiler-profile workaround is introduced. Every raw
word and all **22 relocations** are transported once. FP operations,
operand order and scheduling stay fixed.

An independent whole-function term interpreter proves both stack phases,
all **128 original and raw words**, ten ordered services, seven incoming
words, all 17 outgoing words, all 36 exposed vector bytes and full mapped
private frames/homes at every call. Calls have arbitrary bounded public
effects and exposed-vector effects; FP values and status are parametric.
All constant unsigned divisors are nonzero. Eight supported semantic
corruptions fail without relying on source fingerprints.

This owner has **13 unique functions**, including two textual definitions
of the existing conditional `func_150DFCA8`. Its primary-profile placeholder
and `RETAIL_FUNC_150DFCA8` implementation remain unchanged. The actual
**two-compiler, four-stage** recipe still selects that implementation as a
function-object override and retains D_800A0FD0 as the rodata symbol.
All **12 raw neighbors in each profile**, all padded neighbors, raw pools
and complete allocatable/register metadata stay fixed. Both real padders
equal the independent original-ASM substitution. Old CSV bytes remain an
exact **7,161,525-byte prefix**. Stale word/binding controls reject in both
routes. Sixteen GNU links move six globals and four distinct callees through
four carry seams without fixed numeric aliases.

## Guest, native, caller and fault qualification

- **360 guest cases / 1,080 executions** compare original, raw and normalized
  streams over four rounding modes, all 256 low-byte first angles, unsigned
  remainder boundaries, signed/high RNG results, zero, subnormals, infinities
  and NaNs. Complete public owner/global state, all outgoing arguments and
  mapped private frames agree at calls/return. Live mutations test every
  service boundary; incoming direction/owner-home redirection is guest-only.
  Normalized literal registers, memory, FP status and access traces agree.
- **8,192 native executions** use separate SDK32 target/provider/caller
  translation units, direct and volatile routes, O0/O2/O3/LTO, strict aliasing,
  trapping UBSan and LTO type checks. The finite normal-domain corpus checks
  full guarded owner/alternate arenas and globals at all ten services, all
  17 submission words, all 36 vector bytes, pointer identity and complete
  MXCSR flags/control over four rounding modes. Eight source controls fail.
  The accepted harness reuses the existing freestanding i386 runtime; no
  system package or 32-bit libc installation was needed.
- **384 caller-window cases / 1,152 executions**, with 128 target children
  per stream, execute the original **64 words at 0x15134528..0x15134628**.
  All seven forwarded arguments, counter gates, repeated emissions, real
  no-op/slot-11 callbacks and forced zero/minus-one ignored return values
  are checked. Every target child is compared with the independent contract.
  A synthetic NULL slot is separate from retail data. The parent's upstream
  gates and transforms are outside this window; full-parent path coverage
  and gameplay acceptance are not claimed.
- **156 first-site cut pairs, 156 sparse pairs and 12 invalid guest pointer/
  stack pairs** cover 52 instruction sites. Ten invalid pairs reach faults.
  Original/normalized memory, registers, status, PC and access prefixes agree.
  This does not claim every dynamic cut or portable raw-C invalid-pointer order.

The masked SSE model passes 48 known-bit checks. Structural FP correspondence
and these software checks do not establish R4300 hardware trap/NaN/timing
acceptance or asynchronous observations of private stack images.

## Complete image, adoption and custody

Both actual private Make recipes pass, with four compiler invocations across
the before/selected routes. Baseline relinking exactly reproduces the frozen
ELF. Candidate linking equals the independent original-ASM reference.
The zero-exclusion predictor reconstructs **every ELF byte**: **476 changes**,
comprising **411 code bytes and 65 metadata bytes**. The only extent change
is the target's 12 to 512 bytes. Three closed symbol/string pairs move at
six positions; all named definitions and string bytes are reconstructed from
the baseline using only the independent reference's order. ELF geometry is
unchanged. Seven image corruption controls reject.

All **5,948 other named functions**, **189,088 protected bytes / 720 owners**
and their addresses/extents remain fixed. Production invokes two compilers
through the existing four-stage recipe. Its ELF equals the prediction;
all **712 production objects** are audited. Only source, appended guards,
owner object and ELF differ among frozen inputs; conversion rows stay fixed.

Before adoption, 7,505 live inputs, 7,433 frozen copies and 994 independently
banked predecessor artifacts were verified. Five-group suites pass in both
tools namespaces before and after installation, and `make tools-check`
passes. Accepted pre-install receipts are `pre-embedded` and `pre2-sibling`;
an earlier sibling import trial started before overlay setup completed and
receives no test credit. Committed-byte checks explicitly reuse the unchanged
installed receipts. The real dirty tools sibling remains untouched.

ELF SHA-256:
`56725fd642fa9f841a510a7e37893ab3e1daed370d2440dcefe7be602809ceb6`.
Selected source SHA-256:
`00ccfa07b65a517023babba8b344dfdc1cab9fe21c8369293760574a0a5dd26a`.
Padded owner SHA-256:
`96e7b71a24b705afab1adfa688e6d4e510e4d8127ff5921bdcc581e31e7af19c`.

Evidence: `conker/build/game-directional-particle-150e03f8-n249-private/`.
All older banks and parked candidates remain preserved. Graph maintenance
retains old IDs and neighbor annotations through scoped owner/task AST
reconciliation, including the unchanged conditional override and its fallback;
it is not full-corpus re-extraction. Tools are committed before consumer
adoption; root README changes only two aggregate rows. No push or host-port
edit/build/launch is included, and frozen Release remains protected.

Next read-only lead: **`func_150DF920`**, the same owner, **172 words/frame
112**, VA `0x150DF920..0x150DFBD0`, ROM `0x10CDD0..0x10D080`. Recover its
resource/table state, loops and complete incoming ABI before a candidate.
Its zero-return source remains unchanged and uncredited. The wider 90% goal
stays active, with 103 more accepted matches required.
