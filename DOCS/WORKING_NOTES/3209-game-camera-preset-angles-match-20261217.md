# 3209 - Camera preset angles

`func_151287E0` reads a five-float preset and the actor's horizontal speed to compute two camera offsets. The two angle folds differ. The first reflects values above 180 degrees and the second repeatedly subtracts 360. Speed is capped at 30. Reset and equal tilt coefficients suppress the speed term.

Three callers supply null output pointers. `func_15128030` supplies two float destinations at offsets 0x34 and 0x38. When supplied, each pointer receives its result directly. Otherwise the routine either snaps the camera on reset or calls `func_150495B0`. The neutral path always smooths both channels toward zero. Its early return bypasses the normal restoration of the preset saved before the 0x40 flag check.

## Verification

- The 80-byte frame and all 307 executable words come directly from C. One alignment word completes the 308-word slot. There are no word guards. Five independent link layouts verified all 21 relocation sites, including the six high and low pairs that reference the angle scales.
- The US Make rule checks the compiler's four pairs of 1/90 and 1/2700 before binding the pool to `D_800A35B0`. IDO does not reference the second pair. Tests reject changes to pool contents and reference offsets.
- The MIPS interpreter compared retail, compiled, padded and linked code across 2,560 cases. The first 2,048 entered through four retail call sites. Another 512 varied the two optional pointers independently. The cases reached 300 of 307 executable words. The native 32-bit replay passed at -O0, -O2 and -O3, and six deliberate mutations were detected. The smoothing helper was simulated and its arguments checked. Gameplay was not tested.
- Private and production Make matched the predicted ELF. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed unchanged.
- Production ELF SHA-256 is `f96f9dcdf6369f79a383c67751a2910199a7a0d5072c653109c1c3f36133633b`. Private archive `angles-qualified.zip` has SHA-256 `fb622c325fe28ffacc8ac7c398d30bbc68cd5502a8a2fa1e3b919a603adf3252`.

## Handoff

The recount gives 5,173 / 5,527 overall (93.60%) and 4,500 / 4,854 Game (92.71%). Init and Debugger remain exact with zero address drift. Another 78 matches reach 5,251.

`func_15128CB0` is the next camera caller to inspect. Its 772-word slot includes the call at 0x15129358. The other two unmatched callers are `func_15128030` and `func_1512E8E0`.
