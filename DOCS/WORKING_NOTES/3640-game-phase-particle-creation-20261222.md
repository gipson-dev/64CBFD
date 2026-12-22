# Phase particle creation and allocation - 2026-12-22

Two Game routines now compile directly from C without word patches. This completes the assembly conversions in [generated_185560.c](../../conker/src/game/generated_185560.c).

| Function | Extracted offset | Instructions | Frame |
| --- | --- | ---: | ---: |
| func_1515A238 | 0x1876E8 | 245 | 232 bytes |
| func_15130280 | 0x15D730 | 61 | 40 bytes |

## Phase particle creator

At 0x151AA474, func_151AA30C passes eleven arguments. The creator draws six integers, two floats, two integers and two floats in that order. Keeping the two option bits separate and reducing unsigned phases modulo 256 recovered the retail register allocation. The floor query runs only with zero horizontal velocity. A hit replaces the supplied surface. On successful allocation the creator writes the 36-byte motion payload at +0xA8.

The existing pool check accepted all 37 function hashes, literals and relocations. The isolated comparison checked 34 relocation sites, 960 direct MIPS cases and 64 through the actual caller. Native checks covered 2,048 cases across two optimization levels and rejected 20 negative controls. The four pre-existing IDO 712 warnings in resource code remain.

## Shared allocator

[func_15130280](../../conker/src/game/generated_15D730.c) receives a request, byte type, optional surface, extra size, byte slot and context. Types 1 and 2 select categories 0x52 and 0x47. All others use 0x2B. After allocation it copies 112 bytes at +0x10. Without a surface it clears only the byte at +0x9C.

The caller audit found 46 direct calls across 44 functions, with 31 sites in C and 15 in assembly at the time of the audit. Tests exercised all 256 type values, both surface and allocation outcomes, and sizes 0, 36 and -4. The negative size tests arithmetic only. The 6,144 MIPS cases include both wrappers and the real category allocator with controlled dependencies. Native runs at -O0 and -O2 passed 6,144 cases and rejected all 16 mutations. These tests control external inputs and do not establish gameplay or visual acceptance.

## Production verification

Each conversion rebuilt through Make. All 1,475 inventoried objects retained their original bytes. The map, guard table, 189,088 protected bytes and linked ELF stayed unchanged. ELF SHA-256 is e1421807a59e5795febb927f4ce1d4057d756f91a0df8a618f4af5fc37f8ee43. Only the two language entries changed in the aggregate and Game progress files.

The linked recount found 5,538 exact C functions including 4,865 Game, with zero drift or differences. Independently, [verify-us-rom.py](../../scripts/verify-us-rom.py) rebuilt and compared the complete 67,108,864-byte US ROM after each change. SHA-1 is 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Next function

[func_15131D9C](../../conker/asm/nonmatchings/generated_15D730/func_15131D9C.s) is the last assembly reference in the allocator file. Check its callers and 40-byte frame against the 20-word slot at 0x15F24C.
