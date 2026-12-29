# Game slot state transfer direct match

[transferSlotState](../../conker/src/game/generated_B3020.c#L4015) (func_1508E89C) emits all 189 instructions and 26 relocations directly with its 80-byte frame. All 11 guards from [Note 4851](4851-game-slot-state-transfer-20261229.md) are gone.

Setting D_800D18A2 before clearing the destination bit in D_800D18A0 lets IDO schedule the OR ahead of the first store. The two unsigned halfwords are separate nonvolatile objects with no intervening calls. Declaring destination before linkedSlot and scoping scriptOffset to the successful script lookup recover the later actor address schedule and stack homes. Both normal and no-unroll builds preserved the other 69 raw functions and bindings.

The [regression](../../scripts/verify-slot-state-transfer.py) requires direct equality and rejects any remaining ledger row. At two stack alignments, 950 guest cases reached 185 of 189 words. Additional checks covered 46 guest boundary cases, 844 modeled access cuts and 16 three-word caller windows. Providers are modeled and the caller uses a synthetic stop. Native tests passed 950 cases each at -O0, -O2 and -O2 with undefined behavior checks. Three mutations failed as expected.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
