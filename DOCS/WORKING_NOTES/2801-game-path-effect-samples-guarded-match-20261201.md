# Note 2801: Path effect samples guarded match

Accepted 2026-12-01. func_1519CDB0 in
conker/src/game/generated_1C2C60.c now matches its complete **112-word slot**:
**110 body words plus two zero alignment words**, with the retail **120-byte
frame**. The stock C compiler emits the complete 110-word routine. **107 words
and bindings emit directly; three expected-word guards restore independent
load/move scheduling**. No instructions are inserted or omitted.

Production: **4,776/5,525 (86.44%) total**, Game **4,103/4,852 (84.56%)**,
Init 492/492 and Debugger 181/181; zero address drift, 749 different.
**197 more** reach 4,973/5,525, the 90% threshold. Converted-function coverage
remains 5,525/6,038. The wider matching goal stays active.

## Recovered source and interfaces

The original is preserved in conker/asm/1C2C60.s. The function occupies
VA 1519CDB0..1519CF70 and prepared offsets 1CA260..1CA420.
Its actor argument is a pointer and its return is void. The three existing
wrappers, func_1519C948, func_1519C970 and func_1519C998, likewise receive a
pointer; their complete 10/10/11-word bodies remain unchanged. They pass
spacing factors 0.25, 0.5 and 0.2, with effects 28 or 29, and ignore the return.

The body captures the context at actor+98, record base at +94 and previous
point at +10 before testing the signed +2C count. For counts at least two, it
captures context+14C times the supplied spacing factor, initializes walked and
next-sample distances from one named zero, and walks the ring in reverse.
The signed +2E cursor decrements before each visit; negative values wrap using
the unsigned +25 count. Each record is 0x28 bytes and supplies its length at +1C.

When next-sample distance is no greater than accumulated length, the original
fraction interpolates each coordinate between the current record and previous
point. At most one effect is submitted per visited segment. The owning actor
pointer is reloaded from the context, its signed table index uses the original
0x32C stride relative to D_800CC2D0, and its ID is read as u16 at +76.
The eight-argument func_1505D1C4 call receives three float coordinates, effect,
owner index, owner ID and two zeros. Its s32 result is ignored. After a call,
the captured spacing advances next-sample distance. The stop byte at actor+2D
is reloaded after callbacks; it is not cached across public effects.

Pointer typing removes an extra saved actor alias. A real shared zero recovers
the retail F0/F24/F26 initialization. Explicit coordinate expressions preserve
the original ordered floating operations. There are no dummy arguments, padding
locals, arbitrary volatile declarations or handwritten words in C. Compiler
options, headers and Makefile remain unchanged.

## Three scheduling guards

Raw instruction 48 loads the signed stop byte in the taken branch-likely delay
slot, while retail moves the current record into the previous-point register.
On that skip path, raw instruction 90 performs the move while retail performs
the load. On the sample path, raw 89/90 load then move; retail moves then loads.
The load reads S2+2D into T1; the move reads S0 and writes V1.

A symbolic all-state local commutation proof compares both path sequences:
48/90 for the taken skip path and 89/90 after a sample. The complete symbolic
GPR/FPR states and ordered memory reads agree. The two instructions have
independent operands and neither writes memory. The other 107 words, all three
bindings, arithmetic, calls, frame and branch destinations are identical.
The proof therefore applies independently of loop count and FP payload values.
Four instruction/binding controls fail, including a wrong HI symbol with the
same current high literal. This is ordinary valid-memory equivalence; it does
not claim fault-prefix, MMIO or hidden-observer behavior.

## Owner, execution and image checks

- All **68 raw and padded neighbors** retain their bodies and bindings.
  Both complete-owner padders equal an independent original-target assembly
  substitution every byte. Both reject a stale expected guard word.
- The owner's strict ring-proximity pool guard is requalified for this target's
  new 440-byte body and three bindings. Every other function entry, existing
  binding, the 2500.0f literal and its alignment stay unchanged. The binding
  helper algorithm is unchanged; its manifest advances only the measured owner.
