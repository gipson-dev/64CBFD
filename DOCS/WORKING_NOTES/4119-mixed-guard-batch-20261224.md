# Direct Init lookup and six Game matches

The unguarded count advanced to 4,328 of 5,919 (73.12%). The remaining 96,595 guard rows cover 1,591 C functions. At this denominator 112 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Change |
| --- | ---: | ---: | ---: | --- |
| func_1000FF90 | 35 | 4 | 13 | Index the callback table directly and preserve both wildcard comparisons |
| func_1517F448 | 16 | 6 | 2 | Save the elapsed ticks while comparing the channel duration |
| func_15188810 | 79 | 11 | 2 | Use a common owner key for lookup and insertion |
| func_150049A4 | 42 | 0 | 11 | Index the signed command bytes directly |
| func_1514D310 | 40 | 5 | 5 | Read the callback index from the node type table |
| func_150D6F0C | 87 | 3 | 10 | Evaluate alpha decay from the current elapsed field |
| func_150CDBB0 | 81 | 8 | 4 | Limit the ground height temporary to the coordinate update |

Run `python3 -B scripts/verify-mixed-guard-batch.py` to verify the compiler payloads, relocations and 59 guest calls per image. Cases cover disabled records, wildcards, all 30 timer channels, owner timer extension, the signed display-list comparison, callback selection, identity rejection and ground-query outcomes. The ground submission fixture captures the final height argument. External helpers are modeled. The private 32-bit fixture passed at O0, O2 and O3 with trapping undefined behavior checks.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
