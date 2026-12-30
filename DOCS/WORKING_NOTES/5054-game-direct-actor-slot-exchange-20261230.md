# Direct actor slot exchange

[exchangeActorSlots](../../conker/src/game_83300.c#L4416) now emits all 177 words and 15 relocations directly. The 888-byte frame and caller at 0x1508EA84 remain unchanged.

IDO folds a named jump immediately after computing both physical slot indices. This recovers the saved IDs and camera register assignments described in [Note 4395](4395-game-actor-slot-exchange-guards-20261226.md). Skipping the two exchanged slots with an early continue before checking interaction state recovers the final four words of loop setup and use. The loop still repairs one-based references in the other 23 slots. No patch rows remain for func_15062800.

## Verification

- The [actor exchange verifier](../../scripts/verify-game-actor-slot-exchange.py) now requires zero guard rows, identical raw and fitted instructions and bindings, all 16 slot accesses, and equality with the retail body and linked caller window.
- The guest replay compared retail, raw and fitted code for all 600 ordered pairs of distinct slots. It executed the original bcopy and intercepted five helpers. Actor records, cameras, attachments and helper calls matched the model.
- SDK32 replay checked the 600 pairs at each of -O0, -O2 and -O3. Each profile rejected mutations of the loop bound, reverse-link threshold and target comparison. This does not establish live gameplay behavior.
- The private build used the assembly processor, the three literal providers and the production padder. The other 90 raw symbols retained their instructions and relocations. The fitted object and private ELF matched baseline. Existing IDO pointer/integer warnings at lines 189 and 2352 are unrelated.
- Production preserved all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions matched without drift. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence lives in conker/build/asm-5054-private. No retained assembly or host code changed.
