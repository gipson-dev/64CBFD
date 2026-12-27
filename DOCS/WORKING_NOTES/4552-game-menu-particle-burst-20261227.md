# Game menu particle burst

[emitMenuParticleBurst](../../conker/src/game/menu_particle_burst.c#L13) (func_150B82D0) emits 35 to 60 particles around the supplied center. The caller at ROM 0xE5228 passes the position, radius and vertical scale. Each iteration prepares position, rotation, velocity and acceleration for func_1518A3C0.

Declaring the loop count before the vectors and using IDO's argument evaluation order restores the 224-byte frame, four vector offsets and floating-point register assignments. Native compilers can evaluate call arguments in a different order, so the host path explicitly samples the two floats before drawing the duration. The separate translation unit starts its eight-float pool at D_8009FD68. All 188 words now match after relocation. This removes 24 stack adjustments, four register corrections and 16 literal bindings from the guard ledger.

## Verification

- The [build check](../../scripts/verify_menu_burst_pool.py) compares the 32-byte pool against US ROM offset 0x244828 and verifies all eight relocation pairs. Changing each literal independently caused rejection.
- The [regression](../../scripts/verify-menu-particle-burst.py) checks 31 relocation sites and compares the independently bound IDO instructions with the linked ELF and US image. The MIPS oracle and SDK32 at -O0, -O2 and -O3 with UBSan covered 128 cases and 6,720 submissions per run. The fixtures check the four vectors and 13 arguments. All eight native mutations failed, including a reversed sample order. Helper behavior is modeled. No gameplay or hardware run was performed.
- The neighboring [radial packet regression](../../scripts/verify-menu-radial-packet.py) reproduced the full owner object and passed 8,192 native cases per profile. Its IDO output path is relative to the game directory to avoid truncation at spaces.
- The remaining 20 functions in generated_E4070 retained identical fitted instructions and references. The other 1,474 objects retained their hashes. The production ELF matched the independent link. Of 20,292 symbols, 24 changed order. The symbol set and values, string inventory and bytes outside those two tables stayed identical. The map, binary and progress CSV matched the baseline.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly entries. The complete 67,108,864-byte US image matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain.

85,877 guard rows remain across 969 Game, 56 Init and one Debugger function. Compiler-only matches total 4,277 Game, 436 Init and 180 Debugger.
