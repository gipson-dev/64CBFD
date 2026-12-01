# Linked effect constructor guarded match - 2026-11-30

The semantic C implementation of **func_151CD4C0** replaces its zero-return
placeholder in `conker/src/game/generated_1FA770.c`. Its complete **109-word /
436-byte slot** is exact at VA `0x151CD4C0..0x151CD674`, prepared
`0x1FA970..0x1FAB24`. **24 words emit directly; 85 expected-word/relocation
guards** normalize the closed frame, register allocation and scheduling
differences. There are no inserted, omitted or alignment words, instruction
literals in C, inline assembly, dummy stores or artificial padding.

Accepted production is **4,770/5,525 (86.33%) total**, Game
**4,097/4,852 (84.44%)**, Init 492/492 and Debugger 181/181, with zero drift
and 755 different. This earns one exact C function. **203 more** reach
4,973/5,525 and at least 90%; conversion rows and denominator are unchanged.
Previous checkpoint: [Note 2794](2794-game-segment-child-constructor-guarded-match-20261130.md).

## Source and ABI

The interface returns a created byte pointer or null and accepts a source
pointer, unsigned variant byte, 32-bit identity, unsigned channel byte and
32-bit context. Canonical function names are retained with a concise semantic
comment. The factory declaration agrees with the existing implementation;
no shared headers or compiler profiles change.

Five signed source halves provide x/y/z, width and height. The request contains
x, y+height and z, lifetime 300, parameter 52, kind 11, mode 7, selector 35 and
a zero word. The 80-byte payload contains two 0.125-width fields, two
0.875-width fields, a 0.0625-width field, coordinates, two -16384 values,
three original float constants, identity, variant and the original zero fields.
Reserved bytes remain unwritten. The known factory receives the request,
payload size 80, entry size 28, three 9 values, three zero/null arguments,
channel and context. Success copies all 80 payload bytes to the created
object's `+0x98` pointer, then returns the created object.

The raw C frame is **192 bytes**, retail **184**. Both streams pass the
request at entry SP-32 and payload at entry SP-112, preserving copied
unwritten bytes at identical absolute addresses. Private saved-register slots
and outgoing homes are accounted for separately; their physical SP values
are not an observable provider contract.

The aligned prepared Game census finds the sole direct JAL at `0x151CD428`
in the original 61-word `func_151CD3CC`. That caller supplies byte variant,
channel and context values, full-word identity, and consumes the pointer
return. The constructor independently preserves the full context word. The
connected caller screen checks its post-factory source-pointer reload,
including a provider replacement of the link's source. Computed references
are not ruled out.

## Semantic and binary qualification

The guest comparison runs **672 cases / 1,344 executions**, connecting the
original 115-word factory and 11-word SDK memcpy. All target/copy words and
84 factory words on the fixed-argument paths are reached. The lower allocator
and bzero remain explicit providers. All 28 request bytes, 80 payload bytes,
eleven factory argument words, passed buffer addresses, public final bytes
and return values agree. Cases include signed-half extremes, wide identity
and context, nonzero upper argument bytes, null allocation, both stack phases,
patterned private bytes, source/output aliases and provider mutation.

The connected original caller runs **4,032 cases / 8,064 executions** and
agrees on all recorded calls/arguments and public bytes. It exercises 58/61
caller words and every target word, covering create gates, identity mismatch,
existing effects, retire, detach and unknown commands. This is bounded caller
evidence, not full caller or gameplay acceptance.

A structural symbolic proof covers both target control paths, opaque 32-bit
arguments, signed source halves, identical FP expressions and operand order,
arbitrary initial private bytes, and equal-contract arbitrary public/request
mutation by the factory. All call arguments/buffers, return, saved registers,
SP and RA agree. Four effective controls reject wrong copy size, entry size,
source height and frame-only adjustment. A separate multiset accounts for all
**105 non-control instructions** in each stream by symbolic data-flow role;
the two-path proof supplies dependency and call ordering.

The SDK32 body passes **672 cases/profile at O0/O2/O3**, 2,016 executions,
with declared objects, strict aliasing, no inline/builtins and UBSan traps.
Four source controls fail effectively. Native evidence checks initialized
fields and ABI; guest/symbolic evidence separately checks unwritten bytes and
private buffer addresses. The qualified domain uses mapped records outside
private frames and incoming homes. Fault prefixes, nondefault FCSR modes,
provider inspection of private SP/unpassed registers/PC, hardware and gameplay
are not asserted by the raw-C equivalence proof.

Both whole-owner padders reproduce all 109 retail words and eight relocation
sites. Independent original-ASM substitution produces every same owner-object
byte. All **51 other raw/padded functions**, literal pools and original labels
are preserved. The old guard prefix is byte-identical; a wrong expected word
fails closed. **16 GNU links / four placements** agree across the original,
normalized raw and both padders, including six HI16/LO16 bindings and carries.

## Actual Make, strict image and acceptance

The unchanged production owner route has **three stages: compile, pad,
assemble**, using O2/g3/mips2/o32. The unchanged source reproduces its original
padded owner exactly. A fresh selected replay proves every raw byte after
predicting **38 source/header compilation timestamps** within the actual
process epoch; every record's preceding source path, following byte count
and source hash is checked. All 52 raw functions/bindings remain exact to the
selected object. No debug section is excluded, clock forced or compiler
changed. Full timestamp receipts are retained separately from stable semantic
report rows.

Independent original-ASM and actual-C full GNU links equal the complete image
prediction, SHA-256
`e13e8d50bb46ae5be4cf834b69ee26b6f7531cd423f5057ac515ec0658600ec8`.
The production rebuild equals that prediction byte for byte. Exactly **344
ELF bytes change: 342 target code + two size metadata**, zero growth or
exclusions. The sole definition-extent change is 12 to 436 bytes, with no
symbol-order permutation. Every other loaded byte, definition and address is
preserved. GameData remains exact across **189,088 bytes / 720 owners**; four
effective image controls reject target, neighbor, extent and header drift.

The fourteen-file tools package passes fresh preinstall tests in both selected
roots: four tests, nine identical report rows, zero exclusions, matching
import/data closure, independently copied task files and a verified empty
namespace shim. The real sibling's 356 dependency paths and two extra states
remain unchanged. Shared tools checks pass. Tools are committed before the
two qualified source/guard inputs are installed. Both installed-source replays
pass four fresh tests and six identical report rows; the fresh actual ELF
recount supplies the totals above.

The ignored packet is
`conker/build/game-linked-effect-constructor-151cd4c0-n144-private/`, with
64 independently copied private qualification artifacts, frozen baseline,
fresh replay receipts, production proof and committed continuation bank.
Earlier incomplete drafts and the rejected one-timestamp diagnostic remain
private evidence and receive no credit. Root README receives aggregate rows
only. Graphify refresh retains existing IDs and records current C definitions;
commit-hook producers must terminate before the final bank is closed.

Zero Claude calls were made. The host sibling provides archived references
only; host transfer and runtime parity remain unqualified. No host code or
frozen Release artifact was edited, built or launched. Continue the unmatched
Game queue toward 90%, preserving all other unresolved private candidates.
