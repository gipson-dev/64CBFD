# Sine-driven actor-byte callback direct C match - 2026-12-10

`func_15162510` now emits all **140 retail words / frame40 directly from C**,
with no guards, inserted/omitted instructions or alignment tail. Owner:
`conker/src/game_18D770.c`; VA15162510..15162740, ROM18F9C0..18FBF0.
The original slot SHA256 is
`9d885d37de938ce11e1a082db4963c7942bb819370d51d96ba554331cb39b64a`.
Only this callback receives one matching credit. Total **4,935 / 5,527
(89.29%)**, Game **4,262 / 4,854 (87.80%)**, Init492/492, Debugger181/181,
zero address drift,592 different. **40 more** reach the current threshold4975.
N324 remains private/uncredited, and the final27 absolute-C/progress-span audit
remains open. This checkpoint does not complete the overall90% goal.

## Source, allocation layout and real callback API

The real API is `s32 func_15162510(struct225 *record)`, matching the dispatcher
cast in `func_151603FC`. The function computes its actual payload pointer
before calling sine, writes three actor bytes using the retained sine value
and live base/amplitude fields, advances phase with its live rate/time scale,
wraps it and returns1. The target pointer reloads for each byte store. The
payload pointer survives the wrap call; its result overwrites the retained
payload phase. Byte meanings beyond their observed offsets are not guessed.

The payload begins at the explicit **24-byte allocation offset** used by
`func_1516037C`; it is a32-byte `struct235`. The generic SDK `struct225` is52
bytes, so pointer arithmetic by `record+1` is incorrect. The chosen source uses
`(struct235 *)((u8 *)record+0x18)`. Earlier138-word/frame24 probes lost this
payload-pointer lifetime. A140-word probe using `struct237*` matched the words
but did not match the registered callback type; it is unselected. Retaining
the pointer before sine with the correct callback API gives the direct match.
The root prototype is corrected inside the owner. The old incorrect commented
reconstruction is removed, with no shared-header or provider-source changes.

The ROM contains one exact pointer literal at22FBDC, mapped to
**D_8008B0F0[11] /8008B11C**. There are no literal direct JAL callers or unowned
JAL occurrences; this does not exclude computed callers. The original41-word
dispatcher executes its actual JALR through that registry entry. Its timeout,
disabled-callback and successful-return paths are checked. The constructor
offset is inspected and pinned; a full constructor/allocator execution is
not claimed. The destructor is a bounded leaf in expired-record cases.

## Focused qualification and limits

The output-coverage label is strengthened in [Note 2968](2968-game-actor-byte-output-coverage-refinement-20261210.md). Earlier initialized byte bases were not themselves proof of every observed output value; the revised fixtures measure all256 outputs directly. Source, whole image and matching credit are unchanged.


The actual five-stage GLOBAL_ASM Make recipe keeps O2/g3/mips2/o32. All77 raw
and padded neighbors,73 prior owner guards and pools remain unchanged. The
owner contains76 C definitions and2 retained GLOBAL_ASM references. Both the
generic and generated layout routes equal an independent original-assembly
substitution, SHA256
`11acd39ab1e62a5467733b80b2d8ef1dbe6781ab562d492059169262e1ec6464`.
The generated route uses a ROM-checked layout witness only in private tests.
No production assembly or copied-ROM body is introduced. All named symbol
fields,9 inherited ASM orphan strings and unchanged register masks/options
are accounted for. Sixteen GNU links cover four layouts and all three
relocation symbols, including HI/LO carry boundaries.

Guest checks cover **1,154 cases /3,462 executions** of original, raw and
padded code, with complete returned states/access traces equal.133/140 root
words are visited; unvisited words are preserved literally and no whole-word
coverage claim is made. All256 output values, out-of-range/nonfinite conversion
paths, callback mutations, two stack phases, aliases and restoration of the
incoming conversion-control state are checked in the existing bounded model.
That nontrapping FCSR model is not hardware FPU emulation or portable C
semantics for out-of-range casts.100 original/padded access-cut pairs pass.

