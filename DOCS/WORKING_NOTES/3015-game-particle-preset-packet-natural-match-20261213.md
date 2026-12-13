# Game particle preset packet natural match

Verified: 2026-12-13. `func_150B648C`, owner `generated_E2DA0`,
VA **0x150B648C..0x150B66DC**, ROM **0xE393C..0xE3B8C**.
The full body/slot is **148 words / 592 bytes**, frame **112 bytes**,
with no alignment tail. The recovered API is **void (u8 preset)**.

Complete semantic C replaces the zero-return placeholder and naturally
emits all 148 original words, including the original frame, saved-register
homes and local addresses. There are zero new guards, insertions, omissions,
profile changes, shared-header changes or Makefile changes. The other
11 raw and padded owner functions, their bindings/pools and all 123 prior
guard rows remain fixed. The unrelated `func_150B6110` stub receives no credit.

## Packet layout and source recovery

The particle creator copies a complete **64-byte source packet** and reads
its float words 5 and 6. The source therefore uses a complete 64-byte union:
a structured field view plus a real 16-float array view for that provider.
The direction occupies offsets 0..11; measured descriptor fields continue
through float offset 0x3C. A separate 12-byte SDK vertex supplies position.
The original objects are at **SP+0x30** and **SP+0x24** respectively.

Unknown meanings retain offset-based field names. Ten bytes at offsets
17, 18, 19, 29, 30, 31, 37, 57, 58 and 59 are retained padding. The source
does not initialize them. Binary checks compare their real stack contents;
native value comparisons explicitly exclude only these ten bytes.

The signed count table at `D_8009FC8E` has a measured **four-byte row
stride** and a halfword read at row offset 0. Declaring `s16[][2]` and using
`[preset][0]` recovers the original address arithmetic naturally. A flat
`s16[preset * 2]` expression made the compiler retain a separate promoted
selector and emit 151 words / frame 120. Named signed/unsigned selectors,
switches and scalar casts either retained the frame difference or left
word differences. All probes are retained. The two-halfword row produces
**148/148 direct words and frame 112**, without compiler or binary repairs.

Preset 0 constructs direction from two samples each of angle 0xAA and 0xEA,
scales its X/Z values by10 and sets Y to3. Position uses the three live
globals `D_8009FCCC/D0/D4`, with the sampled X/Z offsets scaled by150.
Preset 1 requests direction for heading-69/pitch 28; other presets use
heading 24/pitch 15. Both use exact radius bits **0x41159999**, represented
by `9.34999943f`, and copy the selected three-word position row afterward.
The remaining float, byte and halfword presets retain their measured table
widths, signed count and order before submission to `func_150B3F5C`.

The actual unchanged recipe is the default O2/g3/mips2/o32 compiler,
`pad_generated_object` and GNU assembler: three plain stages, no ASM
processor and no profile override. Independent original GNU assembly equals
the raw payload and all 35 relocation records. Both complete owner padders
equal original substitution and preserve all 11 neighbors. Sixteen links
exercise the exact root VA, SUBALIGN4, 16 bindings and four carry layouts.
Forty effective controls reject changed code/frame, truncation/overflow and
every incorrect binding. JAL targets remain in the root's0x1 region while
data addresses independently move through 0x80 HI/LO carries; the earlier
out-of-region JAL fixture failure and outputs are retained.

## Original helpers, caller and execution

The full-ROM census finds one direct JAL at **ROM 0x527A4 /
VA 0x150252F4**, no aligned tail jump or literal pointer, and no bounded
16-word HI/LO materialization. Computed callers are not exhaustively excluded.
The complete **2,032-word / frame 344 `func_1502460C`** is original-ROM
pinned. Its authentic four-word window loads the event byte at S2+5 in
the root-call delay, then branches to the real six-word return epilogue,
setting parent V0 to1 in that branch's delay. The root result is ignored.
The complete parent C body remains unmatched and unchanged.

Both actual original angle helpers execute in the guest model:
`func_151423D8` is 27 words and `func_15143794` is 40. Their full original
bytes, the 65-word angle table and the 99-word creator are pinned to the
frozen canonical ELF. For the direction helper, which lacks a standalone
original ASM block, the complete declared ROM range supplies those bytes.
The creator is a bounded service; its allocation, sound and transitive
particle behavior are not emulated or claimed complete.

- Independent guest reference: **2,176 cases / 4,352 runs**, all 256 preset
  bytes, high incoming word bits, both stack phases, finite table variants,
  signed count boundaries and creator null/success/late-mutation modes.
  All 148 root words execute. All tracked GPR/FPR/RAM, ordered calls,
  snapshots and traces literally agree; four effective controls reject.
  The local oracle adds actual NEG.S sign-bit handling without changing
  shared helpers or production source. No hardware/FCSR claim is made.
- Authentic caller: **256 cases / 768 original/raw/fitted runs** execute
  the four real window words, root/helpers and six real epilogue words.
  All four saved parent registers, the 344-byte frame and event values
  agree. Two delay controls and a real saved-slot-load control reject.
  Window working registers and declared parent-entry saved context remain
  separate; the initial fixture conflated them and is archived. Full
  upstream parent execution is not claimed.
