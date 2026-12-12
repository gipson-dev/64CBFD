# Game sequence camera setup and actor reset guarded match

Verified: 2026-12-12. Target `func_1501EA18`, VA
`0x1501EA18..0x1501EC38`, ROM `0x4BEC8..0x4C0E8`, owner
`game/generated_49D30`, source `conker/src/game/generated_49D30.c`.

The former zero-return placeholder is recovered as `void(s32 group)`.
It copies five live camera values into an inline 96-byte command packet,
queues setup command 7 and optional commands 8 and 10, and handles command 6
or the skip flag after reloading the phase and disable gates. Both optional
parameter sentinels are the original 999.0f constants. The group byte at
packet offset 0x5A remains an actual alias in its retained tail. The routine
then refreshes the group when needed, collects actors, scans all 25 actor
records, and clears byte A4 and motion fields B8/C4 for active accepted
actors. Its final phase-gated update restores the saved float and three
signed halfword coordinates.

The original function name remains the binary cross-reference; its source
comment describes the recovered behavior. Only the target body and its local
typed declarations change. The existing scalar end-marker declaration,
other owner bodies, shared headers, original assembly, Makefile, compiler
profile, layouts and conversion rows are preserved.

## Source, scheduling and object evidence

The real IDO 5.3 owner recipe retains O2/g3, MIPS2/O32 and its existing
`-Wo,-loopunroll,0` setting. Semantic C emits all 136 words, the original
40-byte frame, and 134 words directly at their retail offsets. The complete
retail slot is 544 bytes, with no alignment tail.

Two expected-word and relocation guards reverse only independent actor-range
LO16 initializations at words 93/94. Their ADDIU operations write distinct
saved registers, access no memory, and do not trap or alter FP state. A
symbolic proof establishes identical post-pair state for arbitrary incoming
registers and independent symbol placements. No branch, call continuation or
entry targets the second word. All other 134 words and bindings already
agree, so the proof covers every later actor-loop path without restricting
provider effects. Four symbol placements include HI16/LO16 carry boundaries;
five altered instruction/binding controls are effectively rejected.

All 698 prior owner guards remain an exact prefix. There are no insertions,
omissions, retirements or slot growth. Both complete owner padders agree with
the independently assembled original function substituted into the frozen
owner. All 56 other functions, their bindings and pools remain fixed. Sixteen
GNU links verify independent rebases; six stale expected-word/binding and
three altered replacement/stub controls fail as expected.

## Interfaces and execution evidence

A fresh aligned ROM census finds one direct JAL at `0x4BDA8` and no function
pointer literals. The complete original parent `func_1501E81C` image is
127 words with a 72-byte frame and is ROM-verified. Its two-word call/delay
leg at `0x1501E8F8..0x1501E900` forwards the group from saved S0, originally
parent A1. The return is unused. The following two instructions are inspected
but are outside the connected execution. The actual call leg and complete
target pass 192 cases and 576 original/raw/fitted executions; this is not
whole-parent execution.

The actual SDK owner compiles quietly with IDO and passes native translation
unit syntax checks. Thirty layout/width/sign pins and four conflicting
function interfaces produce 68 hard compiler rejections. Typed packet,
camera, 812-byte actor, void root and existing queue interfaces are checked.

An independent public-memory model passes 608 cases and 1,824 original/raw/
fitted executions. It compares all 23,761 public bytes, complete queue
packets, callback events, registers and traces, including exact NaN payload
bits without masks. Eight provider-mutation modes exercise late parameter,
phase, disable, camera-pointer, group-alias and current/next actor changes.
Queue cursors 0/1/18/19 and both queue banks are covered. Another 256 cases
and 768 executions connect the complete target to the actual original
41-word queue helper. That subdomain excludes synthetic queue-provider
mutation modes; the real helper performs all queue writes, reloads and wrap.
Refresh, collection and predicate providers remain controlled interfaces.

