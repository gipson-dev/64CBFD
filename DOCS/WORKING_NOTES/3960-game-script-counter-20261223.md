# Script counter command 0xC0 - 2026-12-23

func_1507BC14 loads the four script operand bytes into D_800D1890 through D_800D1893 and calls D_80086730[0xC0] through jalr at 0x1507BD60. The word at 0x80086A30 points to func_15079B30. The caller advances the script cursor by five and ignores v0. The owner now declares the same void(void) signature as the callback table. The assembly body remains in place.

The first switch at 0x8009A19C has 11 entries for fields 1 through 11. Fields 4 and 5 share the script-change case. Fields 1 through 3 write a pointer to actor + 0x2E4, 0x2E8 or 0x2EC at sp+0x28. The second switch at 0x8009A1C8 has seven operations for assignment, unit changes, frame delta and signed global delta. The 18 entries reach 17 distinct destinations. The inventory verifier now pins both tables and the command address. Independent one-word mutations of each of the 19 pointers were rejected.

## Why this frame remains under review

Field 0 or a field above 11 branches directly to 0x15079BE8. The load at 0x15079BF0 reads the counter destination without a write in this invocation. The 48-byte frame places this word eight bytes below the caller's stack pointer. For operations 0 through 6 it determines the write destination. An operation above 6 exits without a counter write.

Run `python3 -B scripts/verify-15079b30-script.py` with Unicorn. The test starts at 0x1507BCD0 in the actual loop, hooks the three external helpers and stops after the final cursor advance. Retail and linked images passed 240 cases each. These include 96 counter and resolver combinations, 24 special field checks and 120 out-of-range cases. Two different seeded destinations received the expected updates. A preceding valid command in the real loop selected each of the three counters in turn, and the out-of-range command reused that destination.

These are synthetic script bytes. No gameplay occurrence of out-of-range fields has been established. The fallback entries at 0x80086A88 for IDs 1 and 250 both point to 0x8009A120. Resource-specific script tables can override the fallback. Before converting this function, establish valid field and operation combinations across the resource-specific script inputs or preserve the stack behavior explicitly. An uninitialized C pointer would introduce undefined behavior.

## Verification and next candidate

Private and production owner builds preserved every byte of the original object. All 1,475 objects, ELF, map, binaries, progress and 189,088 protected bytes passed. US ROM reproduction returned 67,108,864 bytes at SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. All 5,894 converted routines match. Of 157 assembly routines, 21 Game frames remain in the initial review queue. No conversion or guard count change.

Next inspect func_151A5170 through func_151A5130. The dispatcher selects D_8008F900[0] when the byte at a1+0x14 is zero. It sign-extends a2 before jalr at 0x151A5158. The callee writes graphics commands through a0 and leaves the final func_15142FBC result in v0. Verify return consumption before assigning a C return type.
