# Resource volume bounds · 2026-12-16

All six retail slots in [game_44C40.c](../../conker/src/game_44C40.c) now match the US ROM across the full 3,136-byte range `0x44C40..0x45880` (end exclusive). The last placeholder, `func_15017FA4`, differed in 248 of 267 words. IDO now emits all 265 instructions directly from C. The two trailing alignment words are zero. No word patches or compiler changes were needed.

## Recovered behavior

The [overlap builder](3118-game-resource-overlap-masks-match-20261216.md) passes a 52-byte record and a 40-byte bounds entry at `0x15017BA0`. The low two bits at record offset `0x15` select the transform.

| Bits | Transform |
| --- | --- |
| 0 | Use the first radius on both horizontal axes and half the height on Y. Apply the unit Y translation before scaling, then rotate. |
| 1 | Use the first radius on all three axes without translation or rotation. |
| 2 | Use independent X and Z radii and half the height on Y, with the same translation and rotation as shape 0. |
| 3 | Leave all local extents at zero. Both endpoints on each axis equal the record origin. |

For shapes 0 through 2 the function transforms all eight signed unit corners. The extrema start at zero. The comparisons use floats, with truncation toward zero on each update. Each signed 16-bit output at offsets `0x1A..0x24` includes the corresponding origin coordinate.

## Calling convention

The shared header declares integer scale arguments. A local declaration gives IDO the float expressions required at these call sites. The matrix pointer occupies `a0`, and the o32 code passes the float representations in `a1` through `a3`. [Scale](../../conker/src/game_D5160.c) and [translation](../../conker/src/game_D5250.c) store those raw words. The test checks the actual register bits, including half heights, before executing both retail helpers. Explicit union conversions produced 292 instructions in a private trial.

The differing C declarations across translation units remain an integration issue for a portable host build. The result here is specific to the target ABI. The shared header and the helper implementations are unchanged.

## Evidence

- The 272-byte frame, 12 relocations, five other functions and two alignment words verified. Independent C and assembly links agreed at five placements. The production ELF, reference link and independent prediction agree without exclusions. Of 770 changed bytes, 768 belong to the routine and 2 encode its new symbol size.
- Each of 80 cases ran against the original instructions and native 32-bit C at both `-O0` and `-O2`. The interpreter executed the retail translation, scale, multiplication and point-transform routines. The rotation helper returned controlled matrices, including signed fractional terms. The fixture checked its arguments and call order. It did not test the trigonometry inside that helper.
- Execution reached 262 of 265 instructions. At zero-based indices 23, 208 and 227, retail contains copies of instructions in branch-likely delay slots. The taken edges land just beyond those copies. Unconditional branches skip them on the alternate paths. Tests check the branch targets, copied words and complete binary. All 20 deliberate source mutations and seven image mutations were rejected.
- The isolated and installed suites each passed 204 tests. The two earlier record fixtures now use the expanded input layout and the overlap fixture uses the recovered bounds signature. Both tool checks passed. Verified 11,387 unchanged helper and fixture fingerprints. All 1,454 unrelated objects and 189,088 protected bytes remained identical.

Production ELF SHA-256 is `dfed4c12a9e2107cda4e82412986604fceff03910cdb0376cf8866ffd41223db`. The pre-install archive SHA-256 is `acefa13e179b1370327fc8bce776e11f582ca4544e468c7d8d3f6227ad90ec35`.

## Next step

Total **5,083 / 5,527 (91.97%)**, Game **4,410 / 4,854 (90.85%)**, zero address drift and 444 still different. **168 more** matches reach 95%. The five sampled host symbols were empty in the inspected output. No host files, Release builds or saves changed. Gameplay and hardware behavior remain unverified.

The adjacent `func_150183D0` slot contains interior jumps and shares a stack frame with a handwritten helper. Preserve the boundaries documented in Note 2970. The next ordinary C candidate is `func_150938BC` in `game_BC510.c`. At `0x1508FE20` the retail caller passes its cursor in `a0` and replaces it with `v0`. The caller is still a placeholder.
