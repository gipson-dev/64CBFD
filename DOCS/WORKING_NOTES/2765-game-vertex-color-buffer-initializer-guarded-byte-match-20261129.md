# Vertex-color buffer initializer guarded byte match - 2026-11-29

Accepted production is **4,745 / 5,528 (85.84%) total**, **4,072 / 4,855
(83.87%) Game**, Init **492/492**, Debugger **181/181**, zero address drift
and **783 different**. One matching C function is added; conversion rows and
denominators are unchanged. **231 more** reach 90% at **4,976 / 5,528**.
The goal remains active. Tools commit `e05f19ce8044db341b3a972686a6c1244a8ea0cc` preceded source installation.

`func_150127B0` in `conker/src/game/generated_3FC60.c` replaces its false
zero-return placeholder with the complete vertex-color buffer initializer.
All **309 body words / 1,236 bytes** match, with **no alignment words** in
the **309-word slot**, VA `0x150127B0..0x15012C84`, ROM
`0x3FC60..0x40134`. The unchanged owner profile is **O2 without g3**.
Semantic C emits 309 words and the original **64-byte frame**. All S0-S7,
FP and RA saves/restores retain their original lifetime and frame slots.

The routine clears the indexed-output table pointer, reads control flags at
context+0x21, and conditionally builds the shared RGB stream. Bit1 sums four
32-bit source counts and appends non-null vertex sources. Bit2 sums unsigned
16-bit counts in 0xA0-byte records, builds unsigned16 stream offsets and
appends each non-empty record's vertices. Empty records receive 0xFFFF.
Bit4 allocates a per-group pointer table, per-group record tables and each
record's indexed RGB output. Each 12-byte descriptor supplies an indices
pointer at +4 and a signed count at +8. The first four groups use the fixed
vertex sources; later groups use source-record `i-4`, with vertex pointer
at +0x28. RGB comes from Vtx bytes12/13/14, stride16, into three-byte colors.
After successful shared allocation, the display-list scanner always runs.

All actual reloads are preserved: flags after allocation and the first-four
loop, fresh bit4 flags, callback-dependent pointers/counts, and per-component
index/output-pointer reads across byte stores. Size calculations retain
modulo32 arithmetic. The cursor is unsigned16; record loop bounds remain
signed32. Only the first shared allocation is checked for NULL. Later
allocation results remain unchecked. A null first fixed source clears the
shared base even if later sources are non-null. No allocation or null-base
behavior is repaired as part of this matching work.

Owner-local views qualify only observed fields: flags+0x21, source strideA0,
unsigned16 count+0x16, vertices+0x28, descriptor stride12 and fields+4/+8.
They do not claim complete canonical shared structures. The SDK supplies
`bzero(void *, int)`; the conflicting local declaration was removed. The
actual `allocate_memory` wrapper returns signed32 address bits, converted
explicitly through unsigned32 before a typed pointer. Its four argument
words are preserved. The existing collector/scanner interfaces are retained.

The supported target ABI is **void(void)**. The complete original 84-word
caller `func_1500E470` calls it at `0x1500E514`; its next JAL at `0x1500E51C`
overwrites both V0 and F0 before either is read. A local void prototype is
added in `game_3B920.c`. Its sole raw function, pools and complete padded
object remain unchanged. This is a static caller/interface audit and full
object comparison; complete initializer gameplay execution is not claimed.

Raw C is not byte-exact: 87 words agree at identical indices. **222 guarded
word normalizations**, including **65 relocation-aware rows**, serialize a
closed derivation from the C-generated stream. They cover V0/V1 and scratch
register roles, independent issue order, retained count-array/group-count
addresses, the descriptor coalescing copy, and branch displacements computed
from preserved source labels. All values remain freshly loaded at their
observed boundaries. There are **zero inserted or omitted output words**.
The derivation is completed before retail comparison; a focused test forbids
reading the retail binary while deriving it. CSV guards are checked against
the derived words and relocation lists. No retail-word table supplies the
replacement instructions. Every prior guard byte is retained.

