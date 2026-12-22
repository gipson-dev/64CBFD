# Scene rotation, sound cleanup and projectile impact - 2026-12-22

## Recovered paths

- func_150C7930 in generated_F4D20.c is scene action 31. It copies the upper half of the fourth 0xA0-byte record's rate word, then calls func_151150BC. Computing the source pointer first preserves the original +0x1E0 instruction.
- func_151A6AB8 in generated_1D2B10.c marks the source at actor +0x110 inactive, cancels its func_1000EF40 sound records and removes the optional effect at +0x120. Both func_151A6B10 and func_151A6B3C call it before their separate cleanup steps.
- func_151C2EF0 in generated_1EF500.c forwards six impact arguments from func_151C43E0 to func_151D4DAC, expanding the projectile into the word at +0x1B4, direction pointer and two unsigned bytes.

## Checks

- Direct IDO results matched 14, 22 and 22 words with 3, 4 and 1 relocations respectively. No new guards.
- MIPS tests exercised 84 scene dispatch cases with the linked angle updater, 12 cases through the two cleanup callers and 27 through the projectile caller's impact block. Instrumented callees checked ordering and all nine outgoing arguments.
- Native 32-bit tests ran 393,216 calls across -O0 and -O2. All 12 mutation controls failed as expected. Ground effect and trail refresh regressions passed.
- Actual Make preserved all 1,475 object hashes, the map, guard CSV, all 189,088 protected data bytes and ELF SHA-256 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. Only the three handler rows changed language in the overall and Game CSVs.
- All 5,567 converted functions match the linked image. Independent US ROM reconstruction yielded 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
