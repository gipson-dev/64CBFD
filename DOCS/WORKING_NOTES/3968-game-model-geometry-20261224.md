# Model geometry expansion - 2026-12-24

Converted func_150028BC in conker/src/game_2DF70.c. Both callers in conker/src/game/generated_6A3D0.c already declare a signed 32-bit model ID and result. At 0x1503D264 the model loader maps failure to bit 8. At 0x1503DB44 the actor path requests missing geometry and ignores the return value. The associated func_1503D984 counts one, two or four triangles per supported command.

The first scan counts vertex loads for allocation. Failure of the second allocation frees and clears the first table. The second scan tracks 32 vertex offsets, combines adjacent runs under the same matrix and expands triangle commands. The last packed index spans both words. The final adjacent swaps preserve input order for equal addresses. As in retail, triangle indices must refer to initialized cache entries.

## Verification

- Raw IDO produced 417 words with a 0x148 frame and 15 relocations. Of these, 411 words match directly. Two guards exchange the list-bound comparison and index reset. Four replace the advanced byte offset and negative displacement with a direct count store, a branch and the next list reload in its delay slot. All relocations and the whole padded object match.
- scripts/verify-150028bc-geometry.py executes 1,560 cases each on retail, raw IDO and linked code starting at the two call sites. The harness simulates allocation and free and independently checks table contents, order, surrounding bytes, empty lists, repeated requests and both failures. Three mutations to allocation flags, vertex base and matrix shift were rejected.
- A private 32-bit native harness ran 256 cases each at -O0, -O2 and -O3 with undefined behavior traps. The fixture uses a pointer array for the vertex table and GCC big-endian scalar storage for the command union. Incorrect matrix comparison, split-index mask and sort direction were detected. These are isolated checks. Gameplay remains untested.
- Targeted production Make reproduced all 1,475 objects, the ELF, link map, both binaries and 189,088 protected bytes. Only the target language changed in the progress CSVs. Independent US ROM reconstruction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,899 converted functions match after linking. There are 95,842 guard rows and 4,108 guard-free functions. The inventory has 152 assembly slots (109,884 bytes) and 15 Game frames left for review. No host-port source change.