Five complete runs supply 469 actual memory-access cuts. Sixty binary-only
camera aliases make position fields overlap the live private frame or
incoming homes. All 60 return, and original/fitted literal states agree.
These private aliases and access prefixes qualify the fitted binary, not
portable C private-stack behavior or asynchronous instruction observation.

Fresh original MIPS runs generate 608 native vectors and 7,401 callback
events. A lossless 32-byte block encoding round-trips 28,893,376 logical wire
bytes. Four separately compiled typed translation units retain the selected
root, the real queue C body, the caller shape, and the driver. An owned Linux
32-bit test process maps its typed fixtures at the guest data addresses,
preserving real packet/group and end-marker aliases without pointer masks.
Character access preserves raw floating object bits; 201 numeric fields have
explicit endian conversion. O0, O2-LTO and O3-LTO each pass 1,824 direct,
volatile function-pointer and caller-shape calls: 5,472 in total. Strict
aliasing, UBSan traps and fatal LTO interface checks remain enabled. Fifteen
defined C controls finish with observable rejection.

The first negative native run exposed a harness failure path: after noticing
an unexpected queue event it continued into a non-queue packet sentinel.
The corrected fixture returns immediately on that event mismatch. Production
C is unchanged, and every profile/control passes on the corrected fixture.
The stopped native25 run and earlier source/literal probes remain retained.
The cold replay also caught an older generated-header name in native26.
Native27 requires all three generated includes to exist in its fresh replay
directory, with no native25/26 header dependency. Both corrected native
replays pass. Five unchanged pre-install qualification roles are reused
under exact source, input and helper hashes; the native and image roles are
fresh. Installed suites repeat all seven roles freshly.

## Production, progress and scope

The real isolated three-stage Make recipe performs one IDO invocation. Its
owner and linked ELF equal the independent original substitution and complete
image predictor. The measured delta is **471 bytes:
445 code bytes and 26
symbol-size/order/name metadata bytes** (14 in `.symtab`, 12 in `.strtab`).
Image growth and excluded bytes are zero;
symbol permutations: 4. All 1,455 recorded
objects are audited, with the other 1,454 and 5,947
other named functions fixed. All 189,088 protected data bytes across 720
owners remain exact.

The ordinary production dependency plan performs all 704 IDO invocations
without forced-old overrides. The ELF is
`7a317675f47b3f4829fdc1229907ef393b4825e01bfa3ec3d258c962c86259b3`. Ready Make requires no additional compilations.
Both tools namespaces pass all seven focused roles before and after adoption;
an independent overlay preserves all 358 real sibling dirty states. Prior
unchanged broad suites are explicitly reused under fresh helper hashes.
Existing duplicate-recipe Make and ignored CRLF control-character warnings
remain recorded in the build logs. The same CRLF warnings occur in N353;
all header fingerprints, rebuilt objects and the complete image are checked.

Production totals are **4,959 / 5,527 (89.72%)**, Game **4,286 / 4,854 (88.30%)**,
Init **492/492**, Debugger **181/181**, zero drift and 568 still different.
The active 95% goal needs **292 more** to the current 5,251-function threshold.
The earlier 90% milestone is 16 away and does not close the active goal.

Private inputs, failed probes, contexts, source and complete replay artifacts
remain in `conker/build/game-next-function-1501ea18-n354-private/`.
The private bank is independently read back before installation. The final
checkpoint seals later receipts, installed replays, graph and actual local
tools-first/consumer commits. Root README changes only two aggregate rows.

Whole-parent execution, opaque provider implementations, FCSR/traps,
asynchronous memory, hardware and gameplay are not established. The sampled
sibling host scene has an empty target stub without active-build provenance;
it is unchanged, with no Release build, launch or save modification. Private
N330/N332/N339/N344 holds remain uncredited, and the final27 assembly
inventory boundary is unchanged. Codex is the sole writer; routine work used
zero Claude calls. Continue with `func_1501E81C` after a fresh graph query,
qualifying its conditional saved-scene lifetime before source adoption.
