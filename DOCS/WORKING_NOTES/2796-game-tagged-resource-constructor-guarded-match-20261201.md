# Note 2796: Tagged resource constructor guarded match

Accepted 2026-12-01. `func_15011D60` in `conker/src/game_3F1F0.c` now
matches all **109 body words plus three alignment NOPs**. Its 216-byte frame,
saved-register lifetime, payload/query addresses and behavior match retail.
**95 body words emit directly; 14 expected-word/relocation guards** normalize
an independently proved scheduling block. No instructions are inserted or omitted.

Fresh production recount: **4,771/5,525 (86.35%) total**, Game
**4,098/4,852 (84.46%)**, Init 492/492, Debugger 181/181; zero drift and 754
different. **202 more** are needed for 4,973/5,525, the 90% threshold.
Conversion totals remain 5,525/6,038; this replaces an already converted stub.

## Source and measured boundaries

`func_15011D60` in `conker/src/game_3F1F0.c` is installed from its qualified semantic recovery.
The qualified semantic owner `selected-source.c` is SHA-256
`b9556fbe8c4edfb11184ce26e7663db7d6ba0f08b36e685d4216eeae136d42be`.
The retail routine is VA 0x15011D60..0x15011F14, prepared 0x3F210..0x3F3C4:
**109 body words, three alignment NOPs, 112-word slot**, frame **216**.

The recovered body takes one source pointer, returns one regardless of
allocation success, zeroes a 76-byte payload, records the source pointer and
low byte of its +0x1C word, sets the >=4 alternate flag, and uses unsigned
RNG remainder `%121 +300` for the lifetime. Eight resource calls use the original
8-byte row stride. The query sets flags byte 3, value17 byte 21 and word18
tag, using mask 0x11A0 and current signed D_800D3094 count. Its last matching
record supplies signed halves at offsets 0,4,6, or only the final value is set
to 10; the payload's earlier bzero supplies the other fallback zeros. The
factory receives `(300,-1,-1,-1,0,56,76,255,1)` and success copies 76 bytes to
created+0x28. No broader gameplay interpretation of those three values is claimed.

The existing factory definition/header carries the byte count in a legacy
`struct37 *` parameter. The source preserves that declaration and uses an
explicit count-to-pointer cast, with a comment. It does not introduce a new
incompatible prototype or repair shared headers. Query member layout and names
match the existing callee's anonymous structure. Native checks use explicit
providers; they do not qualify the legacy factory C body as portable source.

An explicit signed cursor with low-byte wrap recovers the single saved index
lifetime. A real resource result local and interleaved pointer declarations
recover the original frame, saved registers and both object addresses:
payload at entry SP-76, query at entry SP-140. No dummy variables, artificial
padding, instruction words, inline ASM or compiler-profile changes are used.

## Closed schedule proof

The selected raw body emits **95 words directly**. Exactly **14 words** differ,
all within the 15-word basic block at +0xB4..+0xF0. The other 94 instructions
are byte-identical; the one equal word inside the block makes 95 direct words.
The block contains only independent private stores, query argument setup and
the global count load: no calls, branches or FP arithmetic.

`schedule_proof.py` proves the same complete GPR/FPR/written-memory state after
that block for arbitrary initial register and memory-byte expressions, with a
symbolic stack base disjoint from the mapped global count. Its instruction
multiset also agrees. Three effective controls reject wrong query offset,
global address and private store. Identical prefix/suffix instructions then
preserve the call contexts. Fault/interruption prefixes are not asserted.

## Connected guest, ABI and native evidence

There are no aligned direct Game JALs to the target. The sole loaded aligned
literal is callback slot 9 at 0x80082F64 in D_80082F40. The original 16-word
dispatcher `func_15013FC4` preserves its incoming A0 through JALR, proving the
one-pointer machine interface. Its historical C declaration uses a void/no-arg
callback; this packet does not claim that legacy C function-pointer type is a
portable native interface or change it.

The guest screen passes **697 direct pairs +697 callback pairs**, 2,788
executions, and an additional null-callback pair. Every target and dispatcher
word is reached. Original instructions are connected for the 272-word query,
36-word clamp, 49-word factory, 39-word bzero and 11-word memcpy. Fixed arguments
exercise 137 query words, 32 clamp words, 47 factory words, 33 bzero words and
all copy words. This does not claim every helper path is reached. RNG, resource
lookup and lower allocation remain explicit providers.

Both streams agree on the entire final memory (including private bytes), all
GPR/FPR state, HI/LO, recorded calls, full 52-byte query buffers and argument
addresses, eight lookup arguments, and all 76 payload bytes. The corpus covers
tag boundaries and wide mapped byte tags, all 121 RNG remainders, high unsigned
RNG inputs, negative/zero/positive counts, null allocation, fallback and last
matches, both stack phases, source/output aliases and provider mutation. The
actual query reads only offsets 0x15/1, 0x17/1 and 0x18/4 from its query object.

