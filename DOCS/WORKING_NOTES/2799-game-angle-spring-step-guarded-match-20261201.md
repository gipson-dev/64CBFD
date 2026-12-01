# Note 2799: Angle spring step guarded match

Accepted 2026-12-01. `func_151172D8` in
`conker/src/game/generated_142560.c` matches all **114 body/slot words** with
the original **56-byte frame**, no alignment tail, insertions or omissions.
**78 words and bindings emit directly; 36 expected-word guards** normalize
closed temporary-register roles and a permutation of four unescaped private
float cells. All arithmetic and public accesses remain intact.

Production recount: **4,774/5,525 (86.41%) total**, Game
**4,101/4,852 (84.52%)**, Init 492/492 and Debugger 181/181; zero address drift,
751 different. **199 more** reach 4,973/5,525, the 90% threshold. The converted
total remains 5,525/6,038. The broader matching goal stays active.

## Source, callers and helpers

The preserved original slot is VA 151172D8..151174A0, prepared 144788..144950,
in `conker/asm/142560.s`. A single actor+0x3C word supplies a signed 10-bit
target angle and an arithmetic upper 22-bit sound selector. The 12-byte sound
table entries expose only their signed16-bit sound ID; their remaining 10 bytes
stay opaque. The source retains pre-call damping, acceleration and velocity,
optionally dispatches sound when starting from zero velocity, advances by the
integer timestep, obtains a wrapped signed angle difference, applies magnitude
acceleration and damping, settles under two strict thresholds, then performs
the original single 360-degree wrap and stores velocity. It preserves signed
zero at the early return. Comments explain the shared-word capture, selector
reuse, signed error/magnitude distinction and dead acceleration scratch reuse.

All three original direct callers are complete 10-word wrappers:
`func_151174A0` uses angle+8, `func_151174C8` uses+4 and `func_151174F0`
uses+0. Each passes A0 actor/A1 float bits and stores F0. Caller-saved V0/V1
and temporary registers are not consumed. The aligned loaded-pointer census
finds no target-address literals. The recovered interface is
`f32 func_151172D8(u8 *actor, f32 angle)`.

The existing C angle helper `func_15048A70` is already byte-exact across its
24-word slot; tests execute both its real C body and original instructions.
The 120-word original `func_15114D24` sound helper has no FP instructions and
accesses only its 24-byte incoming integer argument area, leaving target-private
float cells untouched. Pitch and range are signed halfwords. Its return value
is ignored here; no handle meaning is inferred from its legacy s32 declaration.
The sound sentinel -1 cancellation, prior-handle stop and normal 12-argument
audio submission run in guest tests with bounded nested audio API providers.
This does not restore or qualify all flag modes of the sound helper.

## Compiler and complete owner

The normal O2/g3/mips2/o32 profile is unchanged. The complete five-stage
GLOBAL_ASM preprocess/IDO/postprocess/generated-pad/GNU-as recipe retains
all **83 neighbors**, their relocation identities, and literal pools. The owner
has 74 C definitions and 10 existing assembly fragments. Both full-owner padders
produce identical bytes to independent original-target assembly substitution.
This owner's generic layout needs no private boundary correction. Raw objects
have no .data section; the padded owner has an empty .data section. The pool
audit compares raw-to-raw and padded-to-padded explicitly; no bytes are excluded.

The structural proof checks all 114 words/bindings, 113 overapproximated branch
paths, every temporary definition/dead boundary, and initialization before every
private-float read. The four cell offsets map raw 0x30 -> retail 0x24, 0x24 -> 0x2C, 0x28 -> 0x34,
0x2C -> 0x20. Frame size, saved RA, argument homes and outgoing argument slots stay
unchanged. Private addresses do not escape. Five structural/binding controls
fail, and each padder rejects a wrong expected guard word. The prior guard CSV
is an exact prefix. This proof observes ordinary public objects disjoint from
the unescaped private frame and o32 interfaces; it does not claim private-frame
inspection, hidden-register observers, MMIO, FCSR or fault-prefix equivalence.

