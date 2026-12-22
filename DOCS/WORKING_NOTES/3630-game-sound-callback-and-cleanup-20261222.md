# Positional audio, link cleanup and effect packets - 2026-12-22

Four assembly rows in [generated_1ED0F0.c](../../conker/src/game/generated_1ED0F0.c) now compile from C without new guards under the existing IDO profile. Baseline c1371f8f.

| Function | Extracted ROM start | Bytes in slot | Behavior |
| --- | --- | ---: | --- |
| func_151C110C | 0x1EE5BC | 116 | Update three signed sound coordinates or clear the sound ID if the source or volume is absent. |
| func_151C1570 | 0x1EEA20 | 140 | Clean up linked objects in order, clear a field on the third link and unregister the sound callback. |
| func_151C1860 | 0x1EED10 | 224 | Truncate three coordinates between two unsigned draws. Header range 5 through 9, submission range 5 through 15. |
| func_151C1FB8 | 0x1EF468 | 152 | Skip actors without a camera. Otherwise submit a player mask, duration 13 through 20 and count 6 through 8. |

## Interfaces and tests

- func_151C0698 registers the callback through func_1000FA64. The seven arguments follow the dispatch in func_10011624. The callback always returns zero. Tests covered null source, zero volume, negative volume and signed coordinate narrowing for finite values in 32-bit range. The native harness used 32-bit pointers and disabled strict aliasing for the packed record fields.
- func_151C15FC and func_151C1628 call the cleanup before their distinct continuations. The first, second and last child go to func_1516972C. The intermediate link's word at +0x110 clears before the last call. Tests covered all 16 presence masks and changed later links during the first call. func_1000FD38 receives the callback address, actor and zero.
- The short point effect is called from func_15070300 and func_151C0698. The guest harness changed the point between random calls to check load order. The short-preset suite also retested func_151C0360.
- All 256 camera selectors and the null path were tested with four draw pairs. The camera pointer was replaced after the first draw. func_151D8868 copies all eight bytes. The native branch initializes the two padding bytes and masks the shift to five bits. Retail leaves padding untouched and uses the MIPS variable shift. Native packet padding therefore differs for nonzero prior stack contents.
- The four suites passed 6,244 guest cases and 12,360 native calls across O0 and O2, including the existing companion and cleanup callers. Twenty-six negative controls failed as intended. Controlled callees isolate the interfaces. These tests do not demonstrate audible or visual behavior.

## Production

The first two builds preserved the object and ELF in full. The last build moved three trailing zero words outside the final function's ELF symbol. Predicting only the change to st_size from 152 to 140 reproduced every byte of both the padded object and linked ELF. All 38 words in the final slot were checked, including the three zero words. The linker map, guard ledger, Makefile and protected data stayed unchanged. Only four language fields changed in each of the combined and Game CSVs.

- Final object SHA-256 `8ab42498c2f33559ac26a1881bb0c954d492ecec821327c9c52e7063f1ed806d`
- Final ELF SHA-256 `35e1e594002c62fc85efbec06c60e779cf85f41a0d42d72d5c655b28586ed4ab`
- The [US verifier](../../scripts/verify-us-rom.py) confirmed the extracted image and every byte of the 67,108,864-byte cartridge, SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The production recount reached 5,521 / 5,521 linked matches with zero drift. The remaining 530 assembly entries comprise 482 Game, 47 Init and one Debugger. Next inspect the indirect dispatch and linked object updates in func_151C1654.
