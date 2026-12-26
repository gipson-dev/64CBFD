# Owner identity event handlers

`handleOwnerIdentitySlot16` (`func_15163FEC`) and `handleOwnerIdentitySlot17` (`func_15164134`) each emit all 53 words and three relocations directly with the retail 24-byte frame. This removes the 14 guards from [Note 2016](2016-game-owner-identity-event-pair-guarded-match-20261102.md).

The names identify the slots in the parent dispatcher?s registry at `D_8008B150`. Both handlers scope the replacement event to command `0x2D` and retain the first key through the first comparison. When both keys match, the second key and tag win. The two handlers still use distinct callback tables and selector offsets.

## Verification

- `scripts/verify-owner-identity-pair.py` checks the raw IDO slots, relocations and linked Game text and data. Retail and linked MIPS each passed 4,848 slot 16 cases and 12,120 slot 17 cases. These cover all command bytes, overlapping data, callback mutations, key priorities and both stack phases. The original dispatcher passed 1,680 cases through the registry.
- Native SDK32 passed 16,128 cases and rejected six negative controls at each of -O0, -O2 and -O3. Callback and release services are modeled. Gameplay remains untested.
- The private padded object, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The assembly audit retained 132 slots. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,955 of 5,246 direct matches. Across all sections 4,554 of 5,919 (76.94%) match without word guards. The other 1,365 C functions use 93,780 guard rows.
