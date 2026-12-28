# Timed attachment trail scheduling - 2026-12-28

[updateTimedAttachmentTrails](../../conker/src/game/generated_1228D0.c#L554) (func_150F64DC) now emits 216 of 221 words at their retail positions. The callback retains the 200-byte frame and 19 relocation sites. Eight of the 13 guards from [Note 3176](3176-game-timed-attachment-trails-match-20261217.md) are gone.

Inlining the duration draw on IDO restores the state pointer spill at sp+0x84 and the three integer draw registers. The host path sequences duration before spread explicitly. Both retain the alpha, heading, pitch, duration and spread order.

Five guards remain at words 70 through 74. The owner reload and the high half of the point address move across the signed count calculation. Reordering declarations and changing the count expression did not recover that schedule.

## Verification

- Run python3 -B -m unittest -v tools.tests.test_game_timed_attachment_trails in WSL with tools 12ba95d1. Fresh IDO output and the linked image each passed 1,259 cases. The test verifies the exact five-word permutation including relocations. Each SDK32 profile (-O0, -O2 and -O3) passed 174 cases. Reversing the two draws failed as expected.
- Surface effect and ground contact regression checks passed. Helpers were modeled. No live gameplay or hardware testing was performed.
- All 22 neighboring functions retained their raw code and bindings. The focused production build retained all 1,475 object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV. Existing pointer and integer warnings elsewhere in the unit remain.
- All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The complete 67,108,864-byte US ROM reproduced with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The ledger now contains 82,423 rows across 955 routines (899 Game, 55 Init and one Debugger). The guard-free count stays at 4,964.
