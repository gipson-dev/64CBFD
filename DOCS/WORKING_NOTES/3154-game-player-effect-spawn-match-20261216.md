# 3154. Player sprite creation

On 2026-12-16, `func_15174690` replaced the zero-return placeholder in `conker/src/game/generated_1A1B40.c`. Both functions now match across the full 784-byte slice. The production recount reached **5,118 / 5,527 (92.60%)** overall and **4,445 / 4,854 (91.57%)** in Game. All 409 differences are in Game, with zero address drift. Another **133** matches reach 5,251, the first whole-function count at or above 95%.

## Caller and packet evidence

The five direct call sites are `0x15054490`, `0x1505AFAC`, `0x1505B758`, `0x1506DB18` and `0x1506DE58`. Four callers match. The second is inside `func_1505A9AC`, whose current body remains a placeholder. The tests use the original call windows and seed the divisor at the third site after its zero check.

The constructor keeps the nine signed word arguments declared in `functions.h`. The original reads the mode from the low byte of its big-endian argument slot. A plain cast alone produced a word load at instruction index 122 under IDO. Native builds use the numeric cast.

The water flag and the -10000.0 sentinel gate spawning. The sprite starts five units above the player and ten units behind their heading. Position variation uses signed remainders and the optional phase increment uses unsigned remainder. Keeping the first signed draw separate from the reused stack slot preserves IDO's overflow check and spill.

`func_15167D84` copies 56 bytes to particle offset 0x10. Callback 5 at `0x8008C9DC` points to the neighboring `func_15174920`, which advances the phase from offset 0x14 and uses offset 0x18 for the time-scaled alpha decrement. The packet sets the remaining lifetime separately to 512.

## Verification

- All 164 words match directly from C with 14 relocation sites, a 144-byte frame and no new word guards. The neighboring routine, data pools and patch ledger are unchanged. Raw, padded and original assembly objects agreed at five placements across 15 GNU links.
- Each form passed 162 direct cases and 90 caller-window cases. The latter execute the original particle factory with simulated allocation success and failure. Trigonometry, random draws and the byte copy were simulated. The checks include untouched packet bytes and detected all 57 tested instruction mutations.
- Native C passed 108 cases each at `-O0` and `-O2`, including nonzero upper mode bits. Both isolated and installed suites passed 345 tests. Shared checks fingerprinted 11,420 prior files.
- Both builds agreed with the independent assembly link and complete image prediction. Of 549 changed bytes, 487 were code and 62 were metadata. Eight symbol entries moved. The other 1,454 objects, 5,947 named functions and all 189,088 protected data bytes stayed fixed.
- The sampled PC-port scene has an empty definition. Its active build provenance remains unverified. No port changes or gameplay tests were made. Release artifacts and saves were left alone.

The production ELF SHA-256 is `ef1081a6a55bfa5e7ffbe7084ed2b783bbf764063999993433ab7e7009158509`. The private archive SHA-256 is `77b889ae9392383372d3b5b29e91a851d2b31d2aa257b9c10f4a57bc9f45843f`.

## Next

Check the table reference and interpolated vertex heights for `func_15182C5C`. The direct-call scan found no callers.
