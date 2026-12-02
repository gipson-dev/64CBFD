# 2816 - Player ground ring spawner guarded match

Date: 2026-12-01. Target `func_1515AF90`, owner `generated_188440`.

Replaced the zero-return placeholder with the complete semantic C ground-effect
spawner. Its **163 words / 652 bytes** now match retail in the original
**208-byte frame**. This is a guarded C match: raw C emits 160 words;
76 expected-word rows normalize registers and independent scheduling. Four
insertions retain two retail NOPs and two private payload reloads. One omission
removes an unescaped dead cosine spill. No assembly, layout, compiler profile,
conversion row, helper body or protected data was changed.

Production: **4,791/5,525 (86.71%) total**, Game **4,118/4,852 (84.87%)**.
Init492/492 and Debugger181/181 remain exact. Zero address drift,734different;
**182 more matches to4,973/5,525 for90%**. The denominator and converted-byte
statistics are unchanged. The broader90% goal remains active.

## Recovered interface and behavior

The entry is `void func_1515AF90(s16 slot)`. The incoming word is homed first;
its signed low halfword is read only after the opening RNG gate. The sole
original direct caller is the complete11-word `func_1515BA1C` wrapper. Its
return is ignored by the camera state routine `func_151236D0`.

Both the wrapper definition and its declaration in game_14FF90.c are now void.
The declaration change is separately audited across that entire dependent
owner: all45 raw functions/bindings/pools remain unchanged, and its complete
padded object is byte-for-byte identical to frozen production. The wrapper's
entire original code is unchanged too. No shared-header repair was needed.

On an RNG value whose low nibble is zero, the routine selects a player using
stride0x9A0 and caches the position at player+0x2F8. It converts the value at
player+0x380 using D_800A6420, adds an unsigned RNG remainder modulo41 minus20,
and narrows the angle to s16. Radius is floatRNG*1903+107. Two byte-angle sine
lookups produce offsets for a randomized ring around that cached position.
The native source uses the existing struct108 and struct260 types. Its copied
HeightResult71820 declaration is identical to the collision helper's view.

The first collision query starts at entry-SP-100; its result starts12bytes
later. The query has three floats followed by the actual36-byte result,
**48bytes total**. Height19500, initial result height-10000, zero metadata,
flags/state and final value are preserved. Success caches the returned upper
height; failure clears the accepted flag. A successful first query triggers
another query at entry-SP-148 using the live player height and threshold
playerY+(-250). Its returned height or the fallback threshold supplies Y.

The subsequent unused float-RNG call is preserved even after a first-query
failure. Scale is still evaluated as195*D_800A6434 and the next payload word is
zero. Accepted queries allocate through func_151491F4 with duration
(unsignedRNG%61)+5 and arguments -1,12,1,7,24,255,0. A nonnull result receives
all24 payload bytes at result+0x28: X,Y,Z,scale,zero,upperHeight. The payload
starts at entry-SP-28. Allocation failure skips the copy.

The six original symbol/value bindings are verified against the frozen ELF:
D_800A6420=3F360B61, D_800A6424=44EDE000, D_800A6428=46985800,
D_800A642C=C61C4000, D_800A6430=C61C4000 and D_800A6434=3A83126F.
The two equal -10000 constants retain their distinct original symbols.

## Normalization and semantic scope

Raw and retail bodies agree on all six reachable branch paths. Every helper
may clobber volatile o32 state, replace public values, and observe/rewrite all
48bytes of any previously escaped query on later calls. Exact physical query
and payload addresses agree. FP expression trees preserve operand order;
independent FP operations and ordinary per-address reads may be rescheduled
between calls. No commutative floating-operand rewrite is needed.

The explicit map inserts NOPs after raw words28/30, inserts the original
payload reloads after words67/71, and omits the unescaped cosine store at raw
word56. Of the aligned emitting words,85 already equal retail. Four insertions
and one omission explain the160-to163 length change. This is reconstruction
with proved guards, rather than a claim that the unmodified compiler output is
already byte exact. All163 guarded words and every relocation equal the
independently assembled original. Ten deliberate ISA/proof errors fail.

