# Linked actor timer effects and burst factory ABI - 2026-12-05

`func_150DFEFC` in `generated_10CD70.c` replaces the zero-return placeholder
with the complete actor-linked effect update. Its 241-word / 964-byte retail
slot at `0x150DFEFC..0x150E02C0` is byte-exact. Semantic C emits 240 words
with the same 176-byte frame. Eight expected-word guards preserve a closed
RNG register cycle, expand one coalesced pointer reload/copy and transport
the two branches crossing that insertion. There are no omissions, profile
changes or handwritten reclassification; all 22 relocation sites survive.

Production is **4,872 / 5,525 (88.18%) total**, **4,199 / 4,852 (86.54%) Game**,
Init 492/492 and Debugger 181/181. Address drift is zero; 653 functions still
differ. **101 further accepted matches are needed for 4,973/5,525 and 90%.**

## Recovered behavior and ABI

The actual callback is `void(struct260 *base)`. Its 52-byte record begins
with the existing 36-byte `struct260` header; the actor pointer, selector
and three signed-short countdowns occupy the state at offset `0x28`.
Established `struct127` field names describe interaction state, unique ID
and coordinates. Invalid interaction state or a mismatched actor selector
expires the record by setting its lifetime to -1. The original requires a
valid actor pointer and does not supply a null check.

Each countdown subtracts a fresh `D_800BE9E4` read and narrows to a signed
short before testing negativity. The first expiry caches truncated actor
coordinates before RNG effects, creates the six-byte header and submits
the eleven-word header factory packet, then randomizes its reset delay.
The burst expiry emits two through four particles with randomized heading,
pitch, duration, alpha and float size, then resets its delay. The last
expiry submits a five-word particle packet and resets its own countdown.
The actor pointer remains cached across helpers; context and priority are
live header-byte reads. Float RNG has a separate sequenced statement so
provider mutations occur before those live tags are loaded.

The header's explicit byte 5 remains unwritten, as in retail. The exact
header provider and copy helper copy all six bytes. Guest and symbolic
qualification preserve the arbitrary sixth byte, including mutations of
the exposed packet. Native C qualification observes the five initialized
bytes and does not claim a portable value for the indeterminate sixth byte.
It also checks all twelve coordinate bytes and all four RGBA bytes.

## Two complete object owners

The twelve-word burst helper's old `s32 func_15107700()` declaration was
incompatible with its real argument and pointer-return ABI. Its owner,
`generated_133190.c`, now retains a clearly marked unmatched `void *`
placeholder with `struct127 *`, three `s16`, `s32`, two `f32`, two `s16`,
`u8 *`, `u8` and `s32` arguments. **This helper receives zero matching credit.**
Its null return remains; IDO emits four incoming A0..A3 home stores before
that return, expanding the placeholder from three to seven words.

The helper's entire 37-function raw and padded owner is compared with an
independent seven-instruction assembly stencil. All 36 other functions,
allocatable pools and register metadata remain fixed in both padders.
Its actual five-stage asm-processor/IDO/padder/assembler recipe is executed
before and after the ABI cleanup. This owner is part of the full-image
prediction and all-object audit, without exclusions.

Both compiler profiles of the main owner preserve all twelve raw/padded
neighbors, ordinary pools, `RETAIL_FUNC_150DFCA8` override and `D_800A0FD0`
binding. Raw register metadata adds exactly GPR bit 30 and CPR1 bits 20..25
for the recovered saved-register lifetimes. Both full padders equal an
independent original-assembly substitution. Four stale word/binding tests
fail closed; two inserted-word corruption tests detect mismatch.

## Qualification

The closed symbolic proof covers 22 terminal segments and an inductive
burst-loop cutpoint at word 121 in two stack phases. All 176 private bytes
agree at every helper and return, with arbitrary typed public/packet
effects and complete ordered FP value/status terms. Nine semantic negative
controls are effective. The 237 reachable original and 236 raw words are
covered. Duplicate load 29 and nonzero-divisor BREAK words 132, 173 and 177
are unreachable; their complete bytes and roles are separately qualified.

