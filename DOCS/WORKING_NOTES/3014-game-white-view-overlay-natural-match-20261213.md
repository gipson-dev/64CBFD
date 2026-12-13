# Game white view overlay natural match

Verified: 2026-12-13. Target `func_15172F70`, owner `generated_1A0420`,
VA `0x15172F70..0x151732DC`, ROM `0x1A0420..0x1A078C`.
The body is 219 words / 876 bytes. One alignment word completes the
220-word slot at VA `0x151732E0` / ROM `0x1A0790`.
The recovered API is `Gfx *func_15172F70(Gfx *commands)`.

Complete semantic C replaces the zero-return placeholder and naturally
emits all 219 original instructions, the zero-byte frame and alignment.
There are no guards, inserted or omitted words, profile overrides, shared
header changes or Makefile changes. The retail-word CSV is unchanged.
The one-function owner has no neighboring bodies or pools.

## Recovered source and actual compiler path

The routine captures byte alpha `D_800DD2D0` once. Zero skips all output
stores, rectangle reads and float conversions, including a null current
view. A nonzero alpha appends ten graphics commands: geometry reset and
shade setup, pipeline synchronization, one-cycle mode, white primitive
color with captured alpha, cloud-surface render mode, no perspective,
tile LOD, primitive combine and the current-view fill rectangle.

The owner-local 52-byte `OverlayRectangle15172F70` retains the first
0x24 bytes and names top, bottom, left and right at 0x24/0x28/0x2C/0x30.
The shared `D_800BE628` declaration remains a 32-bit word; explicit u32
pointer conversion preserves its existing ABI. Each float is converted
to unsigned32 before the SDK-width shift/mask. The rectangle explicitly
uses the SDK's two packed-word expressions with Y before X, preserving
original conversion order and the pointer reload between output words.
The ordinary fill-rectangle macro probe produced 219 words but had eight
coordinate-load/shift differences; it is retained as an unselected probe.
Those words were not treated as harmless scheduling changes.

The actual recipe is plain IDO CC, `pad_generated_object`, GNU assembler:
three stages, O2/g3/mips2/o32, no ASM processor or no-unroll override.
The raw unbound payload and all four relocations literally equal an
independent GNU assembly of the retail body. Both full-owner padders
equal original substitution, including all 880 slot bytes. Sixteen GNU
links use exact VA and SUBALIGN4, two bindings and four carry layouts.
Ten effective controls reject changed code, alignment-as-body, overflow
and either wrong global binding. No symbolic-normalization claim is needed.

## Caller and tracked execution

The complete-ROM census finds one aligned JAL at ROM `0x46FD8`, with no
tail branch, literal pointer or 16-word HI/LO address materialization.
Its full original parent `func_150198FC` is 175 words / frame40, pinned
to original ROM and the frozen canonical ELF. The authentic four-word
window starts at VA `0x15019B28`: call the root with V0 forwarded to A0
in its delay slot, then call `func_15181EE0` with the root result forwarded
to A0 in that delay slot. Sixty-four cases / 192 original, raw and fitted
runs compare all tracked GPRs/FPRs, RAM, ordered accesses, FCSR, both
stack phases and caller-frame bytes. Two real delay-slot controls reject.
The prior helper's V0 is a bounded window-entry state; the full parent
and the next provider are not executed by this bounded window test.

The only other source edit repairs one declaration and one call in
`game_45B80.c` to the proper Gfx-pointer API. Baseline and selected versions
of all 16 caller-owner functions, bindings, pools and non-mdebug sections
are literally identical. Its complete padded object remains canonical,
so this source repair adds no separate matching credit.

- Independent model: 1,571 cases / 3,142 original-and-raw runs and 293
  observed bytes, all alpha bytes, coordinate boundaries, FCSR states
  0/3/A5A50003 and ordered global/field accesses. All tracked states
  agree. Four effective controls reject. Reachable coverage is 215/219;
  unreachable duplicate MFC1 words 97, 135, 172 and 207 are preserved.
  An initial tuple-versus-list fixture assertion failed before any cases;
  correcting only the fixture permitted the fresh complete replay.
- Literal binary: 660 actual access cuts and 111 binary aliases (36
  stack, 28 view fields, 22 view pointer, 22 alpha, three null view).
  All original/raw/fitted tracked states and attempts agree. Eighty-nine
  alias cases return and 22 retain software unmapped-read/assert outcomes.
  First-access and mandatory post-word0 pointer-reload controls reject.
