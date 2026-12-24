# Game slot restore and phase update - 2026-12-24

The original 541-slot [audit](4107-assembly-decisions-20261224.md) accounts for 409 C conversions and 132 retained assembly slots. The inventory recheck confirmed all 541 extents and linked payloads. The remaining 84 Game, 47 Init and one Debugger slots have individual [retention decisions](4107-assembly-decisions-20261224.tsv). Some depend on caller registers, shared control flow or exact instruction behavior. Revisit those decisions if new evidence supports a safe conversion.

## Four fewer stack guards

| Function | Frame | Direct IDO words | Relocations | Change |
| --- | ---: | ---: | ---: | --- |
| func_151239CC | 32 | 34 | 1 | Index the active flags directly and remove the halfword pointer local. Refresh the seven restored fields before clearing the flag. |
| func_15141564 | 40 | 28 | 4 | Read the angle into a local before declaring the runtime pointer. The pointer now spills at sp+0x18 across the wrap call. |

Both functions were already linked matches. The two private compact payloads and relocation lists matched the installed slots before adoption. Both complete padded objects were byte-identical. From a084868b through this change the US patch table fell from 96,860 rows covering 1,631 functions to 96,808 rows covering 1,620 functions. No conversion credit changed.

## Verification

Run `python3 -B scripts/verify-actor-callers.py` with Unicorn and the project toolchain. Each Game image passed 63 restore cases across all 21 slots and 36 phase cases using the Game sine and wrap helpers. The refresh hook checks the state before the flag clears. A separate native fixture using modeled storage and stub helpers passed 320 cases at each of GCC -O0, -O2 and -O3 with undefined behavior traps and strict aliasing disabled.

The focused Make rebuild held unrelated objects fixed. All 1,475 object hashes, the map, ELF, extracted binary and progress rows matched the baseline. The regression checks for geometry, signed arithmetic, bounds, allocation, Init and Debugger accesses, Init callers and transforms passed.

The ELF recount reports 5,919 of 5,919 converted slots byte-exact, including 5,246 Game, 492 Init and 181 Debugger. Independently, `python3 -B scripts/verify-us-rom.py` rebuilt the US ROM using the linked sections and original assets. All 67,108,864 bytes matched the base ROM, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. This verifies the US build with the remaining assembly and patch table in place.
