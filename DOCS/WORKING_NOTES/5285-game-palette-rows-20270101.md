# Game palette selector traversal - 2027-01-01

[initializePaletteStateRows](../../conker/src/game_2DDF0.c#L16)
(`func_15000940`) now holds the preset index in a local and walks
the three selector bytes with a pointer to const data. It advances
after the first and second reads. The four output rows are unchanged.

Compared with [Note 4915](4915-game-palette-state-rows-20261229.md),
direct matches rose from 30 to 42 of 95 words. Words 12, 13, 22
through 25, 27 and 29 through 34 now match. Word 84 needs a register
guard for the final row pointer increment. The net change is 65 to
53 guards. The 40-byte frame and all 26 relocation bindings remain.

The [regression](../../scripts/verify-palette-state-rows.py) now checks
the exact set of direct words and each remaining guard. The symbolic
comparison preserved all 130 ordered accesses and 16 branch outcomes.
Raw and retail executions agreed in 304 guest cases and 48 caller
windows starting at 0x1500076C. The 32-bit native harness passed 2,168
cases and ten negative controls each at -O0, -O2 and -O3 with strict
aliasing and UBSan. The selector scale controls used the new pointer
expressions in the private harness.

All 1,475 production objects, ELF, map, binary and progress CSV stayed
byte-identical to bc0fd37bb. All 5,919 linked functions match.
The 67,108,864-byte US ROM passed SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
