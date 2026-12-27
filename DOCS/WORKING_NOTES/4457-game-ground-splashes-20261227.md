# Ground splashes

[scatterActorGroundSplashes](../../conker/src/game/translation_units/ground_splashes.c#L13) (func_15136404) uses the shared height result type. The call at 0x1502872C passes context 1. The routine scatters probes around an actor and emits a splash only on a hit with state other than 3.

A separate translation unit binds 5000.0f at D_800A4618 with the original HI16 and LO16 at +0xE0 and +0xE4. The Make pool check verifies the literal and both sites. This removes two guards. The 165-word function still needs two register edits at +0x6C and +0xA8 for the area temporary (f22 to f20). A separate area variable recovered the register but increased the 224-byte frame by eight bytes.

Tools 4fa465de requires explicit opt-in for fixed-width edits to this literal object. The default still rejects patched literal objects. The tests cover relocation order, opt-in, incorrect function, stale word, relocation site, insertion, omission and replacement relocation. Sixteen later expected LO16 addends moved down four bytes. All replacement words and all 64 neighbors' fitted instructions and relocations stayed unchanged.

[Verification](../../scripts/verify-ground-splashes.py) compares the raw code with both declared edits applied, the fitted object, linked slot, literal and caller. All 60 emulated MIPS cases passed, including null actor, radius boundaries, helper order, misses and surface states. Six native SDK32 cases passed at each of -O0, -O2 and -O3. Each profile detected mutations to the probe depth, state gate and lifetime. Helpers were modeled. No gameplay or hardware test ran.

The complete production ELF, map and binary matched the previous build byte for byte. The 1,475-object audit found only the intended owner change. Existing Make recipe warnings and unrelated IDO pointer warnings remain. All 5,919 linked C functions match without drift. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,811 guard rows cover 1,046 Game, 57 Init and one Debugger function. Assembly remains at 84 Game, 47 Init and one Debugger slot.
