# Coordinate query output pointer - 2026-12-24

In [generated_13BB20.c](../../conker/src/game/generated_13BB20.c), declaring value between intX and intZ gives func_1510F648 the retail output address SP+0x28 in its 48-byte frame. The statements, signature and caller contracts are unchanged. The compiler now forms the original pointer at +0x2C and loads the output directly at +0x70 and +0x90. This removes three of seven guards from the match recorded in Note 1842.

The two coordinate spills still use SP+0x1C and SP+0x18 in the raw object. Four guards at +0x5C, +0x64, +0x84 and +0x88 move both store/load pairs up four bytes. The raw object matches 50 of 54 words after binding. The padded 14-function owner is byte-identical.

Run `python3 -B scripts/verify-coordinate-query.py` from the built US checkout in WSL. The test compiles the current source with the owner flags and checks the padded body against the US reference. All 2,592 guest cases passed with all 54 words covered. Calls including the output pointer match literally. Only the two private coordinate slots are mapped in the memory trace. The native 32-bit fixture models the first height element as a scalar. It passed at -O0, -O2 and -O3 with undefined-behavior traps and rejected eight mutations at each setting. These tests use controlled helpers.

Production preserved all 1,475 object hashes, the ELF, map, progress files, extracted image and 189,088 protected bytes. All 5,916 C slots match. The complete 67,108,864-byte US ROM passed SHA-1 verification against `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The ledger has 96,831 rows across 1,630 functions. Guard-free C remains at 4,286 of 5,916 (72.45%). Game remains at 5,243 of 5,330.
