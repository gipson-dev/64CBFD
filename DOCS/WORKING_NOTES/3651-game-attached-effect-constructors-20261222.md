# Attached effect constructors - 2026-12-22

## Construction paths

- func_151AA264 tests bit 0 at hit +0x1C before submitting the short effect through func_1513418C. Direct callers are func_151A9CA0, func_151A9EC0 and func_151AB1C4.
- func_151AA48C allocates a trail through func_15134DAC. The two local endpoints, timing fields and sample selector match the layout used in func_15134E48. The 24-byte payload at +0x80 includes the phase and rate read by func_151AAA4C.
- func_151AB2C4 allocates a sound effect and copies its 12-byte payload at +0x58 only on success. Initializing the handle before the notification preserves the retail store order.
- func_151AAABC refreshes or allocates the latter two effects independently. It remains assembly. The private reconstruction matched the 48-byte frame but emitted 35 of 37 words. Revisit branch delay slots before adoption.

## Checks

- Direct IDO output matched 42, 70 and 56 words after resolving 3, 6 and 4 relocations respectively. No new guards.
- 64 MIPS cases exercised the linked constructors and both allocation helpers with controlled allocation and copy calls. The live func_151AAABC path covered missing and existing links, notification writes and allocation failure.
- Native 32-bit tests ran 3,072 calls across -O0 and -O2 with all byte values for identity and hit flags. All 12 mutation controls failed as expected. The sampler, sound update and cleanup regressions passed.
- Actual Make preserved all 1,475 object hashes, the map, guard CSV, all 189,088 protected data bytes and ELF SHA-256 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. Only these three rows changed language in the overall and Game CSVs.
- All 5,561 converted functions match the linked image. Independent US ROM reconstruction yielded 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
