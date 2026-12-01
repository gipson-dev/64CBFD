# Note 2797: Position burst dispatcher guarded match

Accepted 2026-12-01. `func_15108120` in
`conker/src/game/generated_1355D0.c` now matches its **105-word body, three
alignment NOPs and 136-byte frame**. Relocation-aware accounting is **63 direct
words and bindings +42 checked guards**: 40 instruction differences plus two
HI16 binding-only differences. No instructions are inserted or omitted.

Fresh production recount: **4,772/5,525 (86.37%) total**, Game
**4,099/4,852 (84.48%)**, Init 492/492 and Debugger 181/181; zero drift and
753 different. **201 more** are needed for 4,973/5,525, the 90% threshold.
The converted total remains 5,525/6,038; this replaces an existing C placeholder.

## Source, original slot and interface

`func_15108120` in `conker/src/game/generated_1355D0.c` is a single-function
owner. The original `conker/asm/1355D0.s` body is VA 0x15108120..0x151082C4,
prepared 0x1355D0..0x135774: **105 body words**, frame **136**, plus **three
alignment NOPs** through 0x151082D0 / prepared 0x135780 (**108 slot words**).
The actual owner route is three stages: O2/g3/mips2/o32 compile, generated
padder, GNU assemble. The frozen placeholder reproduces its current whole owner.

The only aligned original Game JAL is at 0x1509D208 in `func_1509D180`.
Its real 52-entry jump table selects this branch with opcode **47**. The branch
looks up the low twelve bits of a command word, skips the target on null, passes
the actor, channel 255 and context 1, then overwrites V0 with its saved zero.
There are no aligned target literals in the loaded ELF. This supports a void
target with `struct127 *`, u8 channel and a complete signed context word.
Do not infer a return value from the old zero-return placeholder.

The selected recovery uses existing `struct127` position members and `struct17`
vectors. It captures the actor position and a second position raised by 30.0f
before RNG or any effect provider. It submits the first position with unsigned
`RNG %201 +500`, narrowed to s16, and the original channel/context. It then
builds the complete 60-byte burst packet: counts 15/8; raised position; angle
0/255, pitch -64/41; speed 8/10; D_800A243C/D_800A2440 vertical values;
lifetime 39/20; D_800A2438 common scale; D_800A2444 spread. The burst receives
the two scalar object addresses D_800A2430/D_800A2434, count 1, float 40.0,
mode 0, channel and context. The final actor event gets flags 1,1,1,0,0.
The scalar selector/scale objects are not declared as inferred arrays.

Selected `range-first-early-source.c` and `selected-source.c` SHA-256:
`7f88912b3a4933f9a0cdbfe205250f1e5643c0314f716342e3caba861dd030da`.
Raw owner SHA-256: `d8a4a0892eb4b0eaf5b041804afe502d2aef7f4eecf245726a786b36ea52f587`.
Padded owner SHA-256: `c99fb920f3a978f7154892d077873c7a3f7025ab8d2959f3912085e625111fb1`.
Private complete guard CSV SHA-256:
`5e24eb94021f526d42947fed865757fc1946c11a9a1d89dee557ec203e10d959`.
The source has one final newline and no artificial padding, unused local,
instruction word, inline ASM or changed compiler profile.

## Frame provenance and normalization proof

The first complete form was already 105 words, but its named shared-scale
scalar made the frame 144. Existing fingerprint-locked CFE/UOPT/UGEN observation
shows frontend M definition 92, rounded to 96 local bytes; compiler-reported
saved area 16 plus outgoing area 32 then gives 144. Removing that local with
a chained packet-field assignment gives M definition/local area 88 and frame
136. The rejected repeated-global form starts at M88 but UOPT adds a CSE
reservation to M92, likewise producing frame144. This is measured compiler
provenance, not an inference from source declaration order.

Four qualified `frame-trace-v2-*` observations finish their owned producers,
consumers and driver, fire the frame watch, preserve executable fingerprints,
and reproduce every raw object byte after predicting **38 typed source/header
timestamp fields**. Source paths, byte counts, content hashes and process epoch
bounds are checked. The initial trace used different argv0/output names and
was rejected for metadata differences; it remains diagnostic and unqualified.
The qualified version uses identical absolute driver argv0 and the same owned
output path for normal and observed compilations. No clock or compiler is altered.
The no-g3 diagnostic also failed to recover the frame; O2/g3 remains unchanged.

For the selected 105/frame136 form, **65 words agree at current bindings**.
The relocation-aware accounting is **63 direct words+bindings and 42 checked
guards**: 40 literal instruction-word differences and two identical-current-word
HI16 binding differences. The latter must remain checked under separated rebases.
No words are inserted or omitted; all three alignment NOPs remain separate.

All differences lie in the 55-word call-free block +0x80..+0x15C (end excluded).
The other 50 words are identical. `block_proof.py` proves the same instruction
and symbol-binding multiset after removing only FP register names. Symbolic byte
dataflow proves all GPRs, written memory, packet bytes, read objects/widths and
callee-saved FPRs equal, for arbitrary initial byte/register expressions and
independently named global objects with matched HI/LO pairs. Seven caller-saved
FPRs hold renamed dead temporaries; they are not FP arguments to the burst or
used by the target afterward. The fifth float argument is in its o32 stack slot.
The block has no calls, branches, FP arithmetic, comparisons or conversions.
Normal o32 stack/global separation is required. Hidden register observers,
fault/interruption prefixes and hardware/FCSR acceptance are not claimed.
Four effective controls reject wrong global address, float store source, private
store, and a wrong HI16 binding whose current literal word would still agree.

