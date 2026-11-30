# Record transformed-effect initializer guarded byte match - 2026-11-29

Accepted production is **4,748 / 5,528 (85.89%) total**, **4,075 / 4,855
(83.93%) Game**, Init **492/492**, Debugger **181/181**, zero address drift
and **780 different**. One matching function is added; conversion rows and
denominators are unchanged. **228 more** reach 90% at **4,976 / 5,528**.
The overall goal remains active. Tools commit `f046bc57e76c9a3381deef86344b89919fe70549` precedes adoption.

`func_150144B8` in `conker/src/game_40490.c` replaces its zero-return stub
with the complete transformed-effect initializer: **165 words / 660 bytes**,
no alignment, VA `0x150144B8..0x1501474C`, ROM `0x41968..0x41BFC`.
Semantic C emits all 165 words and the original **192-byte frame** using
unchanged **O2/g3**. **159 words match directly**; six derived guards compact
one closed private workspace. The supported ABI is **s32(DispatchRecord40490 *)**.

The routine sets mask 0x04 in record byte+0x16, then returns 1 when signed 32
`D_80082FA0 >= 2`. Otherwise it builds a rotation matrix from record floats
+0x0C/+0x10 and zero, transforms `(0,100,0)`, and obtains two direction values.
Those values are scaled by the original `D_80096688` coefficient. It snapshots
the low two bytes of word+0x18 as minimum/range before the PRNG call and selects
`(u32)random % (range+1) + minimum`. The bounded divisor is always 1..256.
It reloads the remaining parameter bytes after the appropriate helper calls.

The complete 56-byte payload has the following constrained fields:

| Offset | Recovered value |
| --- | --- |
| 0x00 | Original record pointer |
| 0x04 | Selected unsigned value |
| 0x08 / 0x0C | Snapshotted minimum / extra range |
| 0x10 / 0x12 | Two halfwords from word+0x18 bits 16..23 / bits 24..31, reloaded after PRNG |
| 0x14 / 0x18 | Word+0x1C bits 0..7 / bits 8..15, each scaled by 1/64 |
| 0x1C / 0x20 | Direction helper results scaled by `D_80096688` |
| 0x24 | Float result of `func_150484A0` on signed 16 record+6/+8 |
| 0x28 | Word+0x1C bits 16..23 reloaded after that call, scaled by 1/256 and `D_8009668C` |
| 0x2C | Word+0x1C bits 24..31 converted to float |
| 0x30 | Single-precision reciprocal of the preceding field |
| 0x34 | Signed 16 record+8 multiplied by that reciprocal before the atan call |

It submits `(300,-1,0x2A,-1,0,0,56,255,0)` to `func_15149130` and copies
all 56 payload bytes to a nonnull result+0x28. It returns 1 regardless of
allocation success. The legacy factory size argument remains explicitly
pointer-typed; no shared header repair or pointer dereference was invented.
The input pointer variable is reused for the factory result only after its
last record read. All payload bytes are initialized, including zero-duration
IEEE infinity/NaN behavior. Native NaN payload identity is not claimed.

The sole literal callback entry is `D_80082E30[20]`, VA `0x80082E80`, ROM
`0x227940`. No aligned direct JAL to the target exists in the pristine image.
The original 45-word `func_15013000` dispatcher supplies the 52-byte-stride
record pointer in the JALR delay at `0x1501307C` and ignores return registers.
Its existing typed C interface and entire compiled body remain unchanged.

The first candidate emitted 165 words with a 200-byte frame. Reusing the
input pointer recovered frame 192 and 159 direct words. Scoped result and
alternate aggregate/array layouts did not improve the remaining placement.
The six guards change only SP-derived point/matrix address materializations
at function offsets 0x18,0x50,0x54,0x58,0x70,0x7C, subtracting four bytes.
Pure derivation starts the 76-byte workspace immediately after the saved
S0/RA area at SP+0x38: 12 point bytes followed by 64 matrix bytes. It stays
disjoint from argument homes, saved registers, and the payload at SP+0x88.
All six references are closed, with no direct target loads/stores into this
workspace. The original providers constrain its bounded accesses. The result
is derived before retail lookup; a test forbids reading the retail binary
during derivation. There are **zero relocation guards, insertions or omissions**,
no fake volatile, synthetic padding, inline ASM body, or profile changes.
Every prior guard CSV byte is retained.

