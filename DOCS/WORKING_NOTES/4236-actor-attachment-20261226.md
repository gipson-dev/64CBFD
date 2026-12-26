# Actor attachment update

Game `updateActorAttachment` (`func_1502F264`) emits all 89 words and four relocations directly from C. This retires the 89 rows from [Note 1213](1213-game-actor-attachment-updater-byte-match-20261010.md). Of those rows, 29 changed words and 60 checked dependencies.

The local attachment layout names the one-based predecessor, joint index and matrix table. Reading the predecessor and joint through typed fields gives IDO the retail operand order for both address calculations. Copying the angle directly preserves the register allocation for the rest of the function. The two writes to the same angle bracket a pair of float copies. The last byte loop rereads its inclusive limit after each store.

## Verification

- `python3 -B scripts/verify-actor-attachment.py` compares the raw, padded, linked and original assembly results with 356 bytes at ROM 0x5C714. All 88 reachable words ran in 14,106 guest cases. Word 28 was checked by byte comparison.
- The guest tests passed 115 overlap cases, 1,428 fault prefixes, 240 relocation cases across four layouts and 320 connected dispatcher cases. Other callbacks are modeled. Synthetic tests of all 256 predecessor bytes do not establish valid gameplay indices.
- Native 32-bit tests passed 319,488 cases per optimization level at -O0, -O2 and -O3, plus a decreasing-limit alias case at each level. Three negative controls failed as expected at -O2.
- The production rebuild preserved all 1,475 object hashes, the ELF, map, binary and progress rows. The linked recount matched 5,919 of 5,919 C functions with zero drift. All 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,985 of 5,246 direct matches (75.96%). Overall, 4,587 of 5,919 match directly (77.50%). The 1,332 guarded functions use 93,355 rows.