- **3,088 selected guest executions** cover 1,544 cases against original ISA.
  All 1,536 active trace cases preserve public access order. Signed count,
  ring wrap/termination, factor and callback mutations are exercised; three
  altered-instruction controls fail.
- **1,536 connected executions** run all three complete original wrappers and
  the real byte-exact 61-word effect helper. Its nested reset/initializer APIs
  are bounded providers. All eight effect arguments, published slot fields and
  restored current-object byte are independently checked. Raw and guarded
  complete final machine states equal original.
- **4,632 SDK32 native executions** run actual selected C at O0/O2/O3 with
  strict aliasing, no inline, UBSan traps and layout assertions. All 160 actor
  bytes, 384 context bytes, 320 record bytes, 26 owner records and call order/
  arguments are compared with expectations rechecked on original ISA. All
  seven final source controls fail. An ineffective signed-ID control was
  replaced because the typed u16 call correctly converts it back. A corrupted
  stop-field loop was bounded during harness diagnosis; the final relation
  control rejects promptly. Core dumps and runaway test children are disabled.
- The actual **five-stage Make recipe** predicts every raw object byte,
  including 39 typed debug source/header timestamp records. All 69 functions
  and bindings and both padded owners agree. **16 GNU links** in four
  placements qualify three relocation sites, including two HI/LO entries.
- Independent original-ASM and actual-C links predict every ELF byte:
  **331 changed bytes = 329 target-code bytes + two symbol-size bytes**.
  The only definition-size change is 24->440. There is no image growth,
  symbol/string permutation or comparison exclusion. All other definitions,
  addresses and loaded bytes remain unchanged, including 189088 GameData bytes
  and 720 owners. Actual production compiles only this owner and equals the
  entire prediction.

Production ELF SHA256: e6bd3dbad59e10b4002907b79c6620e89765b5ace74ce8bfa9d77679e65cf8ae.
Selected source SHA256: 39fb3488a1e5a82767a1af1d25bae036f8b6641fdc6a9025da9685b27ad5c7c7.
Padded owner SHA256: b6f13d7d8df953a6cf265ff25d954e183ab4263521203cdcf51f2e84e2aeb66e.

## Package and continuation

The ignored bank is conker/build/game-path-effect-samples-1519cdb0-n151-private/.
It freezes 5326 live inputs, 4905 copies and an independent verified graph
archive. Sixty qualified artifacts have separate independent copies and hashes.
Thirteen task files use prefix game_path_effect_samples_1519cdb0.

Both tools roots pass two fresh pre-install tests each, with eight equal reports,
identical imported code/data closure and zero exclusions. An output-path wrapper
error was fixed without weakening debug-byte checks. The data audit also caught
and corrected the tools-manifest proposal's primary-root path; the final twin
resolves it in its selected root. Shared tools-check passes. Tools, including
the requalified pool manifest, are committed before consumer source installation.
Both roots then pass two installed tests each, including actual production
slot/source execution and six equal reports. Strict image reuse is identified.

One packet-only Claude advisory completed with no enabled tools or Git changes.
Its textual plan invocation was not executed; its inline-source hypothesis
missed the frame/length and adds no match evidence. Codex owns all changes,
proof and validation. Prior banks, the real dirty tools sibling and unresolved
private candidates are preserved. The host archive contains this function and
was inspected read-only; its root has no Git/CMake project. Host transfer and
gameplay remain unqualified, with no host edit/build/launch and Release frozen.

Graphify receives a scoped refresh retaining every old ID, all 69 current C
definitions and the three wrapper signature repairs, with no additional wrapper
credit. Consumer commit, actual hook completion, an immutable committed bank,
fresh installed replays and six drift controls close the checkpoint.
Root README receives aggregate rows only. Continue the unmatched Game queue.
