# Vertex position and alpha direct match

adjustVertexPositionAndAlpha (func_1517B6E8) emits all 48 words directly from generated_1A89B0.c without a frame or relocations. This removes the two guards described in Note 1765. Assigning the initial count shift to scaled within the Y expression gives IDO the retail t6 and t7 allocation. The later X and alpha calculations still read the live counter after each store.

## Verification

Run python3 -B scripts/verify-game-vertex-position-alpha.py under WSL. It compiles the owner with the Make recipe and checks the raw slot, production object, ELF and retail ROM at 0x1A8B98. The shared dispatcher test now runs independently of the historical parent stub check.

- 7,816 guest cases exercised 46 reachable words, including 60 zero-divisor cases. The overflow break and redundant load remain in the exact byte check.
- 1,057 access boundaries passed. Guest divide-by-zero register behavior is modeled.
- The current ELF matches the original caller from 0x1517C65C through 0x1517C77F. The 42-word dispatch window passed 180 connected cases including alpha replication to four vertices.
- Native SDK32 passed 68,608 cases at each of -O0, -O2 and -O3 with UBSan and ten effective negative controls. Counter halfword aliases and zero divisors are tested separately in the guest. Full gameplay is outside this test.

The independent object including its 13 neighbors and the private ELF were byte-identical to the baseline. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,340 remaining guards cover 1,087 Game, 57 Init and one Debugger function.
