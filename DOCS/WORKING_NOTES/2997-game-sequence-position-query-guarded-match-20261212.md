# Game sequence-position query guarded match

Verified: 2026-12-12. Target `func_1501FC8C`, VA
`0x1501FC8C..0x1501FE68`, ROM `0x4D13C..0x4D318`, owner
`game/generated_49D30`, source `conker/src/game/generated_49D30.c`.

The former zero-return placeholder is recovered as
`void(s32 index, f32 percentage, f32 *outX, f32 *outY, f32 *outZ, s32 group)`.
It leaves the outputs untouched when the unsigned key count is below two,
clamps the percentage to 0..100, converts it to sequence time, and requests
two points and a frame index from `func_1501F72C`. A zero frame flag selects
interpolation through the returned time interval; a nonzero flag copies the
first point. A zero-length interval selects a zero interpolation fraction.
The output stores retain X, Y, Z order, including shared output pointers.

Only this function and its owner-local `D_800969D4` declaration change in C.
The original function name is retained for binary cross-reference, with a
descriptive source comment and typed arguments. Shared headers, the actual
provider stub, other owner bodies, original assembly, Makefile, compiler
profile, layouts and conversion rows remain unchanged.

## Source and binary evidence

The actual owner recipe is IDO 5.3, O2/g3, MIPS2/O32, with the existing
`-Wo,-loopunroll,0` profile. The selected semantic source emits 118 words and
the original 96-byte frame. The retail body contains 119 words and occupies
its complete 476-byte slot without an alignment tail.

Ten symbolic paths compare the original and raw routines using arbitrary
public bytes, provider results and volatile register clobbers. Each provider
epoch allows arbitrary public mutation and stable reads within that epoch.
The calls, read multisets, ordered stores, expressions and all saved ABI
state agree. The private points array is at incoming SP-32 in raw C and
SP-36 in retail; the frame-index word is at SP-8 in both. These are disjoint
provider output objects in the ordinary C domain.

Thirty-six expected-word and relocation guards normalize the four-byte
points offset, register allocation and independent scheduling. Retail's
separate `mtc1 zero,f18` is inserted before the span comparison; the raw
compiler reuses the zero already in f16. There are no omissions, retired
guards or slot growth. All 662 prior owner rows remain an exact prefix of
the guard history. Seventy raw words already match at the same retail
offset; after accounting for the insertion, 82 raw words remain unchanged.

The proof visits all 117 reachable raw words and all 118 reachable retail
words. Each stream also contains one unreachable duplicate zero move, which
is retained in the complete fitted binary. Four independent symbol
placements, including HI16/LO16 carry boundaries, repeat the proof. Thirteen
semantic instruction controls are effectively rejected.

Both complete owner padders agree with a separately assembled original
function substituted into the frozen owner. All 56 other functions, their
bindings and the owner's pools remain fixed. Sixteen independent GNU links
confirm rebased bindings; 74 stale word/binding controls and four altered
emission/stub controls fail as expected.

## ABI, caller and execution evidence

A fresh scan of all 2,467,288 prepared ROM bytes finds one aligned direct
JAL at ROM `0x4CB34` and no aligned function-pointer literals. The complete
701-word `func_1501EC38` image is retained and agrees with the original ROM;
its actual frame is 736 bytes. The connected call leg is 14 original words
at `0x1501F660..0x1501F698`. It passes the mixed integer/float arguments in
a0/a1, the first two pointers in a2/a3, and the final pointer/group at incoming
SP+16/+20. The return value is unused. Its delay-slot group store, t4/t5
continuation reloads and RA's restored private-pointer role are checked in
768 cases, totaling 2,304 original/raw/fitted executions.

SDK qualification emits the complete owner with IDO and checks its complete
native translation-unit syntax. Sixteen layout/width/sign assertions and
five conflicting function interfaces produce 42 hard rejections across the
two compilers. Native behavior uses separately compiled real typed providers,
because the retained unfinished provider bodies intentionally supply no
points; optimizing those empty bodies is outside this SDK syntax gate.

