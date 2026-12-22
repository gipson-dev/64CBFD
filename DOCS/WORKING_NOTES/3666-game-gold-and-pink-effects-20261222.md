# Gold and pink effect submissions - 2026-12-22

## Two related Game functions

Both routines build a six-byte Header and truncate three float coordinates toward zero into Header2. Each takes two unsigned random draws from func_150ADA20. The first selects header.unk2 before the coordinate reads. The second supplies the third argument to func_151602C0. Both forward the byte channel and full context word.

| Routine | Header value | Third argument | RGBA | Direct calls |
| --- | --- | --- | --- | --- |
| func_151D3F14 | 4-6 | 20-32 | 255, 232, 171, 255 | 11 |
| func_151D3FF4 | 20-30 | 34-57 | 255, 161, 162, 255 | 12 |

The color names describe the submitted values. The scan of the extracted image found no absolute callback pointers. The callers include func_150FF840 and func_151D5648 respectively. The position parameter uses the existing float pointer convention in generated_200930.c. The submission routine in game_18D770.c returns a pointer that neither wrapper consumes.

## Verification against c6afb7f1

Both 224-byte slots match directly from C after three call relocations each. Neither requires a word patch. The controlled MIPS tests checked 2,048 calls across all channel bytes, four contexts, high-bit random draws, coordinate truncation and all eleven submission arguments. Native 32-bit tests passed 262,144 calls at two optimization levels and rejected 20 mutations. These checks cover the submission contract, without claiming visual acceptance.

Actual Make preserved all 1,475 object hashes, the linker map, ELF, protected data (189,088 bytes) and guard CSV. Only the two language fields changed in aggregate and Game progress. Actor frame, launch, dispatcher and steering regressions passed. The linked ELF recount reached 5,586/5,586 exact without address drift. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host port change was needed.

The adjacent midpoint routine func_151D3E6C stays in assembly. The index and heading variants tested so far do not recover the retail branch-likely schedule.
