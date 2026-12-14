# Queued event router natural match - 2026-12-13

`func_1502A8A0` replaces its zero-return placeholder with the complete queued
event router in `conker/src/game/generated_50D80.c`. All **147 body words**
at VA `0x1502A8A0..0x1502AAEC`, ROM `0x57D50..0x57F9C`, emit naturally,
with the original **72-byte frame** and the final alignment word preserved.
The raw words and every symbolic binding equal the assembled original.
There are **zero new guards**, insertions, omissions, pools or profile changes.
The existing 331 owner guards and Makefile remain byte fixed.

The measured result is **4,981 / 5,527 byte-exact C functions (90.12%)**,
Game **4,308 / 4,854 (88.75%)**, Init **492 / 492**, Debugger **181 / 181**,
zero address drift and **546** different C functions. Active **95%** requires
5,251 exact C functions, **270 more**. No additional credit is assigned to
the existing caller, lookups or three still-unimplemented event handlers.

The recovered API takes five full words: value, channel, parameter, priority
and group. It captures the unsigned group flags before object lookup, reads
an eight-byte descriptor with unsigned kind at zero and reference byte at two,
and keeps the remaining five descriptor bytes opaque. Kind two resolves a
primary actor through `func_15083E90`; a missing actor returns immediately,
otherwise its inline record begins at `+0x14`. Kind three resolves a secondary
record through `func_151149AC`, likewise returning if absent. Other kinds and
successful secondary lookup use the group's live record table in 68-byte
channel strides. The fallback table reload occurs after lookup.

The mode byte is read after lookup. State two tries `func_1502460C`, then
`func_15029BB8` with final mode one. Other states also try the middle
`func_150265CC`, then use final mode zero. The first nonzero handler result
stops the sequence. All nine common argument words, the final tenth mode word,
the cached flags and selected record pointer are preserved across callbacks;
later mode mutations do not restart or change an already selected sequence.

The sole aligned direct caller is the complete **33-word / 56-byte**
`func_15024130`, with JAL at ROM `0x51630`. Each 12-byte queue item supplies
two words, an unsigned channel byte and unsigned parameter halfword; group
is the fifth stack word. The caller reloads the live queue base between items
and ignores the callee result. Its corrected five-word void declaration changes
no caller instructions. No aligned tail jump, pointer literal or bounded
17-word address materialization was found. Arbitrary computed use is unresolved.
See [Note 569](569-game-table-record-dispatch-match-20260930.md) and
[Note 3009](3009-game-sequence-event-dispatch-guarded-match-20261213.md).

The first source already had 147 words and the 72-byte frame; its only six
differences were flags at SP+0x38 instead of SP+0x34. Reordering the genuine
descriptor and flags declarations recovered the original home naturally.
Unread descriptor bytes remain an opaque byte array, requiring only two-byte
alignment. No fabricated variable or stack padding was introduced. An early
probe also typed the three unrelated helper placeholder definitions; IDO then
added incoming argument-home stores to those stubs. That probe was rejected,
and all three original placeholder definitions remain unchanged. Their bodies
and complete interfaces must be recovered together as separate work.

Both full default and existing no-unroll profiles preserve all ten neighboring
functions and pools. Only `func_150241B4` still selects the no-unroll object;
the router uses the original default profile. Both padders' complete owners
equal their own independent original-body substitutions. The generic route
omits the same 82 original jlabel exports as its frozen generic baseline; the
actual generated route retains all 82 names and attributes. This causes no
whole-image exclusion. All eleven function payloads agree between routes.

Independent-reference guest checks pass **5,741 cases / 17,223 raw, original
and fitted runs**, with full public memory, private state, saved O32 registers,
all 256 channel/reference byte values, full 32-bit scalar transport and
effectful provider boundaries. Normal control flow reaches 146 words. Word 33
is a duplicate constant after word 31's unconditional branch and word 32's
delay slot; no in-body branch or call return reaches it. The complete 147-word
body, including that unreachable instruction, remains exact.