Required literal bindings include the four count aliases
`D_800B0E44/48/4C = D_800B0E40 + 4/8/12` and the pool-table end
`D_800BE520 = D_800BE510 + 16`. All22 owner-local globals were checked as
SHN_ABS symbols with no allocated backing in this ELF. Their symbol class
does not establish startup values or initialized ROM payload.

Each selected tools root passes four fresh preinstall checks:

- **882 original/raw executions** over441 independent-model cases cover
  flags, missing sources, negative/empty record counts, allocations and
  callback mutations. Additional **126 executions** connect the actual
  149-word collector and46-word scanner;89 provider words are reached.
  This is not a complete provider-coverage claim.
- **34 guest overlap/wrap executions** exercise index/count/output-pointer,
  source-RGB and index-pointer aliases, plus cursors32768/65535. **198
  census/control executions** reach307 words in each309-word stream. The
  other two retail words at+174/+230 are unreachable branch-likely clones,
  checked for no incoming internal edge. The raw clones are+170/+22C.
- **896 original/guarded executions** compare complete memory, GPR/FPR,
  HI/LO, calls/events and access traces, including108 fault cases. **176
  sampled access-cut pairs** match. Result channels are not masked. Raw
  incidental-register/private-access identity is not claimed.
- **1,005 SDK32 executions**,335 each at O0/O2/O3, compile the exact semantic
  body with separate caller/provider TUs, strict aliasing, LTO ABI checks
  and trapping UBSan. Every initialized public byte is compared directly;
  helper-argument checksums are also checked. Three source mutations fail.
  Typed fields are transported between guest-big-endian fixture data and
  native endian layout. Unchecked null and artificial invalid aliases are
  guest cases, not portable native fault claims.
- Both complete-owner padders, the actual three-stage Make recipe and an
  independently assembled original owner agree. All three target-owner
  neighbors, pools and original guards are unchanged. **888 stale-word and
  relocation controls** reject altered guards. **16 GNU links** cross four
  data HI16/LO16 seams and four entry placements while preserving aliases.

An additional private boundary screen runs **63 executions /21 cases** over
signed32 extrema, unsigned16 high bits, group counts128/255, unsigned indices
and overflowing four-count sums. Original, raw C and guarded streams agree
with the model. Three arithmetic/width controls fail. Huge positive counts
stop at declared memory boundaries; complete huge iterations are not claimed.

Independent original-ASM and generated-C full images agree. The complete
forward prediction explains **1,083 changed bytes:956 code and127 metadata**,
with **zero exclusions**. Target symbol size changes8->1236. Explicit symbol
and string swaps are D_800BE5E0/D_800BE9B0, D_800B0E4C/osMotorStop,
D_800B0E48/D_800A0CB4, func_150FE7D4/func_151D9534, and
func_15160B74/D_800AB44C. All other named definitions, bodies, addresses,
extents and string multiplicities remain intact. All **189,088 protected
Game-data bytes /720 owners** remain byte-exact.

Both roots then pass three installed checks, including **128 executions**
of the actual production ELF/object and **1,005 fresh SDK32 executions**
of the live installed source per root. Thirty immutable qualified snapshots
are explicitly reused per root rather than counted as fresh checks. The
packet has20 task files, with324/325 preinstall and314/315 installed imports
and332/330 equal tool-data inputs; the extra import is the verified empty
namespace-isolation shim. All tooling imports come from the selected root.
Native nonce/hash/time-bound preflights check4,733 inputs and4,304 snapshots.
Replay outputs are separate from the preserved earlier private evidence.

One bounded, tool-free Claude advisory found no concrete semantic mismatch.
Its proposed group-count cache across effectful helpers was rejected; the
stale-size native control demonstrates the changed behavior. A single g3
diagnostic changed the scanner length, so the production profile was retained.
The real dirty tools sibling's356 dependency paths, two recorded extra states,
status and HEAD are unchanged. Host applicability sampling is read-only;
active host inclusion remains unverified, with no copy, build or launch.
Release stays frozen. No hardware/trap or gameplay acceptance is inferred.

Graph refresh preserves prior IDs, proof fields and source classification,
including after commit-hook producers finish. The final immutable bank and
continuation receipts live in
`conker/build/game-vertex-color-buffer-150127b0-private/`. README receives
aggregate rows only. No push is performed; continue toward90% total.