- Literal binary: **744 fired access cuts** and **174 aliases**, split
  into102 output/private-packet,54 global/private-packet and 18 incoming-home
  cases. All tracked original/raw/fitted states and attempts agree,
  including source padding. Alias outcomes are 135 returns and 39 retained
  software assertions. Wrong first-address and wrong-frame controls reject.
  Those assertions do not establish hardware faults or native physical aliasing.
- Whole-owner SDK32: **19 layout pins, two quiet positives and 54 hard
  rejections** across IDO and native compilers. Two inherited old provider
  calls receive correct casts/forward declarations only in the owned syntax
  fixture. All production headers and the 11 old bodies are unchanged.
- Native SDK32: **1,164 valid-domain vectors / 10,476 typed calls**, O0,
  O2 LTO and O3 LTO, four translation units and three direct/indirect/volatile
  call forms. Strict aliasing, trapping UBSan/float-cast checks and fatal
  LTO mismatches are enabled. All3,524 observed bytes and 148 transcript
  bytes agree; all ten defined-C controls exit through semantic rejection.
  A read-only 8,385,456-byte file holds the independent original-checked
  vectors. Complete named objects supply byte codecs; pointer-role tokens
  require actual source/direction identity and disjoint complete objects.
  Physical adjacency is not assumed. Native indices are 0/1/2; larger byte
  indices and deliberate private aliases remain binary-only evidence.

The first private native compile rejected the SDK's legacy offsetof macro
as a file-scope integer constant expression. GCC-only pin expressions use
`__builtin_offsetof`; the 19 SDK checks and production headers are unchanged.
That private rerun explicitly reused hash-pinned vectors while recompiling
all profiles and controls. Every public cold replay regenerates its vectors.

## Adoption and reproducibility

The 14-file `game_particle_preset_150b648c_match` family provides eight
checks and nine fresh roles in each tools namespace before/after adoption.
The owned overlay preserves all 358 real-sibling dirty states and contains
2,972 independent
matching sibling copies plus 8,073
frozen dependency links. Shared checks pass in both namespaces and freshly
fingerprint 10,872
unchanged helpers/fixtures; broad old suites are explicitly reused.
The first cold replay looked for the ROM in its compiler context. Only
three harness reader paths were corrected to the pinned retail ROM; the
failed package/replay are retained, and corrected cold outputs are fresh.
No Claude model call was needed.

Private actual Make, independent original substitution and complete-image
prediction agree. Exactly **909 ELF bytes** change:
**488 code** and **421
metadata** bytes, including **49 closed symbol
order moves**. Every named definition and serialized byte is accounted for;
there are zero exclusions or growth. All1,455 objects,1,454 other whole
objects,5,947 other functions and 189,088 protected bytes/720 owners are
audited. Ordinary production Make performs one planned IDO call in
134.53 seconds, equals the whole predicted image,
preserves every conversion row and leaves zero ready compiler jobs.
Existing duplicate-recipe/legacy diagnostics remain in the actual logs.

Required ordinary Graphify update and its real result are recorded.
Scoped reconciliation updates 12 current C definitions and 13 task Python
AST files, preserving all 105,606 old IDs and 33 N327 interior annotations.
It adds only this root's matching credit and is not full-corpus extraction.

Selected C SHA-256: `c45cea225300865c7a802642b1c09c604d46ec3b36865d21c7df454913b332fb`.
Padded owner SHA-256: `8030657b498870b766eb6397aa6648c82fb59965c3576f417c98f23230ad0224`.
Production ELF SHA-256: `31e2595725c3abe5f9c321405dd2f26d7c034b0fc6c5e457e4595c00b9ed515b`.
Read-back private bank `private-bank-v35.zip`:
`f2ea725af57a9ebf8ad01648db5d762e43a5258594913eec0b4667634672ec7e`. Original inputs, failed probes, contexts,
compiler stages, frozen baselines and all replay outputs are retained.

Fresh total **4,976 / 5,527 (90.03%)**, Game **4,303 / 4,854 (88.65%)**,
Init 492/492, Debugger 181/181, zero drift and 551 still different.
Intermediate 90% stays complete; **275 more** reach active 95% (5,251).
Root README changes only its two aggregate rows. The sampled host target
remains an empty stub with unknown active-build provenance; host files,
frozen Release and saves remain untouched. Six private holds, known C
deferrals and the final 27 ASM boundary audit remain open and uncredited.

The initial FE1C lead was already deferred by Notes 1413/2952. Its 134
original words again show the uninitialized incoming-SP-4 load. Its old
1,440-case/27-caller/118-cut evidence is explicitly reused, not rerun or
called fresh. The scoped screening packet is banked without source changes
or matching credit; an undefined C local was not installed.

- [x] Qualify, bank, adopt and recount `func_150B648C`.
- [x] Qualified `func_150B6110`; see [Note 3016](3016-game-segment-emitter-callback-match-20261213.md). Active 95% continues.
- [ ] Continue private holds, C deferrals and the original ASM boundary audit.
