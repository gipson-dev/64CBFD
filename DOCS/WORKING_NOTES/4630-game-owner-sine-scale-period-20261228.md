# Game owner sine scale period - 2026-12-28

[updateOwnerSineScale](../../conker/src/game/generated_1E34C0.c#L109) (func_151B6254) uses the retail single-precision period 6.2831855f. Its bits are 0x40C90FDB at D_800AA454 and US code-image offset 0x24EF14. Make checks the pool and both references before binding. This assumes the retail period at entry. The rate and gain remain separate reads, including the gain reload after sinf.

The literal restores the first three scheduled words from [Note 1808](1808-owner-sine-scale-match-20261029.md). The compiler emits 47 words with a 40-byte frame. Two guards at +0xA4 and +0xA8 move the final scale store ahead of the call to func_15133894 and insert the empty delay slot. The three alignment words are separate. This remains a guarded function.

## Verification

Run [verify-owner-sine-scale.py](../../scripts/verify-owner-sine-scale.py) in WSL after building the US image.

- Checked the fresh compiler body, all ten bindings, the 51-word linked slot and the callback table. The adjacent constructor retained its code and relocations.
- All 48 retail instructions were reached in 1,584 guest cases. The slot-six dispatcher passed 32 cases and the connected helpers passed 432. The fitted code matched 94 fault prefixes. Geometry and event providers were modeled at their boundaries.
- Native 32-bit tests passed 2,160 cases per profile at -O0, -O2 and -O3 with trapping UBSan and eight mutation controls. No hardware or gameplay test ran.
- Focused Make preserved all 1,475 production objects, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. Independent US ROM reproduction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,162 to 83,159 rows across 973 guarded functions (917 Game, 55 Init and one Debugger). Functions without guards remain at 4,329 of 5,246 Game (82.52%) and 4,946 of 5,919 overall (83.56%).
