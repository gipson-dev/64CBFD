# Game timed composite bursts

Both [timed composite burst constructors](../../conker/src/game/generated_1CC440.c#L1692) compile directly with their original 144-byte frames. Two groups of independent field assignments now follow packet layout order. The same change recovers the register choices and store schedule for both variants. The values, offset condition and submit arguments are unchanged.

| Function | Name | Direct words | Guards removed | Earlier recovery |
| --- | --- | ---: | ---: | --- |
| func_151A2F0C | submitTimedCompositeBurst | 145 | 17 | [2496](2496-game-timed-composite-burst-constructor-recovery-and-byte-match-20261116.md) |
| func_151A3150 | submitAlternateTimedCompositeBurst | 142 | 17 | [2497](2497-game-alternate-composite-burst-constructor-recovery-and-byte-match-20261116.md) |

## Verification

The [regression](../../scripts/verify-timed-composite-bursts.py) supplies the current source and bound compiler output to the existing packet, caller and native tests. The earlier manifests describe guarded versions. The new check compares all 287 direct words and 14 relocations against the installed object and compares the bound words to the linked ELF and retail bytes.

- Each MIPS constructor passed 1,024 cases with every instruction visited. The oracle compares all 116 packet bytes and models mutations by the submit routine.
- Each callback slot passed 256 connected cases through the 45-word parent at 0x151A2960. Cases cover the selected constructor, the neighboring callback and the skipped path. The neighboring callback and tail call are modeled.
- Native 32-bit tests at -O0 and -O2 checked 112 defined packet bytes in 1,024 cases per constructor per profile. The four padding bytes are excluded from native reads. Both suites rejected all five deliberate mutations each. Gameplay and hardware were not tested.

Focused Make compiled the main unit and its two companion literal objects. The complete 39-function object, all 1,475 object hashes, ELF, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,034 guard rows remain across 974 Game, 57 Init and one Debugger function. Direct matches total 4,272 Game, 435 Init and 180 Debugger.