Guest qualification runs 383 cases / 1,149 executions over original, raw
and normalized streams. It checks signed timer wrapping, live delta and
tag mutations, cached actor identity, all 11/12/5 outgoing argument words,
burst counts 0/2/3/4, and all four rounding modes. It observes 173 distinct
values of the unwritten header byte. Original and normalized streams also
agree on all literal registers, memory, FP state and access sequences.

The complete aligned-ROM census has one callback literal, at `0x22F0E8`,
and no direct J/JAL words. The actual entry is `D_8008A4E8[80]` at
`0x8008A628`. The complete 45-word `func_15149264` caller passes 192 cases /
576 executions, including 288 child invocations. Its JALR at `0x151492B0`
returns to `0x151492B8`. Lifetime wrapping, skipped updates, destructor
selection, resurrection suppressing free, final free and poisoned ignored
void results are qualified. All 45 parent words are reached.

Native qualification uses the actual SDK32 types in separate target,
provider and one-word typed caller translation units: 512 cases, direct and
volatile routes, O0/O2/O3/LTO, **4,096 executions**. Strict aliasing, trapping
UBSan, LTO type checks and all four rounding modes pass, including inexact
burst arithmetic. Every argument, initialized packet byte, native FP status
and public snapshot is checked at calls, with complete final owner, actor,
output, delta and mark state. Five source mutations are detected. Coordinates
are finite and within the defined signed-32 conversion domain. The native
header-byte boundary above is deliberate; no hardware or gameplay claim follows.

Literal fault qualification passes 248 first-site cuts, 248 sparse prefixes
and 28 invalid guest pointer/stack pairs, including 26 reaching modeled
faults and explicit double-save alignment checks. Raw C invalid-object fault
ordering and hardware traps are not claimed. Sixteen actual GNU links
rebase six movable symbols through four HI16/LO16 carry seams; all normalized
words and 22 bindings agree with the independently assembled original.

The actual private before/after recipes run six compiler passes and eighteen
stages over both owners. Production uses three compiler invocations and nine
owner stages. All 712 production objects are audited. Independent baseline,
two assembly substitutions and candidate links reproduce the complete image.
The zero-exclusion predictor changes exactly 718 bytes: 697 target code,
18 ABI-placeholder code, and three extent bytes. All 5,947 other named
functions, all 720 protected data owners and 189,088 protected bytes stay fixed.
Production ELF SHA-256:
`a0ede50d1b83e9de3e9c493e1972eca432d06e602e5bce717c7a83c4fa78cb05`.

The six-group public packet passes freshly in embedded tools and an
independent frozen dependency overlay before and after installation.
The real dirty sibling checkout is read-only and unchanged. `make tools-check`
passes. Committed-byte audits reuse the exact installed receipts, without
claiming extra fresh suites. Scoped Graphify AST reconciliation covers both
source owners and task Python files while retaining old IDs and neighbor
qualification metadata. It is not a full-corpus extraction.

## Evidence and continuation

Evidence is in `conker/build/game-next-function-150dfefc-n251-private/`.
The pre-install audit verifies 7,531 live inputs, 7,459 frozen copies and
1,077 predecessor private artifacts. Final closure independently banks the
private artifacts and committed inputs; mutable live sources are never
hardlinked into the frozen baseline. Parked N243/N192 work and every older
bank remain intact. No host-port edits/builds/launches or Release changes are
part of this qualification.

The next read-only lead is `func_15107700`, original 121 words/frame 288 in
`generated_133190.c`. Its accepted signature cleanup supplies a valid starting
ABI, while its complete semantic factory body and all callers still need
qualification. No semantic candidate is compiled or credited by that lead.
The 90% goal remains active. Tools are committed before consumer source,
guards, documentation and pin. No remote push is authorized.
