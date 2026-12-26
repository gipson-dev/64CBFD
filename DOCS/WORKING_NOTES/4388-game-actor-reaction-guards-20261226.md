# Actor reaction sequence and stack layout

`func_1505E874` (`advanceActorReaction`) now uses one signed counter to scan to the last reaction step, then reuses it for the zero-extended animation ID. The death reason is local to the branch that needs it. Moving the key declaration and shortening these lifetimes recovered the stack offsets and rumble arguments. The slot argument remains signed 32-bit, superseding the earlier description in [Note 3903](3903-game-reaction-sequence-20261223.md). The compiler profile and 112-byte frame are unchanged.

This removes 21 of 38 guards. Fourteen register substitutions, one commuted address addition and two jump-table bindings remain. The routine still counts as guarded.

Run `python3 -B scripts/verify-game-actor-reaction.py` under WSL to check fresh IDO output, the remaining guards, all 304 linked words, 18 relocation sites and 59 switch destinations against the production build and retail data.

Separate private guest tests compared retail, raw and fitted code over 1,200 cases per implementation across six caller windows. They covered all 256 key values and intercepted eight helpers. The windows include the original call and delay slot, without exercising full parent functions. Native 32-bit tests passed 1,200 cases at each of -O0, -O2 and -O3. Each profile rejected changes to the death reason, duration threshold, zero-rate check and sound ID.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,734 guard rows remain across 1,165 functions, including 1,107 Game, 57 Init and one Debugger function.
