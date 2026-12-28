# Game texture tile scan - 2026-12-28

[findTextureTileRun](../../conker/src/game/generated_1C2C60.c#L113) (func_15195868) emits 50 of 71 words directly under IDO -O2 -g3. This removes seven guards from [Note 2136](2136-game-texture-tile-scanner-match-20261106.md) without adding offsets. The remaining 21 words cover scratch registers and equality operand order. The eight-byte frame, saved s0, and both D_800B0E58 relocations are unchanged.

Reading the second word at byte offset four of each eight-byte command before comparing it to the resource table restores the retail register assignments for both addresses and the payload comparison. This keeps word alignment and avoids requiring alignment for a Gfx union. The wildcard still reads the resource table. The scanner counts tile pairs and still reads the second opcode even if the first fails.

## Verification

- Run `PYTHONPATH=. python3 -B scripts/verify-texture-tile-scan.py` under WSL with the production build and US image. The verifier derives the fitted bytes from fresh IDO output and checks the ledger and linked slot. Register equality across 78 instruction contexts converged in 103 transfers, including annulled delays.
- All 636 guest cases per body, 145 fault prefixes, 144 cases across both caller windows and 108 rebase cases per body passed. Six GNU links covered three layouts. SDK32 with UBSan passed 12,288 cases per profile at -O0, -O2 and -O3 and caught eight negative controls. Native cases use finite valid streams. Fault order and sparse indices are guest checks.
- Requalified the literal binding manifest after checking that only the scanner changed in the raw text. The other 68 functions retained their bytes and relocations against c31a6db13. The native probe verified 774 distinct aliases and the scanner definition. The full owner needed warnings downgraded for unrelated legacy code, including an undeclared allocate_memory. Duplicate Make recipes remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
