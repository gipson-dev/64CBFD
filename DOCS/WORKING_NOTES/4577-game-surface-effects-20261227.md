# Game surface effects

[emitActorContactEffects](../../conker/src/game/generated_105760.c#L173) (func_150D85AC) now emits all 192 words and 17 relocation sites directly from IDO. The 36 guards are gone. The probe starts after the initial position snapshot. Random samples are scoped to the contact calls. The two 18.0f stores precede the flag setup. Reserved packet bytes remain untouched.

[emitJointSurfaceEffects](../../conker/src/game/generated_F9430.c#L91) (func_150CBF80) now emits 428 of 430 words directly. The probe, flash and tint variables start at their points of use. The successful surface branch updates the height before color selection. The 54 guards fall to two at offsets 0x528 and 0x52C. They exchange the independent ring stack address calculation and the span load, including the low relocation for D_800A06C4. The 384-byte frame and 25 bindings are preserved.

## Verification

- Run `python3 -B -m unittest -v tools.tests.test_game_contact_effect tools.tests.test_game_joint_surface_effect` with tools d008d907. Fresh IDO output is checked against both fitted objects, including the exact two-word swap and the complete retail slots.
- Contact passed 120 guest and native cases. All three joint callers ran through five stages each on raw and linked MIPS. The SDK32 ring fixture passed 24 cases per profile at -O0, -O2 and -O3. It changes the span inside the first particle call and detects a changed ring duration at every level. Helpers are modeled. Gameplay was not tested.
- Both fitted objects matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,649 guard rows remain across 945 Game, 56 Init and one Debugger function.
