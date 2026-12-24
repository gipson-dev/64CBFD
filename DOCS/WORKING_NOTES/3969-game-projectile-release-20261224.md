# Projectile release - 2026-12-24

Converted func_15073FA0 in conker/src/game_981E0.c. This completes the candidate review in [Note 3930](3930-game-projectile-release-abi-20261223.md). The direct calls at 0x15069F78 and 0x150F40E4 and the event 155 callback at D_800863FC[155] (0x80086668) share a void interface with no arguments.

The release looks up a spawn slot, creates the projectile, then chooses a joint origin or a point above its owner. The multiplayer path copies the fuse, clears throw state, computes speed and handles the sound callback. Owner-specific paths adjust the target, motion and mode. The two random draws in the command 16 case occur in separate statements. Owner reloads preserve the retail access points around helper calls.

## Verification

- IDO produced the retail 425 words, a 0x88 frame and 73 relocations. 404 words match directly. Eleven relocation-aware guards schedule the transform arguments and owner reloads, three change the command register and seven rotate temporaries for the shared exit. The full padded object is identical. All 326 other raw definitions retain their code and relocations.
- scripts/verify-15073fa0-release.py exercises the two direct transfers and the table dispatch. 768 cases each on retail, unpatched IDO and linked code agree on helper traces, projection arguments, projectile records and target state. Three mutations to owner attribution, the stationary flag and health were rejected. The harness supplies prepared caller registers and models helper endpoints.
- A private 32-bit native harness passed 432 cases per optimization level at -O0, -O2 and -O3 with undefined behavior traps and detected three incorrect controls. These tests do not establish in-game behavior.
- Targeted production Make reproduced all 1,475 objects, the ELF, link map, both binaries and 189,088 protected bytes. Only the target language changed in the progress CSVs. Independent US ROM reconstruction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,900 converted functions match after linking. There are 95,863 guard rows and 4,108 guard-free functions. The inventory has 151 assembly slots (108,184 bytes) and 14 Game frames left for review. No host-port source change.
