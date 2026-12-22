# Particle classification, motion and selector lookup - 2026-12-22

Five functions in [generated_185560.c](../../conker/src/game/generated_185560.c) now compile directly to their retail instructions. The 259 words occupy 1,036 bytes. The compiler profile, pool checks and guard ledger are unchanged.

| Function | Words | Frame bytes | Caller and behavior |
| --- | ---: | ---: | --- |
| func_15159120 | 25 | 0 | func_15158D2C at 0x15158D9C accepts classes 2 and 3 or tests the lower threshold at height minus 35. |
| func_15159184 | 43 | 0 | The same caller at 0x15158DDC compares Y against height minus 75. Classes 2 and 3 also require mode 1. |
| func_15159594 | 74 | 72 | Callback 3 stops ineligible particles and handles floor contact. Surface state 3 submits a secondary effect. |
| func_1515A60C | 96 | 32 | Callback 20 and func_1515A78C at 0x1515A7AC sample four phases before updating their byte counters and multiplying velocity once per positive tick. |
| func_1515A920 | 21 | 32 | [func_151AA30C](../../conker/asm/nonmatchings/generated_1D6E80/func_151AA30C.s) at 0x151AA344 gets the first key 0x13 node's payload plus 0x34. The caller clears the pointer on failure. |

The two callbacks use [D_80089760](../../conker/asm/data/22E220.rodata.s) through [func_151303EC](../../conker/src/game/generated_15D730.c). A zero return expires the particle. The recovered 0x24-byte phase payload has two signed primary velocities, two unsigned offset velocities, decay at +0x1C and rate at +0x20. The direct caller now uses that type. Its existing call-site guard still checks the relocation to func_1515A60C. None of the five new bodies uses a guard.

## Compiler evidence

Explicit result branches preserved the two leaf schedules. Declaring the node before the data pointer put the list output at sp+0x1C. For func_15159594 the volatile result models the observed stack byte at sp+0x47, including the load in the branch delay slot. Two reserved words retain the point at sp+0x34. Volatile is a compiler matching choice here.

The unchanged [literal verifier](../../tools/check_record_display_list_renderer_151582c8_pool.py) rejected the first trial. After the source revisions it verified all 37 function extents and hashes, the complete raw text and relocation inventory, 44 literal bytes and 22 references. The final padded object SHA-256 is 834e8676ac600f83bd5df4a1b523ac2baf9dcd008db0b6c114e25bb2e1189224.

## Validation

- Independently relocated all five compact bodies and compared them with the linked Game section and extracted retail image.
- Ran both height tests and the actual classification caller across 216 combinations. Tested the real list search with 21 output placements, missing-key invalid pointers and seven executions of the caller up to the next random draw.
- Ran 360 phase and decay cases across the direct function, its direct caller and the particle dispatcher. Ran 144 floor cases through the direct callback and dispatcher with controlled collision, effect and removal calls. These checks exercise code paths without visual gameplay acceptance.
- Native 32-bit tests at -O0 and -O2 covered 13,824 classification pairs, eight list cases, 3,072 phase updates and 144 floor cases. All 30 deliberate mutations were detected.
- Both production rebuilds preserved all 1,475 inventoried objects, the link map, 189,088 protected bytes and the full ELF. The combined and Game progress CSVs changed only the five language fields. Four pre-existing IDO pointer/integer warnings remain in the resource cleanup routines around func_15158A20.
- Both [US ROM checks](../../scripts/verify-us-rom.py) compared the extracted image and all 67,108,864 cartridge bytes. The cartridge SHA-1 is 4cbadd3c4e0729dec46af64ad018050eada4f47a. The recount found 5,536 exact C functions and zero drift.

## Next function

[func_1515A238](../../conker/asm/nonmatchings/generated_185560/func_1515A238.s) is the final assembly reference in this file. Its 245-word slot starts at extracted offset 0x1876E8. The same func_151AA30C that uses the recovered selector lookup calls it at 0x151AA474 with eleven arguments. Check the descriptor at sp+0x74 and the PhaseMotion1515A60C payload at sp+0x50. The allocator receives size 0x24 and a successful allocation copies the payload to +0xA8. Preserve the random draw order and the 37-function verification check.
