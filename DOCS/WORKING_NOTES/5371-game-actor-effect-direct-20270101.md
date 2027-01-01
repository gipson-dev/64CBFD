# Game actor effect handle direct match

For func_1502C1A4, placing the actor base assignment and do-loop header
on one source line gives IDO the retail order for the four low-half
address calculations at offsets 0x3C through 0x48. This preserves the
loop and the separate result-store boundary from [Note 5040](5040-game-effect-handle-scheduling-20261230.md).
All 119 words and 14 relocations now match without guards.

The private replay used the current actor effect handle guest and native
fixtures with the candidate source. The 2,840 guest cases covered retail,
raw, fitted and production code for 11,360 executions. All four streams
visited 118 words. The caller window passed 16 executions and the fault
prefix checks passed 1,626. The SDK32 replay passed 8,520 executions at
-O0, -O2 and -O3 plus nine negative controls. Providers are modeled.
Gameplay was not tested.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, code image and progress CSV.
All 5,919 linked functions match. The 67,108,864-byte US ROM retains
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Game has 4,535 guard-free functions and 60,561 guard rows. The US ledger
has 66,824 rows. Guard-free C reaches 5,164 / 5,919 (87.24%).
Private evidence is in conker/build/asm-5376-private.
