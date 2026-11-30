# Record radial-effect initializer guarded byte match - 2026-11-29

Accepted production is **4,746 / 5,528 (85.85%) total**, **4,073 / 4,855
(83.89%) Game**, Init **492/492**, Debugger **181/181**, zero address drift
and **782 different**. One matching C function is added. Conversion rows and
denominators are unchanged; **230 more** reach90% at **4,976 / 5,528**.
The overall goal remains active. Tools commit `d4fa11b487f11ee6abd82dd2558b03d663bd34b5` precedes adoption.

`func_15013DE8` in `conker/src/game_40490.c` replaces its zero-return stub
with the complete record radial-effect initializer. It matches **109 body
words /436bytes**, with no alignment words, VA `0x15013DE8..0x15013F9C`,
ROM `0x41298..0x4144C`. Semantic C emits109 words and the original120-byte
frame using the unchanged **O2/g3** profile. **105 words match directly**.

The routine sets mask0x04 in record byte+0x16, converts three signed16 positions at
+0/+2/+4 to floats, and scales signed16 parameters+6/+8 by the original
float constants. It constructs the observed72-byte consumer packet, with
codes0x6231/0x1A4D, duration300, black first RGB, alpha255 and second RGB
`((u32)random %56+200,255,0)`. Remaining observed fixed fields retain their
original zeros and float constants. After the PRNG call it loads the five
late scale constants, computes the derived parameters and reloads the mode
word+0x18. It calls `func_15149550` with packet,10,1, mode2 for nonzero or1
for zero,255,1, ignores its pointer result and returns1.

The supported ABI is **s32(struct16 *)**. The sole literal callback entry is
`D_80082ECC[14]`, initialized at VA `0x80082F04`, ROM `0x2279C4`. There are
no aligned direct JAL sites for this target in the pristine image. The entire
original16-word dispatcher `func_1501396C` preserves A0 through JALR at
`0x15013990`, then writes return1. Its local table type and call now pass the
record explicitly; the complete raw and padded dispatcher remain unchanged.
This preserves the legacy pointer ABI without claiming that the shared
struct16 header is a canonical description of every record field.

The original186-word consumer constrains the local packet layout. Its fourth
argument is unsigned8, as demonstrated by the original home-byte reload.
Using signed32 for that argument emitted108 words and omitted the retail
byte mask; the recovered byte prototype emits the correct109. The caller
still returns1 after arbitrary consumer-result/register poisons. All69
initialized packet bytes are observed; packet padding+0x35..0x37 is not read
by the original consumer and receives no invented C initialization.

Four expected-word guards swap two independent private-frame store pairs:
function+0x4C/+0x50 stores two non-overlapping halfwords at SP+0x50/+0x52;
+0x15C/+0x160 stores independent floats at SP+0x40/+0x48. Each instruction
only reads its source register/SP and writes a distinct private location.
The complete result is derived from the compiler stream before any retail
lookup; a focused test forbids reading the retail binary while deriving it.
The CSV is checked against those derived words. There are no relocation
guards, inserted/omitted words, fake volatile accesses, inline assembly body,
or compiler-profile changes. Every prior CSV byte is retained. Three bounded
source-order probes were worse and remain historical private diagnostics.

All31 neighboring compiled functions and owner pools are unchanged. Two of
those neighbors, `func_150151D4` and `func_15015354`, remain original
GLOBAL_ASM entries; the owner has32 compiled functions and30 C definitions.
Both full-owner padders agree. The generated-padder layout reference is
reconstructed from original retail slots; it supplies addresses rather than
replacement code. The complete real five-stage preprocessing/compiler/
postprocessing/padding/assembly Make recipe matches an independent original
ASM owner. Sixteen stale expected-word/relocation controls reject bad guards.

Each tools root passes four fresh preinstall tests:

- **584 cases /1,752 original/raw/guarded executions** check signed16 and
  full32 boundaries, all256 flag values, actual retail floats and unusual
  IEEE payloads, aliases, callback mutations, full packet/public effects,
  result1 and all saved registers. All109 words are reached in each stream.
  Original/guarded complete machine/access/event traces agree, including
  **162 access-cut pairs**. Four instruction mutations are effective.
- **96 connected cases /288 executions**, plus six null callback runs,
  execute all16 original dispatcher words and169 of186 original consumer
  words. The entire consumer is present; complete provider path coverage is
  not claimed. Independent80-byte consumer output and factory arguments
  match. Target-result poisoning is ignored by the original dispatcher.
  PRNG/region/factory/memcpy hooks remain explicit; the18-word handwritten
  PRNG is statically audited rather than guest-executed in this suite.
- **547 SDK32 cases per O0/O2/O3 /1,641 executions** compile the exact C
  with separate caller/provider TUs, strict aliasing, LTO ABI checks,
  trapping UBSan and binary32 SSE arithmetic. Every initialized packet byte,
  every64-byte record byte and all ten globals compare directly. Helper
  order and every argument are checked. Four source mutations fail with42.
  Literal-address aliases and NaN payload identity remain guest checks.
- **16 actual GNU links** cross four entry placements and four signed-LO
  seams. Original and both guarded streams agree; raw GNU links agree with
  independent binding predictions. Ten contiguous float offsets are retained.

The ten float symbols have SHN_ABS tags but verified initialized physical
backing in `.game_data`; the callback table pointer is likewise backed.
No symbol-class inference substitutes for inspecting those literal bytes.
All original float words are included in the guest and native corpus.

Independent original-ASM and C full images agree. The complete prediction
explains **517 changed bytes:354 code and163 metadata**, with **zero
exclusions**. Only target size12->436 and nine explicit named symbol/string
serialization cycles change. See
`tools/experiments/game_record_radial_effect_15013de8_image.py` for the exact
cycles. Every other named definition,
address, extent, body and string multiplicity is preserved. All **189,088
protected Game-data bytes /720 owners** remain byte-exact.

Both roots then pass three installed tests, including **1,168 executions**
of the actual production ELF/object and **1,641 fresh SDK32 executions**
of the live source per root. The196 immutable private snapshots are explicitly
reused rather than counted as fresh tests. There are18 task files; preinstall
imports are322/323 and installed
imports314/315, with
330/328 equal tool-data
inputs. The additional import is the verified empty isolation shim. All tool
imports and child-tool command paths select the intended tools root. Nonce,
hash and time-bound native preflights check4,758 inputs,4,329 frozen copies
and196 qualified snapshots. All task files use repository LF line endings;
the earlier pre-normalization receipts are archived. Replay outputs preserve
the sealed earlier evidence.

Production Make, progress CSV and fresh recount pass; only the one owner
object and linked ELF change. The actual dirty tools sibling's356 dependency
paths, two extra states, status and HEAD remain unchanged. Routine work used
zero Claude calls. Host applicability is checked read-only, with no host
copy, build or launch and Release frozen. No hardware/FCSR/exception-EPC or
gameplay acceptance is inferred from these bounded checks.

Graph refresh retains prior IDs, qualification fields and current C-definition
classification, including after detached commit-hook producers finish. The
final bank and continuation receipts live in
`conker/build/game-record-radial-effect-15013de8-private/`. README receives
aggregate rows only. No push; continue toward90% total.
