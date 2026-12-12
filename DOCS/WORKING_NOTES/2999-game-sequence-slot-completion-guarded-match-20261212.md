# Game sequence slot completion guarded match

Verified: 2026-12-12. Target `func_1501E81C`, VA
`0x1501E81C..0x1501EA18`, ROM `0x4BCCC..0x4BEC8`, owner
`game/generated_49D30`, source `conker/src/game/generated_49D30.c`.

The zero-return placeholder is recovered as `void(s32 mode, s32 group)`.
An active slot sends its sequence byte with opcode 16 for zero mode or 15
for nonzero mode. The routine resets its previous timestamp to -100 and
current timestamp from the unsigned 16-bit sequence limit, stops the live
scene/sequence, clears slot flags, and calls the cleanup, actor reset, camera
setup and release providers. It clears the three FOV overrides and forwards
two live fields from the camera pointer cached on entry, with scale 1.0f.

A nonzero phase requests the next sequence through the five-argument
initializer. Scene 0x25 temporarily replaces the current scene and restores
its saved value when the reloaded post-call scene still selects 0x25.
A zero phase optionally requests the six-argument fade and clears the final
global flags. Callback-sensitive event, phase, scene, hook and parameter
reloads retain their original behavior.

The name remains the original binary cross-reference, with descriptive local
names and a source comment. Only the target body, its two forward prototypes
and its local typed declarations change. All 56 other owner bodies, shared
headers, original assembly, profiles, Makefile, layouts and conversion rows
remain fixed. The actor reset keeps its real unused `struct127 *` argument;
the caller preserves the group bits with an explicit 32-bit pointer cast.

## Source, guards and scope

The real IDO 5.3 recipe retains O2/g3, MIPS2/O32 and the existing
`-Wo,-loopunroll,0` setting. Selected C emits the complete 127-word body and
72-byte frame. All private event, cached camera and saved-scene locations
agree with retail. The event begins at incoming SP-8; only its first byte is
initialized by the routine. Its untouched tail has no portable C value claim.

Seventy-four words match directly at their retail offsets. Fifty-three
expected-word and relocation guards normalize proved GPR allocation and
independent scheduling. All 700 prior owner rows remain an exact prefix;
there are no insertions, omissions, retirements or slot growth.

The path proof covers all 127 reachable words in both streams, across two
groups and 26 paths. Public reads may commute within a stable provider epoch;
stores and calls remain ordered. Providers can mutate public state, the
four-byte event, six outgoing homes and all volatile registers. Saved ABI
state, call arguments, event byte, ordered stores and read multisets agree.
Four independent symbol placements include HI16/LO16 carry boundaries, and
18 meaningful instruction controls are rejected. The first byte-store
control was ineffective because AT's address high word has a zero low byte;
the final control stores the group value and fails on group one.

Twenty-two paths have defined ordinary C behavior. Four paths transition
the scene byte from non25 before the initializer to 25 afterward and would
use an uninitialized saved-scene local. Those paths remain outside the
portable C/native contract. The compiled raw/retail flows are compared on
them with arbitrary initial private bytes; the fitted binary is checked
literally. The source does not invent an initial scene value or add a new
runtime gate. Asynchronous mutation, MMIO, FCSR/traps, opaque provider
implementations, complete parents, hardware and gameplay are not established.

## Object, interface and caller evidence

Both complete owner padders equal an independently assembled original
function substituted into the frozen owner. All 56 neighbors, bindings and
pools are fixed. Thirty-one external bindings and 62 relocation records are
checked through 16 GNU links. All 108 stale expected-word/binding controls
and three replacement/stub controls fail as expected.

The complete SDK owner compiles quietly with IDO and passes native syntax
checks. Sixteen layout/width/sign pins produce 32 hard failures when altered;
six conflicting function interfaces produce another 12 hard failures.
The root, dispatcher, FOV and unused actor-pointer interfaces retain their
real argument classes and widths.

A fresh aligned ROM scan finds exactly three direct JALs and no pointer
literals. Complete parent images are ROM-verified. Their connected legs are:

| Parent | Complete words/frame | Executed leg | Mode/group register |
| --- | ---: | --- | --- |
| `func_1501D348` | 473 / 120 | `0x1501DA28`, 6 words | 0 / S5 |
| `func_1501DE18` | 59 / 48 | `0x1501DED8`, 3 words | 1 / S4 |
| `func_1501E2F8` | 66 / 56 | `0x1501E364`, 9 words | 0 / S1 |

These legs and the complete target pass 864 cases and 2,592 executions.
Twelve additional branch-likely skip cases run 36 times. The mode-one
assignment annul, the second caller's mode-one immediate, and the third
caller's annulled T3 assignment are checked. All three continuations leave
the callee return unused. Complete parent execution is not claimed.

