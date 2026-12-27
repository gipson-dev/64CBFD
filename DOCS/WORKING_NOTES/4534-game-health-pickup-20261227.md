# Game health pickup

[updateHealthPickup](../../conker/src/game/generated_142560.c#L2136) (`func_15119FC0`) emits 274 of 276 words directly with the original 88-byte frame. This retires 18 of the 20 guards from [Note 3349](3349-game-health-pickup-guarded-match-20261219.md).

The callback saves the cosine result and loads the wrap period before scaling the Z rotation. A volatile read preserves the reload after writing the wrapped phase. The squared horizontal distance uses side-effect-free X and Z expressions. IDO loads Z first and recovers the floating-point registers for both overlap bounds.

At +0xE4 and +0xE8 the compiler builds the high half of the player count address before loading display flag 49. Retail reverses these independent instructions. The two guards move the HI16 binding for D_8008FD8C along with its instruction. All 32 bindings agree after that swap. This is still a guarded function.

## Verification

- The [regression](../../scripts/verify-health-pickup.py) checks the callback table, raw object, guard words and bindings, installed object, ELF and retail slot. It compares 2,048 paired MIPS cases with zero to four players, phase wrap, health limits, collection, removal, fading and countdown. It runs retail trigonometry and health logic with controlled dimensions, sound, removal and effect calls.
- The private 32-bit GCC replay passed all 2,048 fixtures at -O0 and -O2. It rejected changes to the contact radius comparison, respawn multiplier, bob height and restored alpha. This does not establish live gameplay or hardware behavior.

Focused Make preserved the complete 84-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,307 guard rows remain across 988 Game, 57 Init and one Debugger function.
