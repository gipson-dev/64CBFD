# Actor choices, crossings and lights

## Game

| Function | Name | Words | Relocation sites | Guards removed |
| --- | --- | ---: | ---: | ---: |
| func_15146970 | selectActorEffect | 74 | 10 | 2 |
| func_151C1D5C | traceSurfaceCrossings | 151 | 3 | 4 |
| func_15009334 | dispatchLevelLight | 169 | 28 | 12 |

The actor choice switch already emitted its 74 instructions. Its five-ID initializer now copies the typed retail object at D_800A56D0 into a local array for the lookup service. This removes the two relocation-only guards described in [Note 2172](2172-game-actor-effect-choice-match-20261107.md).

The trace names the surface mask and crossing flag inside the non-null surface path. IDO now emits the branch-delay clear and pointer setup from [Note 3634](3634-game-surface-crossing-trace-20261222.md) in retail order. The compact step constant equals the retail float at D_800AA9C4.

The kind-15 light link allocation has a local size constant derived from its record type. Ending the scope before the break restores the shared epilogue and branch displacements. The standard Make rule binds the owner's sole read-only table to jtbl_80095B78_game. This retires ten instruction guards and two table bindings from [Note 3907](3907-game-light-records-20261223.md).

## Checks

- `scripts/verify-player-switches.py` compares the three raw routines, relocation pairs, 16 light and nine actor destinations, and trace step with the production and retail images. The prior player checks also passed.
- `scripts/verify-actor-effect-choice.py` passed 449 guest cases, 345 native cases per profile and four mutation controls. The retail IDs are 0x401D through 0x4021.
- `scripts/verify-surface-crossings.py` passed 2,048 guest and 2,048 native cases per profile and three mutation controls. It covers every flag byte, aliased input fields, repeated crossings, null and non-null terminal surfaces and untouched output padding.
- The private light harness compared 768 guest cases across the linked and retail images. Native checks passed 768 cases per profile. Native profiles were -O0, -O2 and -O3. External calls use controlled services.
- All 117 neighboring compact functions retained their instructions and relative relocations. All 1,475 object hashes, ELF, map, binary and progress rows were identical after production Make. All 5,919 C slots match with zero drift. The 132 assembly slots remain unchanged. Independent verification reproduced the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,292 guarded functions use 92,733 rows.
