# 3034. Randomized point effects

2026-12-14 · Game · `func_15150F90` · [generated_17CAF0.c](../../conker/src/game/generated_17CAF0.c)

## What the emitter does

The old zero-return stub skipped every effect. The recovered void function occupies US ROM `[0x17E440, 0x17E6AC)` at `[0x15150F90, 0x151511FC)`. It samples the count once, including the upper endpoint of the range. A count of zero consumes just that draw. Each iteration chooses three rotations in degrees, draws two angles and a speed for `func_15143794`, then samples the X and Z acceleration with zero vertical acceleration. It passes the position, rotation, scale, velocity, acceleration, values, kind, duration and caller settings to `func_1518A3C0`. The factory result is unused.

| Descriptor offset | Field |
| --- | --- |
| `0x00–0x07` | Two 32-bit count fields |
| `0x08–0x13` | Position |
| `0x14–0x1B` | Scale base and range |
| `0x1C–0x23` | Two signed halfword angle pairs |
| `0x24–0x2F` | Speed base, speed range and horizontal spread |
| `0x30–0x3B` | Randomized value base, range and a fixed value |
| `0x3C–0x43` | Kind, padding, two signed duration halfwords and trailing padding |

The two direct US calls come from `func_15146A98` at ROM `0x174050` and `func_151BF0C8` at ROM `0x1EC64C`. Their last three arguments are respectively `(0, 255, 1)` and `(1, 255, 1)`. Both callers and the 13-argument factory match the original instructions independently. The recovered declaration accounts for the factory's low signed halfword of duration. The callers keep their existing local descriptor types. These checks establish compatible layouts for the tested builds. They do not establish portable aliasing across all translation units.

## Why the random draws are sequenced

The integer and floating-point routines share the seed at `0x800885B0`. C leaves argument evaluation order unspecified. An initial candidate matched all 155 instructions under IDO but changed the order in native tests. Using explicit temporaries everywhere grew the IDO frame from 200 to 208 bytes. All 84 tested vector declaration layouts retained the larger frame.

The accepted source keeps one loop. The original IDO configuration expands two local macros into argument expressions whose emitted order matches the original. Other compilers use explicit draws before each call. The macros are undefined at the end of the function. For one effect the expected events are `IFFFIIFDFFFFIP`, where I and F are integer and floating draws, D computes the direction and P invokes the factory. The rejected native order was `IFFFFIIDFFIFFP`.

## Verification

- All 155 instructions match directly with a 200-byte frame and 14 original call relocations. Both padding paths agree. There are no alignment words or new guards. All 40 neighboring functions, including eight assembly providers, and all 486 existing owner guards stayed fixed. The Makefile and patch table were unchanged. Fifteen independent GNU links covered five provider layouts. Fourteen incorrect call bindings were rejected.
- The MIPS harness ran 262 cases across original, compiler and padded code for 786 executions, including 84 caller cases and 112 cases using both original random routines. It reached all 155 instructions and checked 254 memory access stopping points across all three forms. The direction and factory calls were modeled. Eight software break cases and two bounded negative-count prefixes describe guest behavior only. Invalid divisors and runaway counts are outside the native tests.
- The 32-bit SDK harness ran 63 vectors at three optimization settings, including 21 caller vectors. All 189 runs passed and all 18 deliberately broken variants failed. Both tools environments passed seven tests each. Post-install checks verified the installed image and input fingerprints against these runs.
- The private Make build, independent substitution link, complete prediction and ordinary production build agreed. One source file recompiled. The other 1,454 objects, 5,947 other named functions and 189,088 protected bytes across 720 owners stayed fixed. Of 471 changed ELF bytes, 469 were code and 2 were symbol-size metadata. There was no image growth, symbol permutation or excluded range. The follow-up Make plan needed no compiler calls.

The sampled PC scene source still has an empty stub. Its use by the active host build was not established. The host checkout, Release and saves were untouched. Gameplay and hardware behavior remain unverified.

## Checkpoint

Production ELF SHA-256 `7760da3fd07c78cee78a802bfb9aef03e3d6823f17a404a1777f66cddc0cc0a1`

Private pre-install archive SHA-256 `6e5fa4996c695b6a9571d08883d6ae0881244c70ca265700ca4c7ec0059009de`

The production recount is **4,994 / 5,527 (90.36%)** total and **4,321 / 4,854 (89.02%)** Game. Init and Debugger remain exact, with zero address drift overall. Of 533 remaining differences, **257** more matches reach 5,251 and the 95% goal. Recheck the preceding stub `func_15150D1C` against this build next. Its 157-word slot has 147 differing words. It receives no credit here.
