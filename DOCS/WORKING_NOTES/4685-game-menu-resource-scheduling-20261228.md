# Game menu resource scheduling - 2026-12-28

[initializeMenuResources](../../conker/src/game/generated_215960.c#L2026) (func_151EDF4C) now walks records with a separate zero-based index alongside resource IDs 0x1C5 through 0x1E2. Moving the resource ID declaration restores its private stack slot. The other-mode constant is loop invariant. The 0xEF handler computes its flag update before publishing word 1 and then word 0. Reversing the two volatile stores was rejected.

The change removes 60 of the 72 guards in [Note 2890](2890-game-menu-resource-initializer-guarded-match-20261205.md). Five bind fixed KSEG0 vertex addresses. After binding, 135 of 142 words match directly. Word 41 reuses the saved constant one. Words 106, 107, 124, 126, 127 and 128 select different temporary registers for the flags and header stores. No new guard sites were added. The frame stays at 112 bytes.

## Verification

- Run `python3 -B scripts/verify-menu-resource-scheduling.py` under Linux with the US image and production build. The verifier recompiles the installed source, checks all 12 raw and fitted guard values and relocations, and compares the bound function and linked ELF with retail.
- All 142 words executed in 74 guest cases per stream across retail, raw and fitted code. Tests covered allocation failure and 30-resource success paths with 61 calls, including callbacks that change the live table. The 11-word selector window passed 370 cases per stream. The full parent and gameplay were outside this test.
- Retail and fitted code agreed at 154 first-access cuts, 154 sparse-memory cases and six additional alias and alignment probes. The raw routine was checked for observable behavior on valid inputs.
- The SDK32 harness passed 100 cases per profile at -O0, -O2, -O3 and -O2 with LTO. The negative controls include a stale command pointer after texture loading.
- Recompiling 117c5ec85 confirmed that the other 26 raw functions in this file kept their bytes and bindings. All 762 native aliases are distinct. Existing duplicate Make recipes and the native return warning in func_1519E8F8 remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The assembly inventory retains 132 entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
