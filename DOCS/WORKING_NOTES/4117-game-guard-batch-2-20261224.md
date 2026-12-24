# Nine direct Game matches

The C inventory still contains 5,919 functions. Removing 86 patch rows reduces the table to 96,678 rows covering 1,603 functions. The count without retail word guards advances from 4,307 to 4,316 (72.92%). The 75% threshold is 4,440.

| Function | Raw words | Relocations | Guards removed | Source change |
| --- | ---: | ---: | ---: | --- |
| func_1515EB84 | 61 | 1 | 4 | Initialize query X before the three Y fields |
| func_151E5FAC | 18 | 8 | 12 | Read the signed global directly |
| func_1506DC10 | 37 | 8 | 1 | Read the current floor directly in the two comparisons |
| func_1514EBA4 | 30 | 1 | 6 | Initialize the payload before clearing the list links |
| func_1510C4AC | 255 | 21 | 8 | Store scroll mode before initializing the coordinate lists |
| func_150FDD10 | 33 | 8 | 5 | Compare the record cursor with the end symbol directly |
| func_15013D38 | 44 | 1 | 5 | Select the default argument at the call |
| func_151B2348 | 210 | 22 | 25 | Set the route after the actor and owner |
| func_150DB714 | 178 | 7 | 20 | Form the input address before sampling the axes |

The private and production checks compared each compact payload and its relocations against the baseline object. The padded objects, all 1,475 object hashes, ELF, map, extracted image and progress rows were unchanged. The linked recount found all 5,919 matches. The independent US ROM comparison matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Run `python3 -B scripts/verify-game-guard-batch-2.py` to check all 866 raw words, 77 relocations and 784 guest calls per image. Fixtures model callbacks and allocations, exercise empty scroll runs and check all signed byte inputs for the selection and default-value cases. The callback in func_15013D38 truncates its third argument to eight bits. The native fixture was corrected for that narrowing and passed at O0, O2 and O3 with a freestanding 32-bit harness and trapping undefined behavior checks. The existing unspecified result of func_150FDD10 is ignored. These tests do not establish behavior for unmodeled callers.
