# Sampled sprite emitter: direct C byte match

Verified locally on 2026-12-06. Target `func_15109C20`, owner
`conker/src/game/generated_1368C0.c`, original `conker/asm/1368C0.s`.
VA **0x15109C20..0x15109ED4**, ROM **0x1370D0..0x137384**:
**173 words / 692 bytes, frame 168**, with no alignment tail.

Accepted production is **4,880 / 5,525 (88.33%)** total and
**4,207 / 4,852 (86.71%)** Game. Init is 492/492 and Debugger 181/181.
There is zero address drift, 645 different functions and **93 more to 90%**.
The wider goal stays active. Root README receives aggregate rows only.

## Behavior, ABI and local lifetime

The complete void callback replaces its zero-return placeholder. It is the
second `D_80088C64` entry, at VA 0x80088C68 / ROM 0x22D728. The aligned
retail ROM contains no direct JAL or J to the child and exactly this one
pointer literal. The callback receives effect plus five actual shared
`OwnerEffectVector1368C0` pointers. Only effect, sampled position and
direction are used; the other three words are saved but never dereferenced.
The established producer's C body, shared unions and callback type stay fixed.

The child captures the owner pointer from the effect's emission state before
the first helper. Eight float RNG calls provide speed, equal start/end size,
three rotations, two motion components and another motion parameter. Speed
and size use live coefficient triples; the motion fields use their own live
triples and scale. Position is copied after the fifth float draw; direction
is read live and multiplied by the captured speed. The random rotations use
360 degrees; the final motion component uses 124, -231 and its live scale.

Two integer draws choose an unsigned modulo-15 lifetime plus 20 and style
35 or 36. Fixed flags are 0x29E8. The late effect-type byte chooses kind 1
for 0x1A and 2 otherwise. The initial owner pointer is retained while its
identity byte is reloaded late, even if helpers change the effect's owner
pointer. The final `func_15132A4C` call supplies descriptor, resource 3,
value 255, payload size 0, live effect slot and live effect context.

The 124-byte `SampledSpriteDescriptor1368C0` has explicit defined fields and
reserved bytes. Offsets 0x59..0x5B, 0x69, 0x6B, 0x71 and 0x76..0x7B remain
unwritten. Native observers mask only these indeterminate representation
bytes. Source adds no initialization of them. The emission-state handle,
captured owner, speed and descriptor are real semantic locals. With the
complete descriptor and state handle, the normal IDO owner profile emits
the retail frame and homes directly: descriptor SP+0x20, speed SP+0x9C,
captured owner SP+0xA0. Earlier narrower-descriptor and local-aggregate
screens are retained as rejected experiments.

## Literal match and focused qualification

All **173 raw C words and all 37 relocation sites/bindings** equal the
independently assembled original, before padding. No guards, normalization,
instruction insertion, omission or compiler-profile changes are needed.
Both complete owner padders equal the independent original-function
substitution. All nine neighboring raw/padded bodies and bindings remain
fixed. Raw and padded allocatable pools and register metadata are identical;
raw FPR metadata stays 0x003F7FFD. The complete guard manifest is unchanged.

- 512 cases / 1,024 original and raw guest executions reach every word.
  Return memory, GPR/FPR/HI/LO state, FP status, calls and ordered accesses
  agree. An independent semantic contract checks live resource changes,
  pointer capture, aliases, two stack phases and four rounding modes.
  Seven effective contract controls reject wrong speed, lifetime, direction,
  cached position/effect bytes, reloaded owner and wrong tail data.
- 4,096 real SDK32 native executions use direct and volatile typed calls
  at O0/O2/O3/LTO. Every complete **7,716,864-byte transcript** matches,
  including all 484 seeded public bytes, defined descriptor fields,
  arguments and FP flags. Actual typed effect payload, owner pointers and
  shared union vectors have checked 32-bit layouts. Strict aliasing, UBSan
  traps and LTO type checks remain enabled. Six wrong source variants
  finish normally and produce unequal transcripts; no trap counts as a
  successful negative control.
- The complete original 211-word `func_151094FC` connects original, raw and
  actual-padded children in 128 cases / 384 runs. There are 113 child
  dispatches and 84 scenarios without a child. All six weighted segments,
  all 210 live caller words and all 173 child words execute. Caller word25
  remains a dead duplicate. Saved GPRs/FPRs, loop reentry, owner capture,
  live vectors, coefficients, effect bytes and FP state are checked. Two
  effective connected ABI/descriptor controls are retained.
- The still-unrecovered `func_15109FB8` has a separately checked authentic
  13-word dispatch window, JALR 0x1510A27C / return 0x1510A284. In 64 cases /
  128 runs it supplies the same six-word interface to original and padded
  children and preserves live saved state. This is window evidence, not
  qualification of that complete 227-word producer.
- 80 access-cut pairs, 96 sparse-byte pairs (31 faults), and 15 invalid
  pointer/stack/unused-argument pairs (12 faults) agree in boundary memory,
  registers, FP state and access/call prefixes. All three unused arguments
  stay undereferenced. A shifted identity-byte store is rejected.
- 32 actual GNU links move 13 independent globals and three helpers through
  HI/LO carry and JAL placements. All 37 bindings and sites remain fixed.
  No fixed-address aliases or guard ledger edits are used.

The masked binary32 reference passes 80 known-bit checks. Its SSE backend
and these bounded providers do not establish R4300 hardware exceptions,
NaN-payload behavior or full retail-provider/gameplay acceptance. A second
window fixture initially lacked its explicit return sentinel; the corrected
owned fixture passes without altering target code. A stale receipt filename
was corrected before installation; the existing tools-check result is reused.

## Image, adoption and reproducibility

Actual Make reproduces the complete selected owner through one IDO compile,
generated padder and assembler. Frozen baseline and independent original
substitution links are checked. The zero-exclusion predictor accounts for
**793 changed bytes: 565 target code bytes and 228 metadata bytes**, including
19 symbol/string permutation positions. Only the target extent changes,
12 to 692 bytes, with no ELF growth. All 5,948 other named functions and all
189,088 protected data bytes across 720 owners remain fixed. Production
audits all 712 objects, observes one IDO invocation and preserves conversion
rows and the complete old guard manifest.

The production ELF SHA-256 is
`3436fd17d33ce63b3d0954257d538b0357220a6b876d9231ff3b03e70cc2b130`.
The 13-file packet is
`tools.experiments.game_sampled_sprite_emitter_15109c20_match` and
`tools.tests.test_game_sampled_sprite_emitter_15109c20`. All six fresh
qualification groups pass before and after installation in embedded and
independent overlay namespaces. `make tools-check` passes. The real dirty
sibling is read-only; conflicting dependencies use frozen overlay copies.
Replays require the preserved local baseline and licensed ROM and write to
a new owned child. The previous producer native receipt is retained as
unchanged evidence; it is not reported as a new producer native run.

Ignored receipts live in
`conker/build/game-next-function-15109c20-n259-private/`. Prior banks remain
immutable. The graph receives a scoped AST reconciliation retaining every
old ID and neighboring qualification; this is not full-corpus extraction.
Tools are committed before the consumer and its pin. Claude calls: zero.
No host edits, build, launch, Release change or remote push are included.

Next read-only lead: `func_15109FB8`, 227 words/frame 272, the other weighted
emitter producer in this owner. Its complete semantics and matching gates
remain open. Its previously checked dispatch window adds no matching credit.
