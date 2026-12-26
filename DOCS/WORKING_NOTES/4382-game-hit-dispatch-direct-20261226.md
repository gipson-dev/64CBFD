# Actor hit dispatch matches directly from C

func_1505D024, now named dispatchActorHit, takes the target actor, hit command, heading and source slot. It checks the global disable byte, immunity, stun and health before changing the source and heading globals. The low byte selects a response. Bit 16 requests the active actor's table. Bit 19 selects the rule handler and its return value. The other path applies a response and returns the target slot bit.

Subtracting pointers within the 26-entry D_800CC2D0 actor array lets IDO reuse the live target pointer in the call. A named responseIndex replaces the unused padding local. The health override tests bit 20 directly, avoiding a signed left shift. The original 64-byte frame, 104 instructions and 23 relocation sites match without any guards.

Run python3 -B scripts/verify-game-hit-dispatch.py under WSL with Unicorn. The verifier checks the raw compiler output, linked function and 29 direct call windows from the Game image. It runs 256 prepared cases per window with each original delay slot. Slot 25 shares the hit source address, so its heading at offset 0x7A is also D_800D1296. The fixture accounts for that shared address.

The 7,424 cases cover the gate flags, source encoding, heading stores, handler arguments and returns. Native 32-bit C with trapping UBSan reproduced the results at -O0, -O2 and -O3. At -O2 the checks rejected mutations of the health override, response index and source slot encoding. The three helpers are simulated. The test does not execute entire callers or live gameplay.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,784 guard rows remain across 1,167 functions, including 1,109 Game, 57 Init and one Debugger function.
