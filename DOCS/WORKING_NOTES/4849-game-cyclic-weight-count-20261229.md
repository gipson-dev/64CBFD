# Game cyclic weight count

[buildCyclicWeightProfiles](../../conker/src/game/generated_B3020.c#L2822) (func_1508BC20) converts the signed count to a floating-point scale once before the row loop. The divisor is dead after computing the step, so the scratch-clear and weight loops reuse its local as their index.

## Compiler result

In the normal IDO profile the floating-point scale now spills to sp+0x48 and reloads from the same address at words 42 and 55. This recovers the private stack location left open in [Note 4844](4844-game-cyclic-weights-20261229.md). The frame remains 136 bytes and all six bindings are unchanged.

The compiler emits 187 of 189 words directly. The two remaining rows exchange word 43 with word 46. IDO reloads the step from sp+0x6C first. Retail sets up the scratch cursor at sp+0x50 first. The two instructions have independent destinations. The verifier checks the exact exchange, both stack offsets, the full raw digest and the linked retail slot.

## Verification

Run `python3 -B scripts/verify-cyclic-weights.py` under WSL. The verifier now compares final registers, private memory and access traces between compiler and fitted output alongside the independent public results. Both streams passed 200 guest cases, 30 connected RNG cases and 12 caller windows. The caller check covers the call at 0x15089C74 through the next mode read.

The RNG endpoint 1.0 can select scratch index 16 at count 16. Guest tests cover that path with two initial stack patterns. Native tests exclude out-of-bounds inputs. The 32-bit native harness passed 88 cases each under O0, O2, O3 and O2 with UBSan. It rejected all three mutations. No gameplay or hardware test was performed.

Private fitting reproduced the full 73-function object and ELF. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match without drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