The raw proof covers ordinary valid disjoint storage, helper ABI and
nontrapping FP. It does not claim MMIO, asynchronous-memory, enabled-trap or
fault-prefix equivalence. Native cast tests keep the heading conversion in its
defined range. Unidentified local gaps retain neutral names and are not given
invented gameplay purposes. Retail matching does not establish host parity.

## Qualification evidence

- 277 cases /1,108 guest executions across original,raw and both padded
  streams. All163 original words are reached. Checks include gate rejection,
  signed/high-word slot inputs, unsigned remainders, both query outcomes,
  allocation failure, helper mutations, every escaped query byte and payload.
- 272 valid-slot SDK32 C cases at O0/O2/O3:816 executions with UBSan, strict
  aliasing and no inlining. All top-level calls, payload words, allocation
  arguments and public player/output state agree with ISA-checked rows.
  All six C mutations fail. Native code observes only the26 initialized input
  bytes of a new query; its22 opaque input bytes are never read as values.
- 320 connected cases /1,280 executions, including160 wrapper cases, run the
  original43-word RNG pair,27-word sine,28-word allocation wrapper,49-word
  allocation core and11-word memcpy. Independent seed transitions, top-level
  calls and final payload agree. All256 sine inputs are checked separately.
  The fixed enabled=1 argument excludes the two instructions of the factory's
  alternative priority branch. Allocator, bzero and geometry services remain
  bounded providers; no complete engine/hardware claim is made.
- The original collision selector is separately checked in384 cases. All159
  statically reachable words of its161-word slot are reached; the two duplicate
  moves at15046AAC/15046BAC are unreachable after branch-likely scheduling.
  All36 result bytes, early rejection, low-byte provider statuses, height
  selection and flag clearing agree with an independent reference. Structure
  copies are inlined retail loops; underlying geometry providers stay modeled.
- Both complete padders equal independent original-assembly substitution
  byte for byte across the owner. All11 raw/padded neighbors and literal pools
  remain unchanged. Stale expected words and a removed reload are detected.
- The actual three-stage stock O2/g3/mips2/o32 Make recipe passes. Every compact
  byte is explained, including39 source-record timestamps. The dependent caller
  also passes both complete five-stage recipes. Sixteen real GNU links check
  25 relocation sites, including14 HI/LO sites and carry boundaries.
- Independent original-ASM and actual-C full images are identical. Exactly655
  baseline bytes change:505 target-code bytes and150 metadata bytes. The only
  definition change is target size12to652. Nine symbol-order positions and the
  corresponding string permutation are derived from the independent ASM link.
  There is no ELF growth, address drift or comparison exclusion. Every other
  loaded byte stays unchanged. Protected Game data:189,088bytes /720owners,
  SHA-2560bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670.
- Fresh primary/isolated preinstall suites pass four tests with11 equal reports;
  installed suites pass four tests with seven equal reports. Shared tools-check
  passes. All observed tools code/data is frozen or task-pinned. The real dirty
  sibling tools checkout remains unchanged. Reused full-image receipts are
  explicitly labeled; historical neighbor suites are not called fresh checks.

Source SHA-256: f3d2e8dcc34252ef61e163c282a36d4ea62423465e927a212eb920d7c7bcc60e.
Raw owner: 9eb450d9a847026d2ca2b39e7832cfeedece976edf277989ad2dc0383485e23c.
Padded owner: 696791bb2c1e68c8f6f83755789d7bb8985ea606c5b0382c3cf9fe4f28607bd8.
Strict predicted/production ELF: e7ae79af7f7f25124e0a3140a6c3e8058498b51ed6d4c8e8cb54a415ac73510a.
Tools commit: 97a008deac0d0ad60051588c57b4f4625829e5a7.

Evidence: conker/build/game-ground-ring-spawn-1515af90-n166-private/.
Baseline, qualified-snapshot and qualified-inputs remain immutable. The64
qualified artifacts and17 published task files have independent fingerprints.
Tools commit precedes consumer. Graph refresh retains all prior IDs and audits
current C definitions; its reconciliation is scoped AST work, not full corpus
extraction. README changes are aggregate rows only. No host edits/builds/launches;
Release remains frozen. Claude calls0.

Next: qualify func_1515B674 in generated_188440. Preserve parked candidates,
all frozen evidence banks and the host Release checkpoint. Keep the90% goal active.
