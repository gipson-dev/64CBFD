# Game actor packed rate

[updateActorPackedRate](../../conker/src/game_A28B0.c#L743) now emits
all 44 words and 14 bindings directly. The active path explicitly jumps
to its return after writing byte 0x249. IDO folds that jump away, keeps
the store at +0x90 and emits the return with an empty delay slot. The
zero-mode branch now reaches the high-byte replacement at +0x9C.
This removes the final three guards from [Note 4745](4745-game-actor-packed-rate-20261228.md).
The halfword wrap and negative clamp are unchanged.

## Verification

[verify-actor-packed-rate.py](../../scripts/verify-actor-packed-rate.py)
requires equal compiler and fitted bytes and bindings, an empty guard
list and retail bytes after linking. Both versions passed 4,096 cases
through the opcode 0x22 dispatcher. Native SDK32 tests passed 65,536
cases each at -O0, -O2 and -O3. All profiles rejected four controls.
No gameplay test ran.

The primary compiler input preserved its other 209 functions and their
relocations. The private padded object and ELF matched baseline. Focused
Make preserved all 1,475 production object hashes, ELF, map, binary and
progress CSV. All 5,919 converted functions matched with zero drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
