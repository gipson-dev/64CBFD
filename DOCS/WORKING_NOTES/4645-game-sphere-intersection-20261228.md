# Game sphere intersection - 2026-12-28

[intersectRaySphere](../../conker/src/game_16EE20.c#L1497) (func_151452C4) emits 92 of 126 words directly. The projection adds the X and Y products before combining them with Z. Reordering the operands within these sums and using the named fields of the copied direction for both intersections recovers the retail floating-point register choices. The origin and direction remain copied before any output writes because the caller may alias inputs and outputs.

## Remaining differences

The function falls from 53 to 34 guards. Twenty original offsets were removed and one new guard at +0x78 preserves the X multiply operand order. The other 33 differences come from a single address calculation. IDO computes SP+0x28 at +0x114. Retail computes it at +0x198 after the output stores. The verifier checks that moving this instruction and exchanging the X multiply operands accounts for every word. The helper call relocation and 112-byte frame are unchanged.

## Verification

Run [verify-sphere-intersection.py](../../scripts/verify-sphere-intersection.py) from the repository root in WSL after building the US image. This replay uses the current body and guard ledger. The historical Note 1086 qualification still describes the earlier 53-row version.

- The guest replay passed 3,724 cases covering external aliases, stack outputs and varied finite geometry. It reached all 126 routine words and all 13 dot-product words. The original wrapper at 0x151451F0 passed 1,404 connected comparisons.
- The 32-bit native harness passed 6,318 finite cases each at -O0, -O2 and -O3 with strict aliasing disabled. It rejected three deliberate changes to the first root, second distance and tangent case. The tests do not establish hardware NaN payload behavior.
- The private owner comparison preserved the other 83 function bodies and bindings. The production math pool check ran. All 1,475 objects, ELF with 20,292 symbols, map, binary and progress CSV remained identical. The existing pointer warning at the func_15144B34 assignment and duplicate Make recipes remain.
- The linked count remains 5,919 of 5,919 with zero drift. The assembly audit retained 132 entries. Independent reproduction matched all 67,108,864 bytes of the US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The ledger now contains 82,560 rows across 963 guarded functions (907 Game, 55 Init, one Debugger). This partial reduction adds no compiler-only function credit.
