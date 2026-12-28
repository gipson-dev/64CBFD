# Game actor expiry timer - 2026-12-28

[updateActorExpiryTimer](../../conker/src/game/generated_6B320.c#L378) (func_1503EEC0) emits all 35 words and eight relocations directly under IDO -O2 -g3. Splitting the signed halfword load from the subtraction recovers the register schedule and removes the 19 guards from [Note 693](693-game-timer-expiry-callback-match-20261002.md).

The callback reads the timer after func_1503ECA0. Unsigned subtraction preserves MIPS wraparound. The timer stores only the low halfword, but the signed full result determines whether to release the actor. The existing s32 callback signature remains in place. Retail provides no meaningful return value and the tests discard it.

## Verification

- [The regression](../../scripts/verify-actor-expiry-timer.py) compares fresh IDO output, fitted object, ELF and US bytes. It checks both callback pointers at 0x80084448 and 0x8008444C.
- The retail and relocated MIPS streams each passed 910 cases across 26 actor slots. Helper stubs change the timer and ticks and overwrite volatile registers. Tests check the entire control array, release arguments and call order.
- SDK32 passed the same matrix at -O0, -O2 and -O3 with UBSan traps. Controls caught a truncated comparison, a missed zero and an incorrect release argument. The harness calls the callback directly with stubbed helpers. No hardware or gameplay test was performed.
- The independently predicted object and ELF were identical to production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
