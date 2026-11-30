# Record six-part effect initializer guarded byte match - 2026-11-29

Accepted production is **4,750 / 5,528 (85.93%) total**, **4,077 / 4,855
(83.98%) Game**, Init **492/492**, Debugger **181/181**, zero address drift
and **778 different**. This adds one byte-exact C function; conversion rows
and denominators are unchanged. **226 more** reach 90% at **4,976 / 5,528**.
The overall goal remains active. Tools commit `cc0ea056a10b7d4f1436fb3376be4272cf0b9041` precedes adoption.

`func_15014B60` in `conker/src/game_40490.c` replaces its zero-return stub
with the complete six-part effect initializer: **259 words / 1,036 bytes**,
VA `0x15014B60..0x15014F6C`, ROM `0x42010..0x4241C`, no alignment. All words
originate in semantic C with unchanged O2/g3 and the original **216-byte frame**.
**237 words match directly; 22 guards normalize two closed scheduling regions**,
including 11 relocation-bearing rows. There are no insertions or omissions.
The supported ABI is `s32(DispatchRecord40490 *)`, with 52-byte record stride.

The callback marks byte +0x16 with mask 4, records the input pointer and enabled
byte, and captures three signed 16-bit coordinates as floats before any counter or
PRNG call. Three `osGetCount` / `func_150ADA20` pairs supply unsigned products;
each low 16 result is converted to float, scaled by its own backed coefficient,
then by 360. Four later scale fields come from repeated unsigned 16-bit halves of
record words +0x18/+0x1C. The integer constructor position is reloaded after
the third PRNG call, preserving mutations between the two position snapshots.

| Packet offset | Constrained field |
| --- | --- |
| 00..08 | Three initial signed-coordinate floats |
| 0C..14 | Three independently sampled rotation values |
| 18..20 | Three packed-halfword scales |
| 24..38 | Six child pointers, including null results |
| 3C | Final packed-halfword scale |
| 40 | Original record pointer |
| 44 | Enabled byte, set to 1 |
| 45..47 | Three unwritten tail-padding bytes, copied by retail |

Each of six iterations resets the first five bytes of the existing six-byte
`Header` to `(2,-1,300,0)` and passes its stable address with a stable 12-byte
`Header2` position to `func_151602C0`. The sixth descriptor byte is unwritten
on first use and is preserved when the provider subsequently writes it.
Mode `D_800BE9F0 == 64` selects `(255,0,0)`; otherwise the current RGB triple
is read from the exact 18-byte table at `D_800A0938`. Mode is reloaded on every
iteration, and constructor mutations of the private header/position remain
visible to later calls. All six returned handles are stored, including null.

The final factory call is `(300,-1,0x2E,-1,0,0x29,72,255,0)`. On success,
all 72 bytes are copied to result+0x28, transferring the six child handles.
On failure, each nonnull handle is passed to `func_1516972C` in slot order.
Both paths return 1. No unrequested deduplication or extra cleanup is added.
The legacy seventh factory argument remains an explicitly pointer-typed size
word. The input pointer variable is reused only after its last record read.

The sole literal callback is `D_80082E30[22]`, VA `0x80082E88`, ROM `0x227948`.
No aligned direct JAL targets it. Original 45-word `func_15013000` supplies the
record pointer in its JALR delay at `0x1501307C` and ignores the result. Its
existing typed C interface and compiled body are unchanged. The private child
prototype matches the existing provider's `Header*`, `Header2*`, four s32,
two u8, s32, u8, s32 argument words and `struct225*` result.

The first candidate emitted 257 words/frame 216 with nine saved GPRs. Explicit
RGB temporaries alone did not recover retail allocation. Reusing the counter
word for blue recovered all ten saved-register lifetimes and 259 words, initially
with frame 224. Reusing the input pointer for the final factory result recovered
frame 216 and the complete original stack layout. Renaming the reused word to
`value` and adding its lifetime comment leave every emitted word/relocation equal.

The first derived transform hoists two independent coefficient HI16/LO16 pairs
before the third unsigned conversion, retaining the internal branch and its
2^32 correction constant. F0/F2 are not consumed until after this region. All
three moved symbol pairs keep their identities; guard metadata moves with the
instructions. The second transform stores the returned child handle before
index advancement and moves pointer advancement to the branch delay, adjusting
the earlier store offset by +4. It preserves the address, value and loop target.
Derivation completes before retail lookup; replay tests prohibit retail reads
during derivation and check every expected/replacement relocation row.

