# Trail sampling and sound - 2026-12-22

## Trail sampler

func_15134E48 calls func_151AAA4C through slot 1 of D_80089B5C. The callback samples the cosine table a quarter turn behind the integer phase and scales the result by amplitude before adding the base. The unsigned phase advances by rate times elapsed ticks, wrapping at 32 bits. The dispatcher stores the returned float at trail +0x74.

## Sound update

func_151342BC dispatches func_151AB6B8 through slot 0 of D_80089AA0. Bit 0 of the word at D_800DBFF0 +0x5F0 controls sound 0x355. The callback consumes the notification byte at actor +0x5C and returns its previous truth value. A zero return triggers the removal path. The existing cleanup pair uses the same handle at +0x5E.

## Checks

- IDO produced all 28 and 52 words directly. Resolving three and six relocations respectively reproduced both retail bodies. No new guards.
- MIPS tests entered the linked caller dispatch blocks. The 768 trail cases ran the linked lookup over every phase index and checked the stored float and phase. The 96 sound cases used instrumented audio and removal calls, including a failed start, high-bit handles and non-boolean notifications.
- The 32-bit native harness ran 262,144 calls at -O0 and -O2. All ten mutation controls failed as expected. Sound cleanup and record detachment regression suites passed.
- Actual Make preserved all 1,475 object hashes, the map, guard CSV, all 189,088 protected data bytes and ELF SHA-256 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. Only these two rows changed language in the overall and Game CSVs.
- All 5,558 converted functions match the linked image. Independent US ROM reconstruction yielded 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