## Guest and native evidence

The independent model passes 1,408 ordinary cases and 4,224 original/raw/
fitted executions. It checks all 2,349 selected public bytes, complete guest
RAM, every callback argument, the event byte and 18-field callback snapshots.
All 10,208 original provider observations agree. Eight mutation modes test
late event IDs, cached camera pointers with live FOV fields, phase/scene
changes, temporary scene visibility, hook/parameter reloads and final flags.
Full-word mode values, byte boundaries, unsigned limits and exact exceptional
float bits are included. No NaN-class or public-pointer masks are used.

Six selected runs provide 201 actual memory-access cuts. Original/fitted
literal states agree at every cut. Sixty-eight camera aliases place FOV
fields in the live frame or homes. Fifty event-relative private writes
produce 40 matching returns and ten matching saved-state failures. Another
64 binary-only non25->25 cases preserve the actual arbitrary initial word
at incoming SP-16. These are literal binary checks, not portable C private
alias, instruction-fault or undefined-value guarantees. Raw access-prefix
parity is not claimed because its independent schedules differ.

Fresh original MIPS executions generate 1,408 native vectors and all 10,208
callback observations. The lossless 32-byte block representation reconstructs
6,614,784 before/after wire bytes. Three separately compiled SDK translation
units contain the selected root, real mode-zero/mode-one caller shapes, and
typed controlled providers/driver. The private event pointer is checked at
its literal guest offset before native role encoding. All public pointers
and floating object bits remain literal. Typed camera fixtures have complete
4,096-byte backing; each wire observes the 1,024-byte prefix containing every
camera field read by this routine.

O0, O2-LTO and O3-LTO each pass 4,224 direct, volatile function-pointer and
caller-shape calls: 12,672 total. Strict aliasing, SSE float transfers, UBSan
traps and fatal LTO interface checks remain enabled. All 16 defined C controls
end with observable rejection. Undefined saved-scene transitions are excluded
from this native corpus. GCC's known `maybe-uninitialized` diagnostic is
scoped at root compilation and disabled for the LTO link because its valid
callback precondition is external to the function. Other established warning,
sanitizer and interface policies remain intact; production source/profile
does not change for this diagnostic.

The stopped native fixture probes remain banked. An SDK assertion first
rejected insufficient camera backing. Native layout assertions then required
the native compiler's constant offsetof builtin and the established runner
ABI. GDB reproduced the optimized fixture's later SIGSEGV at `movaps` with
ESP modulo16 equal to4. The corrected owned assembly entry aligns ESP before
calling C. Native24 passes all profiles and controls with this entrypoint;
the production root is unchanged by all fixture fixes.

## Production and continuation

The actual isolated three-stage Make recipe performs one IDO invocation.
Its complete owner and ELF equal the independent substitution and full
prediction. The only delta is **434 bytes: 432
code bytes and 2 function-size bytes**.
Image growth, symbol permutations and exclusions are zero. All 1,455 objects
are audited; the other 1,454 and 5,947
other named functions remain fixed. All 189,088 protected data bytes across
720 owners and the complete linker map remain exact.

The ordinary production Make performs all 704 IDO compilations, with no
forced-old overrides. The actual ELF is
`edc5e4802b4908c742b1707a4a80ef03a13be1d02b36b9122451d04280a59210`. Ready Make needs zero extra compilations.
Both tools namespaces pass all seven focused roles before and after
installation. The independent overlay preserves the real sibling's 358
dirty states. Unchanged broad suites are explicitly reused under fresh
helper hashes. Existing duplicate-recipe and ignored CRLF warnings remain
in the production log, with unchanged headers and exact rebuilt objects.

Production totals are **4,960 / 5,527 (89.74%)**, Game **4,287 / 4,854 (88.32%)**,
Init **492/492**, Debugger **181/181**, zero drift and 567 still different.
The active 95% target needs **291 more** to the current 5,251 threshold.
The intermediate 90% threshold is 15 away and does not close the active goal.

Private baselines, source, stopped probes and complete replays remain in
`conker/build/game-next-function-1501e81c-n355-private/`. The private bank is
read back before installation. The final checkpoint records actual local
tools-first/consumer commits, hook termination, installed replays and graph.
Root README changes only its two aggregate rows; this note owns the recovery.

The sampled sibling host target remains an empty stub without active-build
provenance. No host source, Release build/launch or real save is changed.
Private N330/N332/N339/N344 holds stay uncredited; final27 ASM boundaries
remain fixed. Codex is sole writer; routine work used zero Claude calls.
Continue ordinary Game matching after a fresh graph query, including the
remaining sequence-key provider `func_1501F72C` after qualifying its complete
original slot and callers. Keep every new candidate uncredited until its
own source/ABI/guest/native/object/Make/image/production gates pass.
