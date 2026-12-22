# Player overlay fade - 2026-12-22

## Game slice 1AC2F0

func_15182670 was the last assembly include in this translation unit. The four retail calls at 0x150B67C0, 0x150D6718, 0x15194F20 and 0x151DC8A4 belong to func_150B6754, func_150D66A4, func_15194EA8 and func_151DC6A0 respectively.

Positive signed durations produce an eight-byte overlay request. The routine stores RGB, intensity, player and the integer quotient of intensity divided by duration. Byte 5 retains its original stack value. The volatile parameter preserves the repeated halfword loads. The seventh argument to func_15149130 is the payload size under the existing pointer-typed declaration. A failed allocation skips the copy. The adjacent updater multiplies the remaining time by the step, and the renderer filters by player.

## Verification

All 54 instructions matched with two call relocations and no guards. MIPS tests ran the original memcpy with controlled allocation success and failure, comparing the full 64-byte destination in 5,120 cases. Native tests covered all signed halfword durations and both allocator outcomes at two optimization levels, passing 262,144 calls and rejecting 16 mutations.

Make preserved all 1,475 production object hashes, the map, ELF, guard CSV and 189,088 protected bytes. The linked recount reached 5,606/5,606 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port claim.
