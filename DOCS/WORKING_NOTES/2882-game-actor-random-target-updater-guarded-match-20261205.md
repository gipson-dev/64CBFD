# Actor random-target updater guarded match - func_1514BC08

`func_1514BC08` replaces a zero-return placeholder with the complete actor random-target updater. The recovered signature is `s32 func_1514BC08(u8 *actor, u8 *state)`; the original routine always returns one. This is one new guarded match: **4,857 / 5,525 (87.91%)** total and **4,184 / 4,852 (86.23%)** Game, with zero address drift and 668 remaining differences. Reaching 90% requires 4,973 matches, or **116 more**. The matching goal remains active.

## Recovered behavior and ABI

The 126-word routine occupies `0x1514BC08..0x1514BE00` (prepared ROM `0x1790B8..0x1792B0`) in `generated_176A00.c`. It decrements three floating timers using `D_800BE9A4`. A strictly negative timer draws a new period (4, 9 or 7 units) and a new target. The second target selects between two ranges with the integer RNG's low bit. Each random sample is drawn before the associated live base/range reads. Three coefficients smooth two actor fields and a state field; the final state value is truncated to the signed actor output at `+0x24`.

Both existing eight-word C wrappers, `func_1514BE00` and `func_1514BF7C`, pass `(actor, actor + 0x110)` and discard the C result. Their raw and padded bodies remain byte-identical; complete caller execution retains the leaf's physical `V0 = 1`. The early local declaration now names both pointer arguments. All 35 other functions in the complete owner retain their raw and padded bytes. A 518,220-instruction Game census found the two incoming calls and no external interior edge or aligned entry literal.

## C fidelity and guarded match

The selected C emits 126 words with the original 32-byte frame. **122 words match directly**; four exact expected-word guards swap only the inputs of commutative `MUL.S` instructions (indices 27, 64, 72 and 104). Every other word and all 20 relocation bindings are fixed. There are no inserted or omitted words. The existing 7,062,427-byte guard ledger prefix is byte-preserved.

A separate expression form happened to emit all 126 original words directly under IDO, but did not sequence the random callback before the live field reads in portable C. Its native O0 negative control fails when that callback changes the bounds. The adopted body uses explicit sample statements and the four operand guards to preserve that behavior across compilers. Raw finite-state comparisons pass; raw NaN payload choice is not a portable C guarantee. Exceptional-state literal parity is qualified between original and normalized streams.

## Fresh validation

- Both complete padders equal an independent original-target substitution, including object metadata, neighboring routines, allocated sections, relocation masks and diagnostics. Stale expected-word and binding controls fail in both padders.
- The guest suite executes 1,640 cases / 4,920 original, raw and normalized runs, plus 64 exceptional cases / 128 original-normalized runs. It covers all 126 words, four rounding modes, signed/exact-zero thresholds, live callback mutation, argument-home havoc, complete memory/register/access/call/FP state and signed output conversion.
- Native SDK32 checks execute 814 cases per profile, **3,256 runs** across O0, O2, O3 and LTO. Both actual C wrappers compile in a separate translation unit. All 676 public fixture bytes are compared under strict aliasing and trapping UBSan. Eight semantic controls, the unsequenced raw-direct form and an incompatible return declaration are rejected.
- The connected original RNG suite executes **384 cases / 1,152 runs**, reaching every word of the 18-word integer and 25-word float helpers. An independent 64-bit seed recurrence and binary32 scaling model agree; the helpers write only the seed. These retained assembly helpers receive no new matching credit.
- Both complete original wrappers execute **384 cases / 1,152 runs** with the new leaf connected. Literal access checks cover **303 cut pairs and 150 sparse-boundary pairs**, including guest-only actor/state and incoming-home overlaps.
- Sixteen actual GNU links exercise four relocation carry seams. Ten actual private Make stages include two complete-owner compiles; the baseline link reproduces the frozen ELF, and selected output equals the independent original substitution.
- The strict whole-image prediction accounts for **433 changed bytes**, including **55 metadata/extent bytes**, with zero exclusions. All 5,948 other named function bodies/addresses/extents and 189,088 protected data bytes across 720 owners remain fixed. Production uses one pinned compiler invocation and audits all 712 objects. Six deliberate whole-image corruptions are rejected.

The predicted and adopted ELF SHA-256 is `c8e9a4e6e2bc1c862f4ae5ea6d8008011cf81d6dbf46a4dacc8412e46192c142`. The complete padded owner SHA-256 is `ddcdb6d8329c1e84aff5b14c7d8b866d4d07ce3fd2c74a9502198f2c27c4d61e`.

## Reproduction and custody

Public qualification is packaged in `tools/experiments/game_actor_random_target_1514bc08_match.py`, its manifest and `tools/tests/test_game_actor_random_target_1514bc08.py` with focused support modules. It uses the immutable private input bank at `conker/build/game-actor-random-target-1514bc08-n234-private/baseline`; the manifest names and verifies the required local inputs. Each pre-install, installed and committed phase runs seven fresh tests in both the embedded tools namespace and an isolated overlay derived from frozen tools. Shared `make tools-check` also passes before adoption credit.

The current input bank contains 7,327 pinned inputs and 7,255 immutable copies. The separately dirty `64CBFD Tools` checkout is fingerprinted and preserved. Routine work uses zero Claude calls. The graph refresh reconciles this owner and ten task Python ASTs while retaining every prior node ID; it is a scoped update, not full-corpus extraction. Tools are committed before the consumer pin, with actual graph hook producers observed to termination and committed Git contents independently checked. The root README receives only its two aggregate count changes; detailed progress stays here and in short documentation indexes.

The sibling host-port directory has no usable source checkout, so no host changes, builds or launches are included. Frozen Release artifacts remain untouched. These are source, ABI, build and execution-model results; hardware FP traps, timing and visual gameplay acceptance are not claimed. Audit the next ordinary unmatched Game routine while preserving parked candidates and evidence banks.