The actual41-word dispatcher runs **288 cases /864 executions**, visiting40
words. Its return-zero callback branch is additionally caught by a defined
native root-return mutation. The actual104-word sine and24-word wrap execute
together in **16 cases /48 executions**, visiting93 and24 words respectively.
This is connected emitted-code evidence over those inputs, not complete math
or gameplay coverage. `D_800BE9A4` has no file-backed ELF value; its runtime
scale is varied explicitly rather than inferred as zero from the ROM.

Native SDK32 qualification uses three separate translation units: recovered
root, actual C dispatcher and bounded callbacks. **360 cases/profile at
O0/O2/O3 =1,080 runs**, including every output byte, pass strict aliasing, LTO,
trapping UBSan and float-cast-overflow instrumentation. Real allocated record
storage contains the header member and typed payload; SDK actor objects are
aligned.19 SDK layout pins and20 effective ABI rejection controls pass under
IDO and native32. All8 ordinary defined C mutations compile and fail explicit
checks. Signals, timeouts and invalid access earn no control credit.

Native fixture17 had diagnostic/extraction errors. Fixture18 then trapped on
the guest-only odd actor alias; GDB localized variant6/alias1. These emitted
byte-alias cases remain guest-only because a native `struct226*` requires
alignment. Fixture19 passes a narrower native corpus but drops odd stack-phase
byte cases; its blanket256-value metadata is superseded. Final fixture21
removes guest-only stack/FCSR parameters before deduplication and explicitly
asserts coverage of all256 output bytes. It retains all sanitizer checks.
Public replays reference the pinned old GDB diagnostic without rerunning or
crediting that invalid fixture. The native dispatcher extraction removes only
an unused, nonemitting `pad` declaration; production neighbor source is intact.

## Whole image, repositories and continuation

Actual isolated and production Make each run one IDO invocation through all
five stages. The fresh1454-input original-substitution link, independent
whole-image predictor and production ELF agree: **371 changed bytes =369 code
+2 symbol-size metadata**, no permutations, growth or exclusions.5947 other
named functions,1454 other objects and189088 protected bytes across720 owners
remain fixed. All1455 recorded objects and frozen production inputs are
audited. Only the root source, owner object and ELF change; the guard ledger,
conversion rows and denominator remain identical.

Production ELF SHA256:
`7c05204defb1786bb2fb7df0a8b98400b929c29dddbd0fc486cd99b28677b706`.
Private qualification is in `game-next-function-15162510-n325-private`.
The pre-adoption read-back bank contains476 members, SHA256
`74fe3b959e93473ba8eec72d45087822650ba2e4029483fcb36c5e2f5988f12e`.
Public `game_actor_phase_bytes_15162510_match` provides six focused tests.
Both embedded and owned sibling namespaces pass freshly before/after adoption;
shared tools checks pass in both namespaces, and10270 prior helper/fixture
hashes are freshly checked. Broad unchanged suites and the actual Make/link
receipts are explicitly reused. The real dirty sibling's358 files/status,
sources, baselines, originals, ROM, saves and all banks are preserved.

Graph reconciliation retains every100441 prior ID, all75 unchanged C neighbor
annotations and2 assembly/provider references; it is scoped extraction, not
full-corpus reextraction. The N324 type/copy boundary is retained in its own
uncredited graph handoff. Ordinary shrink refusals are recorded without force.
Actual graph-writer processes must be terminal before publication. Tools are
committed before the consumer pin. Root README receives two aggregate rows
only. No Release artifact is touched, no push is performed, and Claude calls0.

Continue with **func_151621B8**,143 words in the same owner, after a fresh
Graphify query/freeze. Keep N324's compatible type/copy scheduling, prior
compiler/decoder/rounding deferrals and the final symbol/span audit open.