The original **72-word primary lookup** scans the direct actor array at
`D_800CC2D0`, 26 records of 0x32C bytes, with active word zero and identity
byte 0x3B. This symbol is the array itself, not a pointer cell. The original
**28-word secondary lookup** uses the signed count at `D_800DBEF0`, pointer
at `D_800DBEF4`, 0xA0-byte records and identity byte 0x72. Both complete
canonical lookup bodies already match retail and remain unchanged.
Connected execution passes **480 root cases / 1,440 runs** and **240 complete
caller cases / 720 runs**, covering inactive identity matches, active mismatches,
first-match selection, the last primary slot, nonpositive secondary counts,
null returns, queue rebasing and preserved caller ABI. Root/provider behavior
is qualified; the three event-handler C bodies remain placeholders, so full
event playback or gameplay acceptance is not claimed.

SDK32 native validation passes **1,989 guest-checked vectors / 11,934 direct
or indirect harness entries** at O0, O2-LTO and O3-LTO, using four separate
translation units. Its 1,709 opaque root cases, 160 roots with actual frozen
lookup C and 120 actual caller cases verify every public byte and canary.
It uses strict aliases, UBSan, fatal LTO type checks and ten effective source
controls. Four quiet SDK definition compiles and 34 hard API/layout rejections
cover the five root words, nine/ten handler words, byte lookups, descriptor
stride/alignment and the queue layout.

The native fixture uses a transparent renamed router only to observe the
actual caller boundary. Its 1,585,120-byte sparse vector stream has SHA-256
`24bd9951073e72f2825b870407f5c484fd6d7c2fec41ddaace9a0eb871e04479`.
The shared extractor does not support u8-pointer returns; a private adapter
restores the exact original fragment without modifying that shared tool.
An early LTO fixture left embedded vectors in the active read-only section,
causing a fault at its first startup instruction. Push/pop section directives
corrected the fixture, and every tested executable now has an executable
entry. The failed ELF and debugger evidence are retained. Private vector
bytes were reused under their exact hash; both public cold replays regenerate
the vectors and all eight tests/seven qualification roles freshly.

Twenty actual GNU links cover five low-half layouts including signed carries;
raw, original and both fitted streams agree. **198 literal fault-cut sets /
594 runs** preserve the complete private/public guest state. Portable C fault
semantics are not claimed. Both tools namespaces pass with four fresh IDO
compiles each, shared checks and 10,939 unchanged helper/fixture fingerprints.
The sibling overlay preserves 2,972 independent matching files and 8,140
frozen dependency links; all 358 real sibling dirty states remain untouched.
Routine work uses zero Claude calls.

Private actual Make runs the existing four-stage, two-IDO owner route. The
independent original substitution, whole-image prediction and actual link
agree: **454 changed bytes, 452 code plus two size-metadata bytes**, no symbol
permutations, growth or exclusions. All 1,455 objects, the other 1,454 whole
objects, 5,947 other named functions and **189,088 protected bytes across 720
owners** are audited. After banking and detaching leased outputs, ordinary
production performs only **two planned IDO calls**, no forced old targets,
in **43.84 seconds**, and reproduces the predicted ELF,
map and conversion rows. Ready compiler work is zero.

Selected C SHA-256: `ffa1c3ab880a8991ffc7d99698dd4bd75105454151d905dd80e29da211f8b68d`.
Padded owner SHA-256: `6a44130fcbd9033e363f6f00b22729f9f089549f5f66b6c3d5183999ee7eb19b`.
Production ELF SHA-256: `1dfcadfd175a5d6c19e23cd04032724b50397b542d9a9d1e0fea0dabf452d5be`.
Read-back private bank SHA-256: `b01e95ed2ce5b603459bc03f9982d1c55b93a05187abdaa97100240171396e50`.
The final committed bank also records production, docs and graph evidence.
Graph refresh retains all prior IDs and N327 annotations with a scoped AST
refresh; full-corpus re-extraction is not claimed. README changes only two
aggregate rows. Host source, frozen Release and saves are unchanged. Seven
private holds, C deferrals and the 27-function original ASM audit stay open.

- [x] Qualify, bank, adopt and recount `func_1502A8A0`.
- [x] Qualified `func_1513A24C`; see [Note 3022](3022-game-extended-point-effect-configuration-natural-match-20261213.md). Active 95% continues.
- [ ] Continue private holds, C deferrals and the original ASM boundary audit.
