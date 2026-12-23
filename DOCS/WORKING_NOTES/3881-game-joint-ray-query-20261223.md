# Joint ray query - 2026-12-23

The inventory flags func_150FB4C0 as handwritten. Its individual floating-point saves, uncached display-list alias and paired 64-bit writes confirm the existing decision in Note 3389. It remains in assembly.

func_1508114C is the last assembly include in generated_AE1D0.c. Its sole direct caller func_15081690 passes eleven arguments at 0x15081A38 and branches on a nonpositive result. Missing matrices or an unknown actor type return -1. A missed actor bound or no selected joint returns 0. A hit returns 1 and writes two points, an optional center, distance, index, joint, priority and three local coordinates.

The first hit establishes priority. Replacement requires a strictly shorter distance and at least equal priority. Retail writes the final first-intersection scratch value to the distance output, even when the selected points belong to an earlier test. The ray helper can write that scratch value before rejecting a point behind the origin.

## Verification

IDO emitted 266 words with a 224-byte frame and all 12 relocations in place. The 90 new guards preserve register allocation, scheduling, operand order and branch delay slots. No instructions were inserted or omitted. All 180 stale word and relocation checks rejected their changed inputs. The ledger now has 94,056 rows.

Retail, relocated compiler output and padded MIPS each passed 1,024 synthetic cases through the caller setup or its optional-center variant using the actual game helpers. Another 207 cases per version used all 23 retail actor mappings, identity matrices and controlled rays. All output buffers matched, including 138 hits per version. The highest joint index in the mapped records was 27.

Native 32-bit tests with undefined behavior traps passed 2,048 cases each at -O0 and -O2 and rejected mutations to the priority comparison and final distance. GCC at -O2 warned that selected might be uninitialized. The fixture kept that diagnostic visible and nonfatal. The caller provides a distinct distance output at sp+0x114. After lookup the function sets it to -1 and only changes it in the block that assigns selected. The no-hit check returns before the index read. Gameplay remains untested.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,825 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 226 remaining assembly functions occupy 189,196 bytes with 87 frames for further review.
