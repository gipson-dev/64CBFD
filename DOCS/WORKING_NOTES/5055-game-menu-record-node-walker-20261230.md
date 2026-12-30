# Game menu record and node walker

IDO folds the two new jumps to adjacent labels. All 45 removed guard rows modified compiler output. Both functions still require guards.

| Function | Direct words and bindings | Guard rows | Frame |
| --- | ---: | ---: | ---: |
| [Submit menu record](../../conker/src/game/generated_20AE20.c#L1675) | 38 to 58 of 59 | 21 to 1 | 24 bytes |
| [Walk node range](../../conker/src/game_1944C0.c#L1024) | 79 to 104 of 124 | 45 to 20 | 88 bytes |

## Menu record

Separating the first switch case recovers the source and index registers. The last guard at byte offset 0x80 changes the jump table displacement from 0x58 in the compiler pool to 0x28 relative to jtbl_800AB994. All ten raw destination offsets matched the linked table at 0x800AB9BC. The call and delay slot at 0x151E0ABC matched retail.

The [Note 2014](2014-game-menu-record-submitter-guarded-match-20261102.md) oracle replayed 28 cases per stream across retail, raw with its table bound at the checked address, and fitted code. All 59 words were visited. SDK32 ran 168 cases per variant with seven negative controls at each of -O0, -O2 and -O3.

## Node range

The outer column loop now starts the row scan in its own block. The remaining guards cover register selection, instruction order and the end-of-array address. At offset 0x94 only the expected instruction changed. Its low relocation still references D_800DD190.

The [Note 2230](2230-game-node-range-walker-guarded-match-20261109.md) tests passed 1,858 cases per stream, 36 rebased runs and 360 caller executions across all three call sites. Word 75 was unvisited. SDK32 passed 1,206 cases and 12 controls per optimization level. Caller windows do not cover the full assembly parent.

## Build

Both menu compiler profiles and the walker preserved all other raw functions. The fitted objects and private ELF matched baseline. Production preserved all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions matched without drift. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence lives in conker/build/asm-5055-private. No retained assembly or host code changed.
