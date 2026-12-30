# Game player status row scheduling

[drawPlayerStatusRows](../../conker/src/game/generated_215960.c#L421)
is the native name for `func_151E966C`. The renderer now indexes the
cached life counts by player and calculates the color address after the pipe
sync. Initializing the box counter after the X coordinate and advancing it
after the rectangle call restores the retail loop schedule. Adding one
to the second texture identifier after the address conversion recovers
the separate immediate addition.

Compared with [Note 368](368-game-player-status-row-renderer-byte-match-20260928.md),
direct matches increased from 311 to 422 of 427 instructions. The frame
remains 256 bytes. All 32 relocation sites match. The five remaining guards
reorder three independent loads at words 245?247 and two additions at
250?251. All five instructions already occur in the raw code.

The [verification script](../../scripts/verify-player-status-rows.py)
checks both callers, the guard groups and the linked slot. Raw and retail
MIPS executions agreed across 1,080 cases on display commands, helper
arguments, returned cursor and cached counts. Cases cover zero to four rows,
hidden players, selected rows and failed texture loads. The private 32-bit
SDK harness matched the retail results at -O0 and -O2 and rejected inverted
selection logic at both levels. All three multiplayer panel tests passed.
The fixtures simulate helpers and do not establish visual gameplay behavior.

The other 26 functions stayed unchanged. The focused production rebuild
preserved all 1,475 object hashes, the ELF, map, binary and progress CSV.
All 5,919 converted functions match at link time. The 67,108,864-byte US ROM
passed with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