SDK32 checks pass **505 cases/profile at O0/O2/O3**, 1,515 executions, with
declared source/query/payload objects, strict aliasing, no inline/builtins and
UBSan traps. Five effective source controls fail. Native tags are restricted
to 0..7. The wider mapped guest cases do not establish native array bounds or
the legality of every gameplay tag. The next-symbol address 0x800A1C40 is not
treated as proof of a C object extent.

## Padders, Make and complete image

Both padders reproduce the full 112-word slot and all relocations with
**14 expected-word/relocation guards**, no inserted/omitted words. The three
alignment NOPs are kept separate from the 109-word body. Independent original
ASM substitution yields the same entire owner object. The raw/padded neighbor
`func_15011D40` and literal pools remain unchanged. The existing guard prefix
is byte-identical, and a wrong expected word fails closed.

**16 real GNU links / four placements** agree across original, normalized raw
and both padded streams, including all ten relocation sites and four HI/LO
bindings with moved carry boundaries.

The owner's actual route has **three stages: compile, generic pad, assemble**,
unchanged O2/g3/mips2/o32. The baseline exactly reproduces its current padded
owner. A fresh selected replay proves every raw byte after explicitly
predicting **43 source/header timestamp fields**, each within the real compiler
process epoch and validated by its preceding path, following byte count and
source hash. All two raw functions and bindings remain unchanged. The initial
40-record assumption was rejected; its output is retained. No debug section
is excluded and no clock/compiler is changed.

Independent original and actual-C full links equal the every-byte predicted
ELF, SHA-256 `5bcff5e491206060826ebf550810c10610b6b38e5289762259cd643765773c40`.
Exactly **332 bytes change: 330 target code +two size metadata**, zero growth
or exclusions. The sole definition-extent change is 12 to 436 bytes, with no
symbol-order permutation. All other loaded bytes, definitions and addresses
remain intact. GameData is exact across 189,088 bytes /720 owners. Four
effective image controls reject target, neighbor, extent and header drift.

## Package and production acceptance

The ignored evidence bank is
`conker/build/game-tagged-resource-constructor-15011d60-n145-private/`.
Its immutable original bank has 5,244 inputs and 4,822 copied snapshots;
67 independent qualification artifacts retain the selected source, raw owner,
original fragments, both padders, complete image and all focused receipts.

The public task comprises twelve files under the prefix
`game_tagged_resource_constructor_15011d60`. The primary tools copy passes its
fresh suite. The initial isolated-root run exposed three committed dependencies
not present in the inherited dependency set: the record-query candidate, record-
query test oracle and clamp oracle. Their Git contents were independently
verified, separately copied and appended to the package input mapping, without
altering old banks or the real sibling checkout. Both selected tools roots then
pass two fresh preinstallation tests each, with seven identical report rows,
identical imported code/data closure and no report exclusions. Shared tools-check
passes. Tools are committed before source/guard installation.

The production build compiles only the affected owner through its original
three-stage route. The entire actual production ELF equals the independently
predicted original-ASM and actual-C images. All 112 slot words, all other
functions/addresses/bytes, the unchanged neighbor `func_15011D40`, literal pools,
conversion rows, old guard prefix and protected data pass their gates. Exactly
14 target-only guards are appended. Two fresh installed tests per tools root
check actual production words, the original connected callback/query helpers and
the actual live C body under SDK32; their five reports agree with no exclusions.
The unchanged private full-image receipt is explicitly reused, separate from the
fresh production every-byte comparison.

The build retains the existing duplicate-recipe warnings for generated_12D630,
generated_F44D0 and generated_F5800. It exits zero; this is not a warning-free
build claim. No recipes or shared headers are changed by this recovery.

The final whitespace check rejected one extra blank line after the last C
closing brace. `source-ending-normalization.json` records its removal without
altering the original qualification bank. The installed production source is
SHA-256 `8a75fa92d6f18570f182c90df7fa5f6217e3fc257fcf83c97e70d2dc3d212dec`;
its declarations and complete semantic body are unchanged, with body SHA-256
`00dfbb4a6007a5c261629eff12e37aa2e83717f8206854c6b3ddfc89a55fb166`.
The tools manifest pins that final source ending separately. A fresh actual
production rebuild still equals the same whole-image prediction; both installed
root suites are rerun for the updated manifest. The earlier preinstallation
receipt belongs to the original, byte-for-byte identical function body.

## Graph, commits and continuation

Run the existing native `graphify update .`; its fail-closed retention check
keeps the complete graph if the local scanner proposes losing nodes. A scoped
AST refresh covers this two-definition owner and the new task modules, retains
all prior node IDs, preserves the unchanged neighbor's proven metadata and
records the current target definition. This is a retained scoped update, not a
full-corpus extraction. Observe actual detached commit-hook producers to terminal
state before banking the final graph. The committed tools and consumer revisions
are recorded in `final-checkpoint.json` after closure, with fresh committed-pair
replays and six effective process-local read-injection drift controls.

The 90% goal stays active. Qualify another remaining Game placeholder from the
fresh unmatched queue; preserve all unresolved private candidates. Codex made
zero Claude calls. The host root and named archived references were inspected
read-only; host transfer, gameplay and hardware remain unqualified. No host code
or frozen Release executable was changed, built or launched.