All **31 neighboring functions** and owner pools remain unchanged. The owner
has 32 compiled functions /30 active C definitions and retains original ASM
neighbors `func_150151D4` / `func_15015354`. Both full-owner padders, independent
original-ASM assembly, and the real five-stage preprocessing/compiler/
postprocessing/padding/assembly Make recipe agree. The generated padder's
original-slot reference supplies addresses, not replacement code. Twenty-four
stale-word/relocation controls reject invalid guards.

Both tools roots pass four fresh preinstall tests each:

- **2,258 cases / 6,774 guest executions**, with all 256 range/flag bytes,
  unsigned PRNG boundaries, signed modes/dimensions, actual retail coefficients,
  IEEE cases, staged helper mutations, aliases, 18 faults and all 56 payload
  bytes. All **151 normally reachable words** execute in each stream. Fourteen
  words are proven unreachable: 12 masked unsigned-conversion corrections,
  one zero-divisor break, and one no-incoming-edge clone. The raw model uses
  its own workspace addresses. Original/guarded complete state and access/event
  traces agree, including **105 access-cut pairs**. Ten instruction controls work.
- **384 connected cases / 1,152 executions**, plus six empty/null callback
  runs, execute the original dispatcher, rotation, point, direction, factory
  and memcpy routines. Present/reached counts are caller 45/45, target 165/151,
  rotation 84/83, point 40/40, direction 38/37, factory 49/47, copy 11/11. The
  original rotation's split frame and six FP saves remain intact. Explicit
  trig/atan/PRNG/allocator/zero hooks are programmable contracts; retail trig
  accuracy and complete provider-path coverage are not claimed. Independent
  single-precision matrix/direction/packet expressions agree. Float-only trig
  callees preserve the unused third home where the handwritten rotation kernel
  saves A0; original trig instructions have no stores, calls, or A0/A1/A2/A3/SP
  reads. Original/guarded complete machine and traces agree.
- **2,025 SDK32 cases per wrapper/profile / 12,150 executions** compile the
  exact C in separate caller/provider TUs at O0/O2/O3, with strict aliasing,
  LTO ABI checks, trapping UBSan and binary 32 SSE. Both direct typed and existing
  C dispatcher calls pass. All 56 payload bytes,128 record bytes,128 output
  bytes and three globals compare directly. Helper order, every argument and
  private matrix/point contents are checked. Six source controls fail with 42.
- **16 actual GNU links** cover four entry placements and signed-LO seams.
  Original and both guarded streams agree; raw links match independent binding
  predictions. Adjacent scale-word offsets remain intact.

All three target globals have verified initialized `.game_data` backing,
despite SHN_ABS symbol tags. Retail coefficients are approximately 0.017453292
and 0.785398185. Helper coefficients are independently checked against the
literal pristine ROM and frozen allocated Game data.

Independent original-ASM and C complete images agree. The strict prediction
explains **529 changed bytes:501 code and 28 metadata**, with **zero exclusions**.
Only target size 12->660 and two named serialization cycles change:
`(D_8009668C,D_8009625C)` and `(D_80096688,D_80096258,D_800A81C8)`.
All other named definitions, addresses, extents, bodies and string multiplicities
remain intact. All **189,088 protected Game-data bytes /720 owners** are exact.
Production ELF SHA256: `58f51eb9b377c69271f28682c0a56f0ccf6b9634163531359fe1165d0c4e3665`.

Both roots then pass three fresh installed tests each, including **4,516
executions** of the production ELF/padded object and **12,150 fresh native
executions** of the live source per root. The 226 immutable snapshots are
explicitly reused. The 20 task files use LF and single final newlines.
Preinstall imports are 323/324; installed
imports 314/315; equal tool-data inputs
332/330. The extra import
is the verified empty isolation shim. Closed imports/data and child commands
select each intended tools root. Fresh nonce/hash/time-bound native preflights
verify 4,802 inputs,4,373 frozen copies and 226 qualified snapshots.

Production Make/progress/recount and shared tools-check pass. Only this owner
object and linked ELF change. The actual dirty sibling's356 dependencies,
two extra states, native status and HEAD remain intact. No Claude call was
needed. Host applicability is sampled read-only; no host edits/build/launch,
and Release remains frozen. No hardware FCSR/EPC or gameplay acceptance is
inferred from bounded guest/native checks.

Graph publication retains prior IDs and qualification fields, verifies the 30
current C definitions and preserves both assembly neighbors. Actual detached
hook producers must finish before final retained-ID publication. The committed
bank/handoff is `conker/build/game-record-transformed-effect-150144b8-private/`.
README receives aggregate rows only. No push; continue toward 90% total.
