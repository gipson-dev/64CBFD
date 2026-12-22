# Effect refresh and trail sound - 2026-12-22

## Refreshing the linked effects

func_15158D2C dispatches func_151AAABC through D_8008AFD0 slot 13. The owner holds a trail and a sound link at +0x6C and +0x74. Existing effects receive a notification. Each missing link receives the corresponding constructor result, including null on failure. Scoping the two payload pointers inside their respective branches let IDO fill the retail delay slots. The previous 35-word trial is superseded by the 37-word match.

## Starting the trail

func_15134E48 calls func_151AA5A4 through D_80089B1C slot 1. It clears the oscillator phase before choosing sound 10 or 11 and randomizing the pitch. The audio call uses the three coordinates starting at +0x58. Returning one keeps the trail active.

## Checks

- IDO emitted all 37 and 77 words without guards. Resolving two and five call relocations respectively reproduced both bodies.
- MIPS tests entered both linked dispatch blocks. The 64 construction cases included 32 owner refresh combinations and 32 short effect regressions. Another 28 cases checked phase reset, random call order, pitch boundaries, coordinate truncation and sound arguments with controlled callees.
- Native 32-bit tests ran 19,232 calls across -O0 and -O2. All ten mutation controls failed as expected. The constructor, sampler and sound update regressions passed.
- Actual Make preserved all 1,475 object hashes, the map, guard CSV, all 189,088 protected data bytes and ELF SHA-256 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. Only these two rows changed language in the overall and Game CSVs.
- All 5,563 converted functions match the linked image. Independent US ROM reconstruction yielded 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
