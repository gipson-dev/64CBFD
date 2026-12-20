# Type-4 quad callback dispatch - 2026-12-20

Tools `08110e67` extends the [quad study](../../tools/tests/test_game_quad_15166268_study.py). Both constructors in generated_193430.c request type 4 and 0xA8 bytes. The descriptor at 0x8008B4A8 + 4 * 0x34 contains func_15166268 at offset 8 and selects the budget-checked path with byte 1 at offset 0x30. The descriptor and the 0x138-byte caller slice beginning at 0x151677A8 match the current ELF and retail image.

In func_151674F8 the jalr at 0x151677F8 passes the current display-list cursor, the record pointer and the sign-extended low half of s6. The study now uses s16 for the unused third argument. IDO emitted identical bytes for s32, s16 and u16, so the signed width follows caller behavior and the original source declaration remains unknown.

The owner, test_z_dispatch and test_z_guest checks passed. The new test enters the retail list walk with controlled live-in registers and stops at 0x151678E0. Two vertex banks, four argument boundaries and five command budgets produce 40 lists and 160 callback entries per implementation. Each list includes a dead record. The test checks callback arguments, cursor advancement and rollback, overflow, list unwinding and all emitted bytes and records. The 69,632 direct cases still agree. This covers the caller slice only.

The [285/404 draft](3482-game-quad-cosine-delay-slots-20261220.md) remains the baseline. A counted-loop variant matched a 70-word suffix after a four-word displacement but used 408 words. Coefficient arrays, updated rotation order and compiler profile trials did not improve the accepted layout. The remaining target is the pair of invariant loads at words 239 and 240. No production credit.