## Behavior qualification

The guest corpus passes **321 direct pairs**, **12 connected-chain pairs**,
**12 real-dispatcher pairs**, plus one null-lookup pair: **692 executions**.
All 105 target words are reached. Both streams agree on the complete returned
memory, GPR/FPR state, HI/LO and recorded calls; all 12 captured-position bytes,
60 burst-packet bytes, argument widths and private addresses are checked.
All 201 target RNG remainders, high unsigned inputs, channel/context boundaries,
both stack phases, public source aliases and provider mutations are exercised.
Guest nonfinite patterns do not establish FCSR or exception behavior.

Connected original instructions are the 49-word timed effect, 228-word burst
loop, 197-word actor event, 49-word factory, 11-word memcpy and 39-word bzero.
Measured connected coverage is 45/49 timed, 221/228 burst, 27/197 event (the
classifier-99 path), 47/49 factory and 11/11 copy. The real dispatcher reaches
29/384 words on its selected branch. Unreached event/dispatcher paths remain
unqualified. Lower allocation, integer/float RNG, vector generation, particle
emission, geometry/classification and actor lookup are explicit providers.
The helper C placeholders themselves are not adopted or qualified as portable C.

SDK32 strict-alias/no-inline/UBSan-trap checks pass **289 cases/profile** at
O0/O2/O3, **867 executions**, using declared full actor, position and packet
objects. They compare all packet bytes and complete provider call arguments.
Seven effective source controls reject late raised-position capture, wrong
height, RNG bound, signed modulo, packet count, common scale and final context.
Native arithmetic cases are finite; broader guest patterns stay separate.

## Owners, rebases and complete image

Both padders reproduce the full **108-word slot**, function extent and all
relocations with 42 expected-word/binding guards. The old guard prefix is exact;
wrong expected words fail closed. Independent original-ASM function substitution
equals each entire padded owner. This owner has zero neighbors, and its literal
pools stay unchanged. Do not reuse N145's one-neighbor or generic-route claims.

**Sixteen actual GNU links / four placements** agree across original, normalized
raw C and both padders, including 16 relocation sites /12 HI+LO sites. Global
objects are separated by 0x10010 in the adversarial placements, so binding-only
HI differences cannot hide behind identical upper halves.

A fresh replay of the actual three-stage recipe preserves the profile and
reconstructs every raw byte, including 38 typed timestamp fields; the fresh
padded owner equals both padders. All one function and bindings are unchanged.

Original-ASM and actual-C full links equal the every-byte predicted ELF,
SHA-256 `69411900561e81cf27e794e8971a02f9adfa28c98af27feceb71580bca82d391`.
The image has **405 changed bytes: 329 target code +76 metadata**, zero growth
and zero exclusions. The target extent alone changes from 12 to 420. Five symbol
name positions are permuted, with all other canonical named definitions and
addresses equal. `metadata-ledger.json` accounts for all **32 .symtab bytes +44
.strtab bytes**, preserving every string and multiplicity. That serialization is
derived from the independent original-ASM link, never copied from an unqualified
C-only image. All other loaded bytes stay intact. GameData is exact across
189,088 bytes /720 owners. Four effective image corruption controls fail.

## Package and production acceptance

The ignored evidence bank is
`conker/build/game-position-burst-dispatch-15108120-n146-private/`.
It preserves 5,262 original live fingerprints /4,841 frozen copies and 124
independent qualification artifacts, including the four complete compiler
observations and exact metadata ledger. The previous N145 bank stays immutable.

The twelve public task files use prefix `game_position_burst_dispatch_15108120`.
Both isolated tools roots pass two fresh preinstallation tests each, with seven
identical report rows and exact imported code/data closure. Existing dependencies
are pinned; no changes are written to the real sibling's dirty dependencies.
Shared tools-check passes, and tools are committed before installing the source
and the 42 target-only guard rows.

The actual production build compiles only this owner through its unchanged
three-stage route. The entire production ELF equals the independent original-ASM
and actual-C predicted images, including all 405 changed bytes. The 108-word slot,
all other functions/addresses/bytes, literal pools, conversion rows, old guard
prefix and GameData pass. There are zero owner neighbors; no unrelated neighbor
test count is borrowed. All 76 serialization bytes are included, not excluded.

Two fresh installed tests in each tools root check actual production words,
connected original effect/caller paths and the actual live C body. Their five
report rows agree with no exclusions. The unchanged private whole-image receipt
is explicitly reused, separate from the fresh production every-byte comparison.
Final committed replays and six effective process-local read-injection controls
verify the banked source, ELF, documentation, revision and graph pins.

The build retains existing duplicate-recipe warnings for generated_12D630,
generated_F44D0 and generated_F5800. It exits zero; no warning-free build is
claimed. No shared header, compiler profile or build recipe changes are needed.

## Graph, commits and continuation

The existing native Graphify update is run. Its fail-closed retention guard
preserves the complete graph if the local scanner proposes dropping old nodes.
The scoped AST refresh covers the owner's **one current C definition** and
new task modules, retaining every prior node ID. This is a retained scoped
update, not full-corpus extraction. Actual detached commit-hook producers must
reach terminal state before final graph publication and committed bank closure.
Exact tools/consumer commits are recorded in `final-checkpoint.json` after closure.

The 90% goal stays active. Continue the remaining Game queue while preserving
unresolved private candidates. Codex made zero Claude calls. Host availability
and archived target references were inspected read-only; host/runtime transfer
is unqualified. No host code or frozen Release artifact was changed, built or
launched.