## Execution and image evidence

- Guest: **9,312 executions**, comprising 3,008 direct cases in original/raw/
  canonical streams and 96 complete-wrapper cases in all 3 streams. All 1,024
  signed targets, zero/negative-zero, wrap/threshold edges, time/damping signs,
  sound IDs/handles and callback mutations are covered. All 112 CFG-reachable
  target words execute. The remaining words at 1511744C and 1511746C are proved
  unreachable by the retail CFG and remain covered by structural identity.
  Canonical complete state agrees; raw o32/public state agrees. All 6 root sound
  arguments and 12 nested audio arguments are checked. Five instruction controls
  fail. The 24-word angle and 120-word sound helpers execute as original guest code.
- SDK32 native: **8,592 executions** over 2,864 defined-object cases at O0/O2/O3,
  with strict aliasing, no-inline, UBSan traps, asserted 32-bit types and actor
  layout. Every case checks all 136 actor bytes, scalar/table results and call
  order/arguments against expectations independently rechecked on original ISA.
  Actual C angle helper is connected; sound is a typed bounded provider.
  Ten source controls fail. Negative table indices remain guest-only. GDB
  identified an initial freestanding-launcher SSE alignment defect; native test
  frames now realign with -mstackrealign, without changing production flags.
- **16 independent GNU links**, four placements, eight relocation sites and six
  HI/LO entries: original, guarded raw and both padders agree at every placement.
- Actual five-stage Make predicts every raw byte, including 39 typed debug source/
  header timestamp records with exact paths, sizes, hashes and process bounds.
  All 84 functions/bindings and both padded owners agree; no metadata exclusions.
- Independent original-ASM and actual-C links predict the entire ELF:
  **353 changed bytes = 335 code + 18 symbol/string metadata**, zero growth and
  zero exclusions. The metadata ledger records every byte, target symbol size
  24->456 and the finite serialization permutation. All other definitions,
  addresses, loaded bytes and all 189088 GameData bytes / 720 owners are preserved.
  Four image controls fail. Production equals that independent prediction.

Production ELF SHA256: `52f9a6c29cb60e5481887ef9862e284e36792addf016f6fcb73c4e73ab08b20d`.
Selected source SHA256: `ecfa659f10b8cff65160cf6553c12054da6a692469276ff93a2d356d2ad5753e`.
Padded owner SHA256: `06b12d2097bcdb7357ad77999a43c9d065f7e43a6ea614471a8776de1a83cda6`.

## Banking and continuation

The ignored evidence bank is
`conker/build/game-angle-spring-step-151172d8-n149-private/`. It freezes 5,300
live inputs, 4,879 original copies and an independently verified graph archive.
Sixty qualified artifacts have separate copies and SHA256 fingerprints. Twelve
public replay files use prefix `game_angle_spring_step_151172d8`. Both isolated
tools roots pass two fresh preinstallation tests each with seven equal reports,
then two installed tests each with five equal reports and exact imported-code/
data closure. Shared tools-check passes. Tools are committed before installing
only the source and target guards. Production compiles only this owner.

One packet-only Claude advisory call was completed. Its proposed zero-local
variants were rejected by independent compiler screens; it contributed no
matching credit. Codex performed all implementation and validation. The real
dirty tools sibling stays unchanged. The prior old-build compression audit
verified 143742 files and recovered 2706870272 bytes without deleting evidence.

Graphify receives a scoped AST refresh with all previous IDs retained, followed
by a coherent consumer commit, terminal hook-writer observation, committed bank,
installed replay and drift controls. Root README receives aggregate rows only.
The next target remains in the unmatched Game queue; the N147 interpolation
family and other private candidates remain uncredited. The sibling host path
has no root Git/CMake project. No host source or frozen Release was edited,
built or launched. Guest/static matching is not gameplay acceptance.

The committed-phase checkpoint checker explicitly binds `func_151172D8`. An
inherited previous-target identifier was corrected and the checker fingerprint
repinned; production source, object and ELF bytes are unchanged. The first
committed bank is retained independently from the repaired replay bank.
