# 2821 - Actor slot link clearer guarded C match

Accepted 2026-12-02. `func_15060D54`, in the normal C owner `game_83300.c`,
now has its complete semantic C body and correct `void (struct127 *)` interface.
All **117 words / 468 bytes** match retail with **no stack frame**. The compiler
emits 114 words; **83 aligned words emit directly**, with 31 checked guards and
three scheduling insertions. There are no omissions or profile changes.

Production is **4,796/5,525 (86.81%) total**, Game **4,123/4,852 (84.98%)**.
Init remains 492/492 and Debugger 181/181. Zero address drift, 729 still differ;
**177 more matches to 4,973/5,525 for 90%**. Converted rows/bytes are unchanged.
The wider 90% goal remains active.

## Original interface and behavior

Original VA `15060D54..15060F28`, prepared `8E204..8E3D8`, SHA-256
`a2daac5f73a0d11b1d8101716a331006cd63cfd863ed189aaec1ac88ad17b21e`.
The census finds one direct JAL at **150611A8**, inside the original 176-word
`func_15060F28`, and no aligned pointer literals. Its delay slot passes saved
actor pointer S1 in A0. The caller immediately calls `func_15188AD0` without
using V0, so the recovered return type is void. Both the definition and the
owner-local forward declaration are repaired. No shared header changes are needed.
The production caller remains its unchanged 16-byte unfinished body; it is not
claimed matching by this target's original-caller window checks.

The argument is used only as an address. The routine derives this one-based
identity with retail's 32-bit arithmetic:

`truncate_toward_zero(signed32(argumentAddress - actorTableBase) / 812) + 1`.

The subtraction wraps before signed division. Occupied actors have a nonzero
signed word at +0, and their unsigned link byte is at +0x65. For each occupied
slot whose link equals that identity, the routine writes zero to the link.
It checks **25 table slots, 0 through 24**: slot 0 separately, followed by six
groups of four. Physical slot 25 remains untouched. Even a matching zero link
retains retail's zero store and access ordering.

The normal typed array is `D_800CC2D0[26]`, stride 0x32C/812. The measured
symbol aliases are `D_800CC335 = base + 101`, `D_800CC5FC = base + 812`, and
`D_800D121C = base + 25*812`. The source describes the 24-record subarray and
the separate first-slot byte with compatible local extern views; no data is added.
The existing numeric field `unk65` is retained, with the function comment
explaining its recovered one-based link role.

## Compiler shape and proof

The initial pointer-bound loop emitted 51 words; separately named endpoint
forms emitted 146/147 words, including unwanted remainder handling. A manually
expanded four-record loop was unrolled again and emitted 294 words. Those private
probes remain uncredited. A fixed 24-iteration indexed scan recovers retail's
four-record loop without changing the normal owner's stock compiler profile.
The chosen source also makes the wrapped subtraction explicit.

The 31 expected-word/relocation guards normalize the first-slot address setup,
closed temporary-register schedules and the measured end-pointer alias. Three
checked insertions restore the retail prefix extent. The complete normalized
owner equals an independent substitution of original assembly. All **88 other
raw and padded function bodies/bindings**, pools, and all old guard rows remain
unchanged. This includes the **18 existing GLOBAL_ASM references** in this owner.
The owner still contains unfinished routines; only this function gets new credit.

- The compositional symbolic proof checks three first-slot paths and 81 paths
  per four-record group, for six groups at four alias-preserving placements:
  **1,956 partition path checks**. Every ordered public read has an independent
  value, without a public nonaliasing assumption. Live loop registers, the next
  preloaded occupancy word, A0, saved GPRs/FPRs, SP and entry RA agree at each
  boundary, composing all 25 slots. Six defective instruction variants fail.
- The divisor is always 812, so all ten original BREAK words and their ten
  associated unreachable guard words remain unreachable. They are retained in
  the output, not omitted. Scope is ordinary valid actor storage without MMIO
  or asynchronous observers; the argument's complete 32-bit difference is modeled.
- **724 guest cases / 2,896 executions** pass across original, raw C, normal
  padding and actual-Make output. Coverage reaches 97/117 retail and 94/114 raw
  words; precisely the 20 proven-unreachable guard words are excluded from
  execution coverage. Cases cover every link byte in each slot, all 26 source
  slots, nonzero signed occupancy values, the untouched spare slot, unaligned,
  negative and wrapped argument differences, and high input GPR bits.
- **788 guest fault-prefix executions** preserve ordered public accesses and
  partial state. These qualify emitted instructions, not portable C fault semantics.
  Eight original two-instruction caller-window cases add **32 executions**,
  confirming A0 and the retained caller S1 pointer; the rest of the destroy caller
  remains outside this window's execution claim.
- **2,172 typed SDK32 C executions** pass at O0/O2/O3 with UBSan, strict aliasing
  and no inlining. Every byte of all 26 records is checked. Static assertions
  confirm the stride/link offset, actual native symbol aliases are checked, and
  six focused incorrect C variants fail.
- The actual normal-owner route has **five stages**: asm_processor preprocess,
  IDO CC, asm_processor postprocess, normal C padding and GNU assembly. The stock
  O2/g3/mips2/o32 profile is unchanged. Every compact object byte is predicted,
  including all **44 source-record timestamp fields**, with zero exclusions.
- **16 real GNU links** compare original, checked raw derivation, normal padding
  and actual-Make streams. Four placements preserve the measured table alias
  offsets and cross HI16/LO16 carry boundaries. All 117 words and 14 relocation
  sites agree; a counterfeit table extent is rejected.
- The independent original-ASM and C full-image links agree. Production equals
  the complete prediction: **340 changed bytes**, consisting of 338 target-code
  bytes and two symbol-size bytes, with no file growth or exclusions. Every other
  loaded byte, definition and address, including all 720 protected data owners
  (189,088 bytes), is preserved.
- Both tools roots pass four fresh pre-install tests with nine equal reports,
  then four installed tests with six equal reports. The imported code/data closure
  is fully pinned with no extensions. Shared tools-check passes. Historical
  unchanged neighbor checks are reused by fingerprints, not called fresh.

Source SHA-256: `b45938733e8b7fbd5b66449b8a752b81d8142b1f9bdf13fa9a8378396d017b62`.
Raw owner: `d7003373dfda703df0c61c3215f7739478b3ed6a49da12c964d5f5c8e5d9600c`.
Padded owner: `e9c84c5f90ea1fff9c8fde1860e8d7240b50363fc03a03a889ece66fbea4cd73`.
Independent predicted/production ELF: `635ec5e2b4211e70354bf82abd92b266cb971959a6712d241143ac67870a31da`.
Tools commit: `faf29394dce993d5b2e19df8b3dfc1de5ae8ee6d`.

Evidence: `conker/build/game-actor-slot-link-clearer-15060d54-n171-private/`.
The baseline preserves 5,624 inputs and 5,206 snapshots; 46 qualified artifacts
and 14 new public task files are separately pinned. The private audit's delayed
Windows read completed normally; an independent diagnostic rechecked every live
and frozen hash without drift. Old banks and the actual dirty sibling tools
checkout remain preserved. Graphify retains old IDs through scoped AST
reconciliation, not full-corpus extraction. Root README gets two aggregate rows.
No host changes/builds/launches; Release remains frozen. Claude calls 0.
Next select and qualify another remaining Game routine, preserving parked work.
