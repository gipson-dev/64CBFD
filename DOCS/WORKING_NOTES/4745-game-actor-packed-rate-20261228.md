# Game actor packed rate - 2026-12-28

[updateActorPackedRate](../../conker/src/game_A28B0.c#L742)
(func_15077404) reads the actor's packed value before combining the
two rate bytes. Unsigned multiplication and addition preserve the low
bits even when the signed product would overflow. The signed halfword
conversion precedes the negative clamp. Zero mode replaces only byte
0x246. Active mode writes that byte with bit seven set and the low byte
at 0x249.

The new order retires 30 of the 33 guards in
[Note 543](543-game-packed-byte-rate-update-match-20260930.md).
IDO emits 43 instructions with 14 bindings and no frame. The three
guards at +0x10, +0x90 and +0x94 adjust the zero-mode branch and move
the low-byte store ahead of the return, restoring the empty delay slot.
One inserted word remains in the 44-word retail slot.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-actor-packed-rate.py`
in the configured Linux environment. The test checks the original opcode
0x22 registration, 29-word dispatcher window, guard preimages, relocation
offsets and linked instructions. Both raw and fitted code passed 4,096
dispatcher cases comparing the complete actor record and script advance.
SDK32 passed 65,536 cases and detected four source mutations at each of
-O0, -O2 and -O3. These checks cover arithmetic and dispatch, not gameplay.

All 209 other raw functions retained their bytes and bindings. The native
alias check passed. Existing unrelated pointer and Make warnings remain.
The independently fitted object and ELF matched the previous build byte
for byte. Production preserved 1,475 object hashes, 20,292 symbols, map,
binary and progress CSV. All 5,919 linked functions match without drift.
The assembly audit retained 132 entries. The complete 67,108,864-byte
US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
