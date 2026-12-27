# Game actor water transition

[updateActorWaterState](../../conker/src/game/generated_10CCD0.c#L8) (`func_150DF820`) now emits all 38 words and five relocation sites directly. This retires all 16 guard rows from [Note 723](723-game-actor-water-state-flag-transition-match-20261002.md).

Direct compound assignments to the actor flag field reproduce all intermediate stores in IDO. The old temporary and volatile casts are gone. The attached actor's water byte selects whether to restore 0x1010, clear bit 2 and write 750.0f. On the dry path only an exact 750.0f comparison causes state 3 and a call to func_15124B18. The two float references remain separate.

## Verification

Run `python3 -B scripts/verify-actor-water-transition.py` after building. The verifier checks the raw IDO object and all five relocations, binds them using the production ELF and compares the complete 160-byte retail slot including eight bytes of padding. It checks the callback pointer at 0x22E154. The dispatcher was not executed.

- Private and installed tests each passed 768 MIPS cases. The verifier checks ordered actor stores, the full 0x400-byte actor window, stack restoration and the argument and timing of the helper call. A stub records a0 after a leading nop because the emulator reported the first instruction of the call target twice. The original downstream helper was not executed.
- Native SDK32 tests passed 1,024 cases per optimization level at -O0, -O2 and -O3 with UBSan. Four negative controls were detected. Native checks cover final state and helper behavior. Only the MIPS tests require intermediate stores. No gameplay or hardware tests ran.

Focused Make preserved the complete object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,671 guard rows remain across 996 Game, 57 Init and one Debugger function.
