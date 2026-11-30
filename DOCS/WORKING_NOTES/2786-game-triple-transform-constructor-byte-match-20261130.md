# Triple-transform constructor byte match - 2026-11-30

`func_151669A0` in `conker/src/game/generated_193E50.c` now emits all
**108 retail words directly from C**, with the original **120-byte frame**,
**zero guards**, and no alignment, inserted or omitted words. This replaces
the three-word zero-return placeholder and supplies the observed six-word
void ABI already declared by an existing C caller. The canonical function name
is retained; meaningful locals describe the recovered operations.

Fresh production is **4,762/5,525 (86.19%) total**, **4,089/4,852 (84.27%)
Game**, Init492/492 and Debugger181/181. There is zero drift,763 different
C functions, and **one new C match**. **211 more** reach4,973/5,525 and90%.
The preceding accepted checkpoint is [Note 2785](2785-game-descriptor-resource-constructor-byte-match-20261130.md).

## Recovered behavior and interfaces

The complete routine is VA0x151669A0..0x15166B50, ROM0x193E50..0x194000,
432 bytes. Arguments are signed32 x/y/z, f32 scale in A3, a u8 selector
in the fifth home word, and a category word. It returns void; no pointer-return
meaning is inferred from the old unprototyped placeholder.

It allocates kind13, size0xE0, mode1. On success it stores countdown byte10
at0xD0, truncated coordinate halfwords at0xD2/0xD4/0xD6, and scale at0xD8.
An initial random word masked to127 selects the starting angle. Three64-byte
matrices begin at0x10. Unit scale uses the seven-argument transform helper;
other scales use the ten-argument helper with repeated scale components.
Each iteration advances by90 plus a new random word masked to63. The final
publisher receives the original full coordinate words. Allocation failure
does not construct matrices or publish an origin. Provider source confirms
the allocator, scaled/unit transform signatures and three-coordinate publisher.

The full aligned ROM census finds **three** direct JAL sites and no literal
entry words. The third caller was outside the prior two-site source screen.
Qualification executes the complete27-word script wrapper plus22-word and
14-word original setup/return windows in the larger callers:144 executions
across four streams. All six argument words, saved registers/FPRs, void-return
usage and caller reloads agree. Three wrong-input controls fail. The two large
enclosing routines are not claimed fully executed.

## Qualification and boundaries

- The actual O2/g3/mips2/o32 compiler profile, both padders and three-stage Make
  reproduce the full target. All four raw/padded neighbors and initialized
  pools remain unchanged. The complete existing guard CSV is byte-identical.
  Sixteen independent GNU links test four entry/helper code placements.
  This routine has six R_MIPS_26 relocations and no HI16/LO16 data relocations.
- 924 cases through four streams give3,696 guest executions;272 dispatched
  access-cut quads compare complete modeled low-word registers, FPRs, memory,
  traces and control state. Cases cover all256 selector bytes, all four integer
  conversion rounding modes, allocation outcomes, matrix-provider mutations,
  non-finite scale payload branches, incoming homes and an aliased resource.
  Aliased resource bytes are observed explicitly. Six instruction controls fail.
- 107 words execute. The duplicate MTC1 at0x15166AC0 has no incoming control-flow
  edge: the scaled arm branches over it and the unit-scale likely branch targets
  the next word. Both branch encodings are asserted; all108 emitted words still
  match. This is an exception-disabled bounded FP model, not hardware acceptance.
- Actual SDK32 C passes493 cases at each O0/O2/O3,1,479 executions. Width/layout
  assertions, exact provider arguments/order, full0xE0-byte resource and origin
  digests, no inlining, strict aliasing and UBSan traps are checked. Anonymous
  allocated storage supplies the native resource. Seven source controls fail.
  Native cases are finite and disjoint; guest-only aliases, incoming homes and
  non-finite cases remain separate. Matrix/RNG providers are bounded contracts,
  not full implementations or rendered/gameplay evidence.
- Independent original-ASM and candidate complete links agree. A separate
  predictor reconstructs every ELF byte:331 changed target instruction bytes,
  two function-size bytes, **333 total**, no growth/permutations/exclusions.
  The symbol extent changes12->432. All189,088 protected data bytes across720
  owners retain values and addresses. Four image controls reject drift.
- Both selected tools roots pass four fresh pre-install tests each, with eight
  equal reports and zero comparison exclusions. Installed checks use actual
  production object/ELF words, the live C body and original caller windows;
  unchanged qualification is explicitly reused through20 snapshots. Shared
  root `make tools-check` passes. The real dirty sibling is preserved.

## Production and continuation

Production compiles only `generated_193E50.c` and equals the predicted ELF.
Both progress conversion rows remain unchanged because this replaces a counted
C placeholder. Root README changes only Total/Game aggregate matching rows.
The previous committed bank is retained, and this target adds an explicit
fingerprinted source/assembly dependency extension. Tools are committed before
the consumer source/docs/pin; the committed bank is independently replayed.

Transient evidence is `conker/build/game-triple-transform-constructor-151669a0-n135-private`.
The focused suite is `tools.tests.test_game_triple_transform_constructor_151669a0_match`;
installed suite is `tools.tests.test_game_triple_transform_constructor_151669a0_installed`.
Use the pinned native packet preflight for the committed non-code phase.
Graphify refresh retains the previous IDs and covers this owner/helpers plus
documentation fingerprints; it is not a full-corpus extraction.

Codex is the sole writer and uses zero Claude calls. The old host sibling has
no matching symbol in its bounded donor_mtx.c check and no identified active
build there; host applicability remains unverified. No host edits, Release
build or launch occur. Preserve the private151895F4 renderer and other unfinished
candidates. Next screen `func_15166B50`. The wider90% matching goal remains active.
