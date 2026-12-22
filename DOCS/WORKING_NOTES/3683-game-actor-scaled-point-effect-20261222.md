# Actor-scaled point effect - 2026-12-22

## Game slice 133190

The four direct calls to func_15107B78 are at 0x15028D70, 0x150B575C, 0x150E025C and 0x150FD654 in func_150265CC, func_150B54A8, func_150DFEFC and func_150FD514 respectively. The function takes an actor, signed yaw and pitch, a slot byte and context.

Without an attachment at offset 0x1D4 the function returns immediately. Otherwise func_1515C244 supplies the origin and radius, then func_15143794 converts the two angles to an offset. Only the vertical offset uses the actor's scale at 0xF0. The translated point goes to func_151C329C with the original slot and context.

## Verification

All 41 instructions matched with three relocations and no guards. The private padded object preserved the D_800A2420 read-only data binding. The 6,144 MIPS cases executed the real origin, angle and trigonometric helpers with controlled submission. They checked actor IDs on both sides of 0xBB, all 256 slot values, three scales, attachment presence and all 472 actor bytes. Native tests covered all signed yaw values and both attachment paths. Two builds passed 262,144 calls and rejected 16 mutations. The two unrelated pointer/integer warnings at calls to func_1510761C were identical before and after the conversion.

Make preserved all 1,475 production object hashes, the map, ELF, guard CSV and 189,088 protected bytes. The linked recount reached 5,617/5,617 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port claim.

## Open emitter work

The private func_151A26EC candidate in slice 1CC440 has the retail 157-word length. Eighteen words remain different in temporary register selection after the second flip draw, starting at byte offset 0x1D4. Keep the two overlapping eight-byte payload copies and the original random order. No matching credit was taken.
