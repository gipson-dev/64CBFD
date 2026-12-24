# Radial particle and sprite emitters - 2026-12-23

The four pairs in D_8008AA00 now compile directly to all 1,110 retail words and 176 relocation bindings. Each callback retains the 168-byte frame. Moving the float sample declaration before the packet shifts the packet down four bytes. In the particle functions, declaring the result pointer before pitchDraw puts the integer draw at SP+0x24. The statements, random draw order, argument types, literal pools and compiler flags are unchanged.

| Owner | Particle (slot, words) | Sprite (slot, words) |
| --- | --- | --- |
| generated_F5800 | func_150CAA04 (19, 137) | func_150CADD0 (20, 142) |
| generated_F8590 | func_150CBABC (14, 137) | func_150CB800 (15, 140) |
| generated_F9430 | func_150CC6B8 (17, 135) | func_150CCA7C (18, 142) |
| generated_FB060 | func_150CDCF4 (23, 135) | func_150CDF10 (24, 142) |

Each particle lost 41 guards and each sprite lost 38. Across the project 95,691 rows remain, down 316. Of 5,887 C functions, 4,098 now have no guard row.

Independent binding of the raw and padded objects reproduced each retail slot. All four complete objects matched the frozen production versions. The F5800 particle and sprite each passed 776 guest oracle cases and 512 SDK32 native cases at each of -O0 and -O2 with UBSan. A changed return value was detected in both profiles for each routine. The six siblings received complete instruction, relocation and declaration-only checks. No live gameplay test was performed.

Production Make rebuilt the four owners. All 1,475 object hashes, ELF, map, binaries, progress tables and 189,088 protected Game bytes remained identical. All 5,887 converted functions match and 164 assembly slots remain. The independent US ROM check passed at 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The separate surface quad work in Note 3944 remains outside production. A 270-word experiment improved the same-offset score to 108 by writing Y before X. It changes retail store ordering, so the verified fixture and production assembly are unchanged.
