# 3096. Channel vertex sort `func_1517B89C`

2026-12-15 · N458 · Game · `conker/src/game/generated_1A89B0.c`

All **196 instructions** match directly from C. The 784-byte slot starts at `0x1517B89C` (US ROM `0x1A8D4C`). The previous zero-return placeholder differed in all 196 words. The build uses the existing IDO 5.3 profile and adds no word patches.

## Sort and caller contract

The routine takes signed inclusive bounds and returns immediately for an empty or one-element range. It reads the last vertex's signed X coordinate when `D_8008CEB4` is zero, or Z otherwise. The pivot value is reloaded on each partition pass. This matters because the first exchange can change the final record. Each exchange moves all 14 bytes, including the channel metadata.

The two recursive calls at `0x1517BB80` and `0x1517BB90` skip the partition index. Using a signed 32-bit pivot and a locally scoped record for each swap recovered the 104-byte frame and both temporary addresses.

- `func_1500BEC0` clears the axis and passes zero and the emitted count minus one at `0x1500C108`. Its declaration in `game_36680.c` and the dispatcher test double now return `void`. The compiled caller remains identical.
- The retail `func_1517BBAC` changes the axis and calls the same range interface at `0x1517BD20` only when the axis changes. The caller still has a placeholder in the current build. Its call window was exercised from the original image. Neither caller uses a result.

## Evidence

- Started from consumer `2a954503` and tools `a51bb625`. Rechecked 15,597 live inputs and 15,556 frozen copies. The candidate's compact and padded instructions match after binding all six relocations. The other 13 functions in the unit and their pools were unchanged. Fifteen GNU links across five placements checked both globals and both self calls.
- Private and production Make each ran two IDO commands. The resulting ELF matches the independent prediction with no excluded bytes. Of 612 changed bytes, 610 are instructions and 2 encode the symbol size. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed fixed. Compiler diagnostics for the caller were unchanged after normalizing the private output paths.
- The guest executes the original instructions, including unaligned big-endian record transfers, delay slots and recursion. The native 32-bit fixture compares complete output records across 183 cases, including equal keys, signed extremes, interior ranges and every permutation of four distinct values. Three truncated inputs check the writes completed before a missing-byte fault in the guest.
- Each environment passed 110 focused tests and caught 12 deliberate mutations. The second environment used an isolated copy to preserve the dirty standalone tools checkout. Rechecked 11,364 unchanged helper and fixture fingerprints. Earlier broad results were reused. No Claude review was needed for this direct match.
- The scoped Graphify refresh covers both edited C files and both test files. The sampled host source has stubs for all three routines. Its active build provenance remains unknown. No host build, Release files or saves changed. Runtime graphics and hardware behavior remain unverified.

## Recount and handoff

**5,058 / 5,527 (91.51%)** total, **4,385 / 4,854 (90.34%)** Game. Init remains 492/492 and Debugger 181/181. Zero drift, 469 still different and **193** additional matches to reach 95%.

Next inspect `func_151E24F0` in `generated_20AE20.c`. All 209 words differ. Its three retail callers are `func_151E1744`, `func_151E2834` and the byte-exact assembly routine `func_151EC648`. This screen has no matching credit.

Production ELF SHA-256 `c409c856e168980069e2d3fbd52e3e38bc888b0340f8f7410d451cab5f6a7991`

Private verification archive SHA-256 `e5b83b0c991afbe0879807e66e4692470fe5c65f715aefe2e861a01235cf3253`
