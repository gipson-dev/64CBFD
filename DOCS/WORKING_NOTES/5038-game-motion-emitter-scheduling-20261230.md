# Game motion emitter scheduling

[func_15189A00](../../conker/src/game/generated_1B6DB0.c#L108) now
sets the floor after the payload dimensions. This recovers five
instructions. Explicit jumps to the gravity, yaw and threshold draws
preserve the preceding stores and three empty call delay slots. IDO
folds away the jumps and adjusts the four affected branch distances.
The function now emits all 303 words with a 328-byte frame and 31
relocations. Of the 38 guards in [Note 3393](3393-game-motion-emitter-match-20261219.md),
23 remain for the proximity check, request count and child pointer.

## Verification

[Emitter tests](../../tools/tests/test_game_motion_emitter_match.py)
covered 216 cases on the linked code. A private run replayed the same
cases on raw IDO code after resolving the bindings. The native 32-bit
harness passed 216 cases per profile at -O0, -O2 and -O3. Each profile
rejected changes to the floor, emission threshold and yaw. Random draws,
direction lookup and creation were modeled. No gameplay test ran.

The three other functions kept their compiler output and bindings. The
private object and ELF matched baseline. Focused Make preserved 1,475
production object hashes, ELF, map, binary and progress CSV. All 5,919
converted functions matched with zero drift. The 67,108,864-byte US ROM
retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
