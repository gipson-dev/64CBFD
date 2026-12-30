# Game angular channel schedule

[updateActorAngularChannel](../../conker/src/game/generated_142560.c#L2705) (func_1511B51C) selects a target angle, damps motion near the endpoints and updates a one-based channel. IDO folds a jump to the zero-target assignment. Words at offsets 0x28, 0x2C, 0x34, 0x38, 0x44 and 0x48 now match directly. The function still requires 124 of its original 130 guards.

## Verification

- Ran the retail caller from 0x150BF760 through the return from the call at 0x150BF794. The raw, assembled and retail streams produced identical actor bytes and calls in 2,304 cases each, with the original angle helper and modeled channel callbacks.
- [Native tests](../../tools/tests/test_game_angular_channel.py) passed five calls at each of -O0, -O2 and -O3. The sibling PC port uses separate recompiled code. No runtime gameplay claim is made.
- The other 80 functions in the primary object were unchanged. The private padded object and ELF matched the baseline. The production rebuild preserved 1,475 object hashes, ELF, map, binary and progress CSV.
- All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
