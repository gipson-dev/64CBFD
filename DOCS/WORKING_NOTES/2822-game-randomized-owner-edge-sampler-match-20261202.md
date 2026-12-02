# 2822 - Randomized owner edge sampler guarded C match

Accepted 2026-12-02. `func_150B0A60` in `generated_DDB60.c` replaces its
zero-return placeholder with the complete semantic position/heading sampler.
All **117 words / 468 bytes** match retail, with the original **32-byte frame**.
The compiler emits all117 words; **112 emit directly** and five expected-word
guards normalize one independent scheduling rotation. No insertions, omissions,
shared headers or compiler-profile changes are needed.

Production is **4,797/5,525 (86.82%) total**, Game **4,124/4,852 (85.00%)**.
Init remains492/492 and Debugger181/181. Zero address drift,728 still different;
**176 more matches to4,973/5,525 for90%**. Conversion rows and byte coverage are
unchanged. The wider90% goal remains active.

## Recovered interface and behavior

VA `150B0A60..150B0C34`, prepared `DDF10..DE0E4`, original SHA-256
`a10b9f72497e23bcc27b003dedfa0431abed6996c224b2fd5f537f770c832fde`.
The six o32 arguments are owner, height context, two2D basis arrays, the
three-float position output and a signed16-bit heading output. The generated
owner's existing byte-pointer style is retained for opaque owner/context fields.
The comment describes the recovered sampling role; original function naming is
preserved. No SDK or shared declaration is changed.

The sole direct JAL is **150B0F24**, in the original244-word `func_150B0D20`.
Its264-byte frame passes owner/context from homes+0x100/+0xA4, bases in S6/S7,
position through stack argument4 from S2, and heading through argument5 from FP.
V0 is ignored before the next JAL. This proves the void return and pointer
outputs. The production caller remains its untouched12-byte placeholder;
the original call-window test does not qualify the rest of that caller.

Before either random call, the routine stores the low16 bits of the truncated
signed-word heading `owner[+0x40] * D_8009F870 -128`. The constant at8009F870,
prepared244330, is exactly **3F360B61**. It calls `func_150ADA68` twice, scales
the first sample by248, and centers the second by-0.5. Values below122 select
one edge with offset-31.5. The other two regions split at scaled185, use offset
-61/+61, and adjust the stored heading by+64/-64. The respective edge lengths
are122 and63. It then adds owner X/Z (+0x14/+0x1C) and context height (+0x118).
The C keeps the rounded operation grouping, output-Y initialization, live
input reloads and heading changes across helper calls.

The original25-word random-float helper is already exact in production and
remains handwritten assembly. Connected execution checks its full64-bit seed
transition and float conversion; no new C conversion is credited to it.

## Qualification and its scope

- The untouched owner's actual three-stage route reproduces production exactly:
  IDO CC, generated-slice padding and GNU assembly, stockO2/g3/mips2/o32.
  The first complete reconstruction emitted115 words. Direct output stores and
  the recovered expression shape give117, with all five neighbors and pools
  unchanged. AnO1 screen changes a neighbor and is not adopted.
- The remaining words61..65 are a cyclic rotation of `sub.s f2,f2,f14` and
  two `lui/mtc1` constant loads into f16/f18. Symbolic GPR/FPR and accumulated
  nontrapping FP-flag transfers agree for arbitrary inputs. The block has no
  memory access, call, branch or changed relocation. Three arithmetic/constant
  controls fail. Scope is ordinary execution with FP traps disabled; an
  asynchronous observer or FP trap-handler state is not modeled.
- **1,188 guest cases /4,752 executions** compare original, rawC, generic and
  generated padding, every public byte, ordered access, calls and heading
  snapshots. The corpus includes threshold-adjacent float words,13 alias
  placements,16 helper-mutation modes, both stack phases and finite headings.
  Coverage is116/117 words in every stream; the duplicate load at150B0B8C is
  unreachable because the preceding path branches over it.
