# Game menu selection reset - 2026-12-28

[resetMenuSelections](../../conker/src/game_33990.c#L529) (func_15007778) emits 30 of 44 words and their bindings directly. This removes nine guards from [Note 1733](1733-menu-selection-reset-match-20261026.md) without adding offsets. Two alignment words follow the body.

Testing the continuation explicitly recovers the signed comparison against 27. Each byte write still reloads the indirect buffer pointer, including when a write changes the pointer itself. Computing the end of the nine-byte buffer before initializing the cursor recovers the register assignment for the second loop. The 14 remaining guards cover two initialization words, three cursor and end address words and nine words for the final four signed sentinels. The source retains the one-past-end pointer within the array.

## Verification

- Run `PYTHONPATH=. python3 -B scripts/verify-menu-selection-reset.py` in WSL with the production build and US image. Fresh IDO output plus the 14 guards matches the fitted object, including relocation targets. The linked slot and the original caller window match the US image.
- All 512 guest cases reached the expected memory state. Together they covered all 44 body words. Another 936 alias cases covered 117 pointers and 96 expected unmapped-pointer faults. The fitted and original bodies matched through 304 forced access cuts. The caller window passed 3,072 cases with 24 actual calls and modeled providers. This does not cover full menu gameplay.
- SDK32 with UBSan passed 256 cases per profile at -O0, -O2 and -O3 and rejected eight mutations. The native probe verified 775 distinct aliases and the reset definition. Unrelated legacy warnings were allowed in the full owner probe. Duplicate Make recipes remain.
- Both raw compiler profiles retained the other 17 functions and their relocations against e2f3e7f4f.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
