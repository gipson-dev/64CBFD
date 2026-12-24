# Projectile trail constructor - 2026-12-23

func_150F7470 completes the assembly conversions in generated_124920.c. IDO emits all 273 words directly with a 432-byte frame and 12 relocations. Assigning the descriptor scale fields separately reproduces the frame and floating-point register schedule. The guard CSV is unchanged.

## Callers and data

The two direct Game calls now use the same [20-argument declaration](../../conker/include/game/projectile_trail.h). No literal pointer was found in the US image.

- func_150FF084 at 0x150FF1FC supplies an axis and optional contact pair for a new trace. The normal is copied if already unit length. Otherwise the selected vector must normalize successfully.
- func_151C6A28 at 0x151C6D58 passes its prepared copy with a refresh request, no direction arguments, and a signed filter of -1. Its local vector uses the same three-float layout as struct17.

The helper [func_151C4B0C](3828-game-actor-trace-20261223.md) owns the first 100 bytes of the 180-byte tail. The constructor uses the trace direction at +0x38 for the basis. The tail stores a fixed 70-unit velocity, while the descriptor uses the supplied speed. The distance test is strictly greater than 150. Sound submission precedes allocation. On successful allocation the entire tail, including untouched bytes, is copied to the effect at +0x170. The two known caller contracts matter. In particular, unitNormal requires a valid normal and a fresh cast needs a direction or a complete contact pair.

## Reproduction

Run python3 -B scripts/verify-150f7470-trail.py --controls in the configured Linux environment. The check rejects assembly providers and word guards, compiles the current owner with IDO, binds relocations and compares the full slot. Both retail and direct C passed 264 cases through the two real call instructions and delay slots. These are controlled entries, not full caller executions. Normalization, trace, basis, orientation and copy use guest code. Collision, impact, sound and allocation are modeled. The cases include two stack fills, failed normalizations, a missed cast, rebasing, refresh, a zero basis, distance boundaries and allocation failure. Four compiled mutations changed the threshold, step, descriptor subtype or velocity and were rejected.

A private 32-bit native harness checked the descriptor and tail layouts and 72 modeled cases at each of -O0, -O2 and -O3. All four controls failed at -O2. No rendering, audio or gameplay acceptance is claimed.

Targeted Make rebuilt the owner and both callers. All 1,475 object files, ELF, map, binaries and 189,088 protected data bytes remained identical. Only the constructor language changed in progress. The recount found 5,892 of 5,892 exact and 4,105 converted functions without guard rows. Of the original 541 assembly slots, 159 remain (118,612 bytes), including 24 frames needing further review. US ROM reproduction passed independently at 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The next Make dry run was current. The sibling port was left untouched.
