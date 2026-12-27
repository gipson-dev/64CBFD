# Actor record byte direct match

updateActorRecordByteFromState (func_150C7968) in generated_F4D20.c emits all 21 words and three relocations directly. This removes the five guards in [Note 221](221-game-flag-gated-record-update-match-20260926.md). Declaring the optional record first and advancing the state pointer within the signed halfword read recovers the load order and the 0x1E0 pointer advance. The effective offset remains 0x21C.

The helper declaration matches the void function in generated_142560.c. After that call, flag 4 suppresses the update. With the flag clear the halfword is read even for a null record. A nonnull record receives bits 4 through 11 at offset 0x13.

## Verification

Run python3 -B scripts/verify-game-actor-record-byte.py under WSL. It compares the fresh unguarded IDO slot to production, the ELF and retail at ROM offset 0xF4E18. The callback address appears at ROM offset 0x22D8D0. No direct JAL was found in the decompressed image.

- 3,584 guest traces covered every instruction, ordered accesses including stack traffic, saved registers, all flag bytes and both record paths.
- Native SDK32 UBSan tested every signed halfword in four flag and record combinations at -O0, -O2 and -O3, 262,144 cases per profile.
- Both tests model the helper changing the flag and record pointer. They do not execute the callback dispatcher, real helper or gameplay.

The private padded object and independently linked ELF matched the baseline byte for byte. The final production rebuild included the explicit helper declaration. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,323 remaining guards cover 1,082 Game, 57 Init and one Debugger function.
