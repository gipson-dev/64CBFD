# Actor trail interpolation (2027-01-02)

The compiler now emits all 213 words of `updateActorTrailPoints` (`func_151B65D4`) in the original 184-byte frame. The previous version emitted 210 words and used three insertions. Reordering the point and step locals, separating the emission threshold check and deriving the texture step from the saved coordinate reduces the ledger from 65 rows to 16. This routine remains guarded.

## Remaining differences

Run `python3 -B scripts/verify-trail-interpolation.py` from the repository root after building the US image. The verifier uses the current Make command, checks all guard inputs, outputs and relocations, and compares the bound object with the linked ELF and retail image.

The remaining window covers zero-based words 71 through 86. IDO forms the point address at word 86 instead of 71. After aligning that instruction for comparison, the accumulator load, comparison and spill use f12 instead of f2. The branch displacement differs by one word because its PC moves. Both versions spill at sp+88 and branch to the same destination. Future work should preserve the three recovered instructions while investigating the address computation and accumulator lifetime.

## Evidence

- The new raw body and relocations matched the screened candidate. All 16 other raw functions and the literal pool remained identical. The fitted object matched its prior hash.
- Compared the raw and retail routines on 456 guest cases with the existing reference model, including memory, access traces, calls, FP operations and FCSR. Execution reached 212 words. Static comparison covers all 213.
- The SDK32 harness passed 2,048 cases each at O0, O2, O3 and LTO. All eight negative controls were rejected.
- Private ELF, binary and path-normalized map matched. Production Make preserved all 1,502 object hashes and the ELF, map, binary and progress CSV. All 5,919 linked routines and the US ROM match. The existing IDO warning 712 in a neighboring function was present in both builds.
