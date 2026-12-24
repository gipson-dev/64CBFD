# Script effect presets match without guards - 2026-12-24

Commands 12 and 73 build a 0x11C-byte descriptor for `func_151994B8`. The layout now lives in `include/game/script_effect_preset.h`, shared with command 9 in `game_981E0.c`. Replacing the six constants with named globals changed IDO scheduling. Compiling each command separately preserved its literal loads and instruction order.

| Command | Callback | Matrix | Words | Ordered relocations | Literal base | Guards removed |
| --- | --- | --- | --- | --- | --- | --- |
| 12 | `func_1506F54C` | 13 | 221 | 61 | D_80099E24 | 4 |
| 73 | `func_15070898` | 9 | 224 | 67 | D_80099EAC | 8 |

Tools commit `d5069ea7` shares the existing separate literal pool loader between the generated and mixed C/assembly padders. Both require one function per literal object, reject duplicates and retain compiler relocation order. An ordered function cannot carry word patches.

The primary compact object lost 24 bytes of literals before the two jump tables in [the animation completion callback](3924-game-animation-completion-20261223.md). Only the expected input offsets at `func_15072B44+0x48` and `+0xB4` changed, from 0x11C and 0x134 to 0x104 and 0x11C. Its padded bytes and relocation records are unchanged. For the presets, four named references became pool-relative loads with the same effective addresses.

## Verification

Run `python3 -m unittest tools.tests.test_pad_c_relocation_order tools.tests.test_game_script_effect_presets` from the repository root after building. Seven tests passed. They cover compact and padded bodies, both literal pools against the linked ELF and US reference, all three table entries, both dispatcher paths, MIPS preset execution with controlled creation results, and native SDK32 fixtures at -O0, -O2 and -O3.

The targeted production build recompiled three units. Only game_981E0.c.o changed among 1,475 objects. The ELF differed only in symbol and string tables, with the same symbol identities. The map, progress files and 189,088 protected bytes stayed unchanged. All 5,915 linked functions and the complete 67,108,864-byte US ROM matched. SHA-1 was `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 96,971 guards across 1,647 functions and 136 assembly functions remain.