All **31 neighboring functions**, owner pools, and two original ASM neighbors
remain unchanged. Both complete-owner padders equal independently assembled
original code and the actual five-stage Make recipe. All **88 stale-word and
relocation controls** reject bad guards. **16 actual GNU links** cover entry
rebases and signed-LO seams. The owner remains 32 compiled functions / 30 active
C definitions. The readonly palette and seven float words have physical
`.game_data` backing checked against pristine ROM. The mode symbol is explicitly
SHN_ABS at fixed RAM address with no allocated ELF backing; no initial value is
inferred from that symbol tag.

Fresh qualification in each tools root:

- **936 cases / 2,808 guest executions**, all 64 child-null masks, all flag bytes,
  signed-coordinate limits, unsigned product/mask limits, retail coefficients,
  IEEE values, staged mutations, aliases and 27 faults. All **236 reachable words**
  execute; 23 masked unsigned-correction words are proven unreachable. Original
  and guarded complete machine/ordered traces agree through **462 access-cut
  pairs**. All72 copied payload bytes and all6 descriptor bytes compare, with
  **256 distinct payload-padding triplets** seeded from existing stack bytes.
  Ten effective instruction controls detect semantic mistakes.
- **128 connected cases / 384 executions**, plus six empty/null callback runs,
  execute original dispatcher 45/45, child wrapper 47/47, destructor 28/28,
  factory 49/47 and memcpy 11/11 instructions. Tests cover actor creation failure,
  wrapper allocation failure with actor release, and both destructor callback
  and fallback paths. The destructor's method-table stride is 52 bytes, confirmed
  from its original instructions. Clock, PRNG and heap-provider leaves remain
  explicit contracts; full CP0/heap/gameplay behavior is not claimed.
- **805 SDK32 cases per wrapper/profile / 4,830 executions** compile the exact C
  in separate caller/target/provider TUs at O0/O2/O3 with strict aliasing, LTO
  ABI checks, trapping UBSan and binary32 SSE. Both direct and existing C caller
  wrappers pass. All 69 initialized payload bytes and the remaining public state
  compare. Native checks exclude the three indeterminate payload-padding bytes
  and initial descriptor padding, then verify descriptor byte 5 once the provider
  initializes it. All 64 null masks and eight effective source controls pass.
  Native NaN-payload identity is not claimed.
- Four preinstall tests and three installed tests per root prove closed imports
  and data from the selected tools copy. Installed execution adds 1,872 runs from
  the actual production ELF/object and repeats the live-source native tests.
  The 255 immutable qualification snapshots are explicitly reused, not relabeled
  as fresh checks. The real dirty sibling Tools checkout is preserved; its
  independent frozen overlay supplies the second-root replay.

Independent original-ASM and C complete images agree. The strict prediction
explains **906 changed bytes: 798 code and 108 metadata**, with **zero exclusions**.
Only target extent 12 -> 1036 and six named serialization cycles change:
`(D_8009669C,D_8009626C,D_800A81DC)`, `(D_80096698,D_80096268)`,
`(func_15138424,func_151D8DB4)`, `(D_800966A8,func_15080CF4)`,
`(D_800966A0,D_800E1080)`, `(D_800966A4,D_800A8A84)`.
Every other named definition, address, extent, body and string multiplicity is
preserved. All **189,088 protected Game-data bytes / 720 owners** remain exact.
Production ELF SHA256:
`78ff96805f95102d84adab57bf6d81820f94a4ad101bb9e2a363b64ff7191022`.

Claude calls: 0; the bounded source experiments and independent execution
models resolved this routine without advisory review. Codex is the only writer.
Host applicability is sampled read-only, with Release frozen and no host build
or launch. Graphify uses a scoped AST merge retaining all previous IDs; actual
commit-hook producers are observed until terminal before restoring qualification
metadata and sealing the next baseline. Read the ignored N119 private bank's
final-checkpoint.json and RESUME_HERE.md for exact commit/graph/next-target pins.
Keep func_1514EECC parked. The overall 90% goal remains active; no push is performed.
