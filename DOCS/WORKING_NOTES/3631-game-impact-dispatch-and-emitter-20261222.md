# Impact dispatch and point emitter setup - 2026-12-22

Three functions in [generated_1ED0F0.c](../../conker/src/game/generated_1ED0F0.c) now produce 904 bytes directly from C without guards.

| Function | ROM | Words | Recovered behavior |
| --- | --- | ---: | --- |
| func_151BFC40 | 0x1ED0F0 | 88 | Initializes the emitter while preserving the position and trailing padding. The count drops at D_80082FA0 >= 2. The signed D_8008FD8C threshold of 8 also affects the flag and scale. |
| func_151BFDA0 | 0x1ED250 | 57 | Calls 151C0418, 151C04F8, 151C05A4 and 151C05F0 in order. When enabled, reverses direction, applies the preset, copies the point and submits to func_1514FB98. |
| func_151C1654 | 0x1EEB04 | 81 | Truncates the three coordinates for the optional callback. Modes 1 and 2 select effects 36 and 37. Mode 3 selects 22 and 38, with 22 and 21 as the default pair. |

## Caller checks

func_151C1180 calls the dispatcher at 151C1258, 151C1348 and 151C14A0. Only the last supplies the extra vector. The callback slot D_800E0934 can hold func_150DE32C or zero. The same caller invokes the emitter wrapper at 151C1280. The preset has five direct calls at 150D7380, 150D73C8, 151BFE3C, 151C0008 and 151C0050.

## Verification

MIPS tests covered 1,024 dispatch combinations, 36 preset cases and 9,216 connected submissions. The 32-bit native tests ran 20,480 calls across -O0 and -O2 and rejected ten deliberate mutations. Hooked calls verify arguments and order. Visual appearance remains untested.

The padded object, ELF, map, guard ledger and 189,088 protected bytes stayed unchanged. Only the three language fields changed in the combined and Game progress reports. A follow-up Make dry run required no work.

- Final object SHA-256 `8ab42498c2f33559ac26a1881bb0c954d492ecec821327c9c52e7063f1ed806d`
- Final ELF SHA-256 `35e1e594002c62fc85efbec06c60e779cf85f41a0d42d72d5c655b28586ed4ab`
- The [US verifier](../../scripts/verify-us-rom.py) confirmed the extracted image and every byte of the 67,108,864-byte cartridge, SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,524 converted functions match with zero drift. Of 527 assembly entries left, 479 are in Game, 47 in Init and one in Debugger. Next resolve the private func_151BFE84 trial against its 133-word slot. It receives no credit here.
