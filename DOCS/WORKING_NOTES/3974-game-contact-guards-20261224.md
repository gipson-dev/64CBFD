# Contact direction guard reduction - 2026-12-24

Follow-up to [Note 3973](3973-game-contact-emission-20261224.md). In func_150DA67C the direction packet takes two copies of D_800A5480. Naming the shared vector and assigning the second field first makes IDO schedule the two copies in retail order. This removes 12 of the previous 13 guards on that block. IDO puts the temporary at SP+0x78 and retail uses SP+0x6C. The remaining address guard changes only the immediate at raw offset 0x4D4.

The function now uses 14 checked rows. Four correct branches across the transfer interlock, seven schedule the rate computation, one selects the vector address and two supply zero words. The project total fell from 95,889 to 95,877 rows. The count of 4,111 guard-free functions and the 5,904 linked matches are unchanged. There is no additional conversion credit.

Run python3 -B scripts/verify-150da67c-contact.py from the repository root. The test now compares every relocated raw word after accounting for the two zeros and checks the exact remaining differences. It also exercises a nonzero vector with distinct components and checks both copies. All 384 cases passed for each of retail, raw IDO and linked code with simulated helpers. The private native harness passed with undefined-behavior traps at -O0, -O2 and -O3 and rejected four mutations, including replacing the second vector with velocity.

Incremental Make compiled one owner with shared dependency timestamps suppressed. All 1,475 objects, map, ELF, binaries, progress tables and 189,088 protected data bytes remained unchanged. The independently reproduced 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
