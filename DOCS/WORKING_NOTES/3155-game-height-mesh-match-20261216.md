# 3155. Height interpolation for mesh vertices

On 2026-12-16, `func_15182C5C` replaced the zero-return placeholder in [generated_1AFC80.c](../../conker/src/game/generated_1AFC80.c). All 191 words match directly from C. The production ELF now matches **5,119 / 5,527 (92.62%)** overall and **4,446 / 4,854 (91.59%)** in Game. All 408 remaining differences are in Game. There is no address drift. Another **132** matches reach 5,251, the first count at or above 95%.

## Identifying the callback

The aligned instruction scan found no direct call or jump to this address. The pointer at ROM `0x22DA08` maps to `0x80088F48`, preset 58 in the table at `D_80088C90`. Case 10 in `func_1509E900` copies the callback into the record at offset `0x38`. Both indirect calls in `func_15113E54` pass the record as the first argument. The recovered interface is `void func_15182C5C(HeightMesh15182C5C *mesh)`.

The routine selects the destination buffer before building the rotation matrix. The channel selects adjacent signed halfwords in a 24-byte table entry. One supplies the Y rotation in degrees and the other indexes a 160-byte record whose vertex count is at offset `0x16`.

Each source Z coordinate selects a fractional sample through `func_15182F58`. At the end of the curve both reads must use index 39. The routine truncates the interpolated height before shifting it right four bits, which matters for negative offsets. It adds the offset to Y, transforms the vertex, then adds the mesh position and truncates each component. The destination's remaining vertex fields stay intact.

## Verification

- IDO emitted the retail 232-byte frame with 19 relocation sites. No word guards or compiler changes were needed. All three neighbors in the 2,752-byte slice stayed fixed. `func_15182F58` remains exact. `func_151827D0` and `func_15182FDC` remain placeholders.
- The raw object, padded object and assembly reference agreed across 15 GNU links at five placements. Each version passed 48 dispatch cases and eight buffer-switch cases. The guest runs used the original rotation, sampling and transformation instructions with simulated sine and cosine.
- All 77 instruction mutations were detected. Reading index 40 can leave the output unchanged when its weight is zero, so the tests check the read addresses too. Native tests passed 24 cases at each of `-O0` and `-O2`. Both the isolated and installed suites passed 348 tests. Shared checks fingerprinted 11,421 prior files.
- Both builds agreed with the independent reference link and full image prediction. Of 729 changed bytes, 594 were code and 135 were metadata. Eight symbol entries moved. The other 1,454 objects, 5,947 named functions and 189,088 protected data bytes stayed fixed.
- The sampled PC-port scene still has an empty definition. Its active build provenance remains unverified. No port, Release or save files changed. Gameplay was not tested.

The production ELF SHA-256 is `f125dad8e3ceb02969c9ea93554a38064011152c7bbaad80b3b760b2013ca970`. The private archive SHA-256 is `4b1105d34e7cf8a404b6017ef2bfec90f6fc02ef3e2c0ca9685650ede22fe0e9`.

## Next

Check the ten-point arc and straight-line fallback in `func_151B3FDC`. Its 178-word slot is still unmatched. The pointer at ROM `0x2345C0` is a starting point for tracing its indirect caller.