The independent guest model passes 1,680 cases and 5,040 executions. It covers
two groups, indices 0/1/29, unsigned count boundaries through 65535, percentage
clamps, finite and exceptional float values, zero/reversed intervals, all
three outputs, eight public table-mutation modes, six output-alias modes,
and incoming stack phases 0/8. Every stream is checked against the complete
public-memory model. NaN payloads are compared by class only for actual
floating output words. Original and fitted streams agree literally in RAM,
GPR/FPR/HILO state, condition, calls and traces.

Six selected runs exercise 167 actual instruction-access cuts. Another 246
binary-only output aliases span the private frame and incoming homes:
236 return and ten fail saved-state assertions identically. Complete literal
states and fault prefixes agree. These tests do not claim portable C
behavior for private stack aliases or instruction faults.

Fresh original MIPS runs produce 1,680 native vectors. Each checks 436 selected
public bytes before and after the call, with explicit scalar endian mapping,
checked scratch-pointer translation, and complete global pointer-table
identity checks. Three typed translation units exercise direct, volatile
function-pointer, and the recovered caller's contiguous-output call shape.
O0, O2-LTO and O3-LTO each pass 4,400 calls, totaling 13,200, with strict
aliasing, UBSan traps and fatal LTO type-mismatch checks. Twelve defined C
controls finish with the expected observable rejection.

The first O0 fixture exposed x86 float-return quieting of an untouched
signaling NaN in a spare time-array element. The diagnostic records seed 31,
wire byte 337, `7F9CB9D6 -> 7FDCB9D6`. Fixture initialization and observation
now use character access for raw float object bits. The production C was
unchanged; the corrected native fixture passes all profiles. The stopped
fixture, linker-script syntax and SDK optimization probes remain retained.

## Linked image, production and progress

The real three-stage isolated Make recipe performs one IDO invocation. Its
whole owner and linked ELF agree with the independent original substitution
and a complete image predictor. The only ELF delta is **365 bytes: 363 code
bytes and two function-size metadata bytes**. There is no image growth,
symbol permutation or excluded region. All 1,455 recorded objects are audited;
the other 1,454 objects and 5,947 other named functions remain unchanged.
All 189,088 protected data bytes across 720 owners remain exact.

The ordinary production dependency plan performs all 704 IDO invocations
without forced-old overrides. The resulting ELF is
`74ff8390ecf0a7a6830d8493a731814c6960ee0992df19e000fcdc2ec88e4698`.
Ready Make checks require zero additional compilations. Both tools namespaces
repeat all seven focused roles before and after installation; the sibling
namespace uses an independent overlay and preserves all 358 real dirty states.
Unchanged broad suites are reused explicitly under fresh helper fingerprints.

Production totals are **4,958 / 5,527 (89.71%)**, Game **4,285 / 4,854 (88.28%)**,
Init **492/492**, and Debugger **181/181**. Address drift is zero and 569
functions remain different. The active 95% goal requires 5,251 exact
functions at this denominator: **293 more**. The earlier 90% milestone is
17 functions away and does not close the active goal.

Private source, failed probes, original inputs, contexts and complete replay
artifacts are retained under
`conker/build/game-next-function-1501fc8c-n353-private/`.
`private-bank-v40.zip` is independently read back before installation; the
final checkpoint records the actual tools and consumer commits and seals
the later receipts, graph and complete installed replays.

## Scope and continuation

This is a qualified C recovery and guarded binary match for the target.
Whole-parent execution, the real unfinished point provider, arbitrary NaN
payloads, FCSR/traps, asynchronous memory, hardware and gameplay acceptance
are not established. The ordinary proof uses valid typed provider objects;
private aliases and exact access-prefix claims apply to the fitted binary.

The sampled sibling host scene still contains an empty target stub, has no
established active-build provenance, and is unchanged. No host Release build,
launch, source patch or save modification is performed. Private N330, N332,
N339 and N344 candidates remain uncredited; the final27 assembly inventory
boundary remains intact.

Codex is the sole writer. Claude budget: zero calls used; the source, ABI and
ten-path proof were settled locally. Root README changes are limited to its
two aggregate status rows. The detailed recovery stays in this note.

Continue with another ordinary Game function after a current Graphify query,
preferably the remaining sequence-owner routines `func_1501E81C` or
`func_1501EA18`. Qualify their callers and semantics before choosing a body;
do not count private candidates or handwritten/shared-entry assembly as new C.
