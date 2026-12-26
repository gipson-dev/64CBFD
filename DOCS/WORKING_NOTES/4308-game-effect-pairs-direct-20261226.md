# Radial burst and owner lookup directly from C

| Routine | Native name | Words | Relocation sites | Removed guard offsets |
| --- | --- | ---: | ---: | --- |
| `func_150DF4B8` | `emitRadialPacketCluster` | 215 | 35 | 0xDC, 0xE0 |
| `func_1518BA90` | `findOrCreateOwnerEffect` | 89 | 13 | 0x2C, 0x30 |

Keeping the two radial packet code stores on one source line gives IDO the retail store order. The same grouping for the owner table bounds restores the two ADDIU instructions with their LO16 bindings. The C tokens, signatures, packet layout and original table bindings are unchanged. The radial entry is referenced at ROM offset 0x234524. The owner lookup is called from generated_C4DC0.c with priority 255 and context zero.

Run `python3 -B scripts/verify-game-effect-pairs.py` to compare fresh compiler bytes and relocations against both fitted objects and resolve the slots against the ELF and retail image. This uses the existing pool and jump table symbols. The owner oracle passed 2,065 guest cases and the native harness passed 1,309 cases per profile at -O0, -O2 and -O3. Run `python3 -B -m unittest tools.tests.test_game_radial_burst` for the 144 retail guest cases, native profiles and four negative controls. No live gameplay was tested.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe and incomplete array warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,669 guard rows remain across 1,223 functions, including 1,162 Game, 59 Init and two Debugger routines.