- Whole-owner SDK32: 11 pins, two quiet positives, 22 bad-pin and 12
  bad-API hard rejections, with no production fixture adaptations.
- Native SDK32: 486 defined-domain vectors / 4,374 positive calls across
  O0, O2 LTO and O3 LTO, four typed translation units, three actual typed
  call forms, strict aliasing, UBSan plus float-cast-overflow traps and
  fatal LTO type checks. All 293 bytes, return pointers and canaries agree;
  ten defined-C controls reject. Vectors are a read-only 288,684-byte file,
  not embedded expected answers. Complete object codecs cover Gfx128,
  view-storage96, pointer-global36 and alpha33; global canary objects
  are independent, with no physical-adjacency claim or masked pointers.

Native conversion claims cover finite values in [0, 2^32), or alpha zero
which skips conversions. Guest FCSR is a bounded nontrapping software
model. Software assertion outcomes do not establish hardware exceptions.
There is no full-parent, all-FCSR, hardware, native physical-alias or
gameplay acceptance claim.

## Adoption and reproducibility

The 14-file `game_white_view_overlay_15172f70_match` family runs eight
checks with nine fresh qualification roles in both namespaces before and
after installation. The independent overlay owns
2,972 matching
real-sibling copies and 8,059
frozen dependency links. All 358 unrelated sibling dirty states remain.
Shared checks pass in both namespaces, freshly fingerprinting
10,858
unchanged helpers/fixtures. Prior broad suites are explicitly reused;
actual isolated Make/full-image receipts are fingerprinted reuse within
cold tests, whose compiler, semantic, caller and native roles are fresh.
Zero Claude model calls were needed for this routine.

Private actual Make, independent original substitution and whole-image
prediction agree: 599 changed bytes, consisting of
597 code and 2
function-size bytes, with zero growth, symbol permutation or exclusion.
All 1,455 objects are audited, including the entire typed caller object:
the other 1,454 objects, 5,947 other functions and 189,088 protected bytes
across 720 owners remain exact. Ordinary production Make performs the two
planned IDO calls in 105.68 seconds, equals the complete
predicted image, preserves every conversion row and leaves zero ready
compiler jobs. Existing duplicate-recipe/legacy diagnostics remain logged.

The required ordinary AST-only Graphify update and its actual result are
recorded. Qualified scoped reconciliation covers 17 current C definitions
and 13 task Python AST files, retaining all 105,515 old IDs and 33 N327
interior annotations. The typed caller retains its existing matching
status without new credit. This is not full-corpus extraction.

Selected root C SHA-256: `c19dfa023199a2fcaf84e0ded6677d3cf82b065d3a87ccacd2379d954008f579`.
Selected caller C SHA-256: `985fb7229b264c61f36e913b709849451f6fbd52035af93f8ba8d88b4939c4e6`.
Padded root SHA-256: `f17cbcf46bd1207222ea2b63c7ea2bbb4833c67f1028150222f29c1dc108f283`.
Padded caller SHA-256: `6f93d458b6a4991ee00a8d815534c58451aad5b9864fff79c9ceaf0c9533fafc`.
Production ELF SHA-256: `dfbfef6a822b77707c306feae3ca1b7cca851cfd88a1a9d6e1d7dc538c747f10`.
Read-back private bank `private-bank-v35.zip`:
`c6bee86681c6fddf529665cc99612b9c39e91155137c2f72a31bac825ff36a2f`. All private probes, contexts, original inputs,
frozen baselines, actual compiler stages and replay outputs are retained.

Fresh total **4,975 / 5,527 (90.01%)**, Game **4,302 / 4,854 (88.63%)**,
Init 492/492, Debugger 181/181, zero drift and 552 still different.
Intermediate 90% is reached; **276 more** reach active 95% (5,251).
Root README changes only its two aggregate progress rows. The sampled
host counterpart is still an empty stub with unknown active-build
provenance; host files, frozen Release and saves remain untouched.
The four earlier private holds, N369 frame hold, N371 lighting hold
and final 27 ASM boundary audit remain open and uncredited.

- [x] Qualify, bank, adopt and recount `func_15172F70`.
- [x] Reach intermediate 90% with a fully accepted checkpoint.
- [x] Qualified `func_150B648C`; see [Note 3015](3015-game-particle-preset-packet-natural-match-20261213.md). Active 95% continues.
- [ ] Continue private holds and the original ASM boundary audit.
