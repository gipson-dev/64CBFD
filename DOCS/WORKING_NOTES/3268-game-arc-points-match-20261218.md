# 3268 - Ten-point arc update

## Callback and geometry

At 0x151B3290, `func_151B3184` dispatches through D_8008FAF8 using the signed byte at offset 0x34. Slot 3 at 0x8008FB04 selects `s32 func_151B42A4(u8 *actor)` in generated_1E0560.c, ROM [0x1E1754, 0x1E1C88).

If neither horizontal delta exceeds 0.0001 in magnitude, the routine leaves the points alone. Otherwise it builds a midpoint and a local coordinate frame. It delegates to func_151B3A7C when the squared radius is strictly below one quarter of the squared endpoint separation. Equality still runs the arc loop.

The ten records start at offset 0x48 and have a 0x18-byte stride. Flag 2 initializes their positions with zero velocities. The global reset selects the default velocity vector instead when flag 2 is clear. Normal updates apply the weighted displacement, velocity and acceleration. The callback clears flag 2 on every exit and returns the low byte of the fallback result or 1.

## Matching and verification

IDO emitted 333 instructions in a 376-byte frame. 289 words matched directly. The 44 expected-word guards in the ledger cover the endpoint and midpoint schedule, the corresponding branch displacement, the squared-length register, the squared-radius stack slot and reload, zero initialization, address scheduling and three commutative multiplies. Seven guard rows involve relocation fields. No words were inserted or removed. The Makefile binds the constant pool at D_800AA3B8. All 14 relocation sites agreed across five link layouts and all 16 neighboring functions retained their identities.

MIPS replay compared retail, compact, padded and linked code over 128 cases with controlled sine, cosine and fallback calls. The only unexecuted word was the duplicate subtraction after an unconditional branch. Native 32-bit C reproduced the calls, flags, return values and all 60 position and velocity components at -O0, -O2 and -O3. Six mutations failed.

Production matched the independent ELF prediction, including two reordered symbol entries. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. SHA-256 `ca0968b0a3412d2cbfc14d8ca0c55eea433f0de00bf932b1cfcc628187f9887d`. The sibling port has generated references in recomp_scene. This change covers the N64 build only. No gameplay rendering check was performed.
