# Game actor sound variant

[playActorSoundVariantWithCooldown](../../conker/src/game_130CB0.c#L133) (func_15103C14) now emits all 137 words directly from C. Both ADDU instructions at +0x98 and +0xB8 use the retail operand order. This retires both guards from [Note 2568](2568-game-actor-sound-constructor-guarded-byte-match-20261119.md).

Compound addition keeps soundId as the first operand for both the paired and single variant offsets. Using the cooldown index directly removes a pointer local and keeps the frame at 80 bytes. Compound addition alone grew it to 88 bytes. The cooldown exception, callback selection and final 600-tick store are unchanged.

## Verification

Run `python3 -B scripts/verify-actor-sound-variant.py` after building.

- Raw IDO matched the production object including all 12 relocation sites. The linked and US slots match through both alignment NOPs.
- The retail, raw and linked streams passed 430 cases each, 179 access fault boundaries and two zero-divisor checks. The ABI checks exercised 64 caller scenarios and 24 callee home checks.
- Native 32-bit C passed 378 cases per profile at -O0, -O2 and -O3. All eight negative controls were detected per profile. The harness targets the indexed cooldown assignment. Helpers are modeled. No gameplay or audio playback was tested.
- The five-function object stayed identical. Focused Make preserved all 1,475 objects, the ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,493 guard rows remain across 1,012 Game, 57 Init and one Debugger function.
