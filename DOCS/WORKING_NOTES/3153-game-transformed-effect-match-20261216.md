# 3153. Transformed effect

On 2026-12-16, `func_150DAE70` replaced the last zero-return placeholder in `conker/src/game/generated_108320.c`. All six functions now match across the 2,928-byte slice. The production recount reached **5,117 / 5,527 (92.58%)** overall and **4,444 / 4,854 (91.55%)** in Game. All 410 remaining differences are in Game. Address drift is zero. Another **134** matches reach 5,251, the first whole-function count at or above 95%.

## Caller and behavior

The sole original direct call at `0x15029610` is in case `0x31` of `func_150265CC`. It passes the actor, index zero, a channel byte and zero context. The current caller is still a placeholder. The guest tests execute the original nine-word call window separately. Only index zero has caller evidence.

After checking the actor and its matrix array, the constructor selects matrix 15 for index zero. It transforms two points using `func_15143134`, scales their difference by the velocity factor and checks the squared horizontal length against `D_800A0BE0`. A short horizontal vector produces no effect. Otherwise the descriptor receives the first point, unit scale and normalized direction in Z, Y, X order with Y set to zero. The code passes a 44-byte payload size to `func_1513D524` and initializes velocity, scale, stretch rates, damping and fade step only when allocation succeeds.

## Verification

- All 169 instructions and 27 relocation sites match directly with a 200-byte stack frame. No new word patches or build changes were needed. The existing literal pool check for `func_150DB114` also rejected an altered constant.
- The raw compiler output, bound object, padded object and assembly reference agreed at five placements across 20 GNU links. All five neighbors and their existing guard entries stayed unchanged.
- Each version passed 72 direct cases, 72 original caller-window cases and 32 additional cases running the original point transform, matrix multiplication and fixed-point conversion where applicable. All guest paths that created an effect used the original factory wrapper and a simulated allocator. The first two sets used simulated endpoints. The tests checked reserved descriptor bytes and detected all 53 instruction mutations.
- Native C passed 48 cases each at `-O0` and `-O2` with simulated helpers and a 3-4-5 triangle. Both isolated and installed suites passed 342 tests. The tools comparison fingerprinted 11,419 prior files.
- Both builds matched the independent reference and complete predicted ELF. Of 859 changed bytes, 546 were code and 313 were metadata. The linker reordered 21 symbol entries. The only function size change was this constructor. The other 1,454 objects, 5,947 named functions and all 189,088 protected data bytes stayed fixed.
- The sampled PC-port scene contains an empty definition. Its use in the active port build remains unverified. No gameplay test was run. The port, Release files and saves were untouched.

The production ELF SHA-256 is `238d0ebff6e578a510fa3116bdd9da36d3b83c17a5e336dda26bb18ff8f30130`. The private archive SHA-256 is `897e87226d1388c9bb5e173f4f00715f8dbcc614a699b39c02d9e8ce447ed243`.

## Next

Check the position, signed and unsigned random offsets and effect packet in `func_15174690`. Four of its five direct callers are already byte-exact.
