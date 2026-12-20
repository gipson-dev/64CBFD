# Actor dimension doubling - 2026-12-20

Tools `3a08ad8d` removes the volatile base-radius reload from the camera and state override in the experimental `func_1507C3E0`. Both radii enter this block at 60. Computing the base as radius + radius and incrementing the expanded radius by 60.0f gives IDO two separate additions with the same input register. The base result now goes directly to sp+0x98 at word 157.

The layout test checks both retail and draft for the same base addition at words 148, 151 and 155, a distinct destination at 156 and the corresponding store at 157. The retail destinations are f8 and f20. The draft uses f4 and f2. The direct count remains 126/317 with all 122 table entries matching. The register saves and output block still need work.

The IDO layout and guest output tests passed, including caller checks. Native 32-bit GCC at -O0 and -O2 matched all 49,152 output bytes and all four negative controls diverged. No production source or totals changed.