- **448 guest fault-prefix executions** preserve partial state and access order.
  These qualify emitted instructions, not portableC fault behavior. Four
  original seven-instruction caller windows add16 executions. A focused
  connected check adds312 executions over78 original-RNG cases; two modified
  helper variants fail. The complete surrounding caller is outside this claim.
- **966 typed SDK32 C cases /2,898 executions** pass atO0/O2/O3 withUBSan,
  strict aliasing and no inlining. A typed float array and a separate `s16`
  heading validate10 legal alias placements and all16 helper-mutation modes.
  All arena bytes and the heading are checked. Static assertions verify SDK
  widths and the six-argument signature. Six incorrect C variants fail.
  Mixed `s16`/float overlaps are guest-instruction cases only. Native tests
  use finite arithmetic and representable signed-word heading conversion;
  the instruction oracle is not a complete hardwareFCSR emulator.
- Both complete padders equal an independent original-ASM substitution, with
  all five raw/padded neighbors and literal pools preserved. Stale expected-word
  controls fail in both routes. The new five guard rows append to the unchanged
  historical prefix; no insertion or omission rows are introduced.
- A fresh actualMake replay predicts every compact object byte, including all
  **37 source-record timestamp fields**, with zero exclusions. All six raw
  functions/bindings remain equal and the padded owner equals both padders.
- **16 real GNU links** cover four placements of original, normalized raw and
  both padded streams, crossing HI16/LO16 carries. All117 linked words and
  all four relocation sites agree; the two calls retain their bindings.
- The independent original-ASM and C complete-image links agree with production.
  **330 bytes change:328 target-code bytes plus two symbol-size bytes**. There
  is no ELF growth, symbol-order permutation or comparison exclusion. Every
  other loaded byte/address/definition and all720 protected data owners
  (189,088 bytes) remain unchanged. Production rebuilds only the intended owner.
- Both tools roots pass four fresh pre-install tests with nine equal reports,
  then four installed tests. The imported code/data closure is fully pinned,
  with no extensions. Shared tools-check passes. The actual dirty sibling
  checkout is preserved; the second suite uses an isolated pinned tools twin.
  Historical unchanged neighbor checks are reused by fingerprints, not called fresh.

The first installed fixture retained the previous target's two numeric address
bounds. It failed while the independent full-image/production equality remained
valid. A separate tools commit corrects only those two test constants and their
manifest pin. Failed receipts are retained. The pre-install suites are reused
after this correction because their executed imports and qualification inputs
are unchanged; the installed fixture was read for its fingerprint but was not
imported or executed by those suites. Fresh installed suites pass from both
tools roots with the corrected manifest. See `installed-fixture-correction.json`.

Source SHA-256: `262579449b98fa0a924df2da4743bcf6fbbcc49df5964bb0458b4e6b2b49b524`.
Raw owner: `b760dc9237e829a446c35cfce014a87844fad81aaac1c0c01504c592c0a48f1d`.
Padded owner: `b54ff52036d5332ae337f44145a954b16f9d46f69e43648ee1b5afc2195e1442`.
Predicted/production ELF: `c84147f0de872fce749e6b643f204f070b23ed562d151cd2794d21635f0acf48`.
Tools commit: `2072c747f5b60a671dcb6476726ce498ea87d6b9`.

Evidence: `conker/build/game-randomized-owner-edge-sampler-150b0a60-n172-private/`.
The baseline pins5,640 inputs and5,222 snapshots;51 qualified artifacts and
14 public task files are independently pinned. All six current owner C
definitions retain their graph identity/history through scoped AST reconciliation;
full-corpus extraction is not claimed. Only this function gets new matching credit.
Root README changes are two aggregate rows. No host changes/builds/launches;
Release stays frozen. Claude calls0. Audit the next unmatched Game function
from the committed checkpoint, retaining parked work and immutable banks.
