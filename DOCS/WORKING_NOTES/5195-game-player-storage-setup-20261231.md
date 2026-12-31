# Game player storage setup - 2026-12-31

[setupPlayerStorage](../../conker/src/game_32740.c#L182) (func_15005290)
now emits 130 of 141 words directly, up from 120. The IDO-only labels
separate buffer allocation from cursor initialization and the flag clear
from the two cursor increments. Advancing the byte offset first leaves
both unsigned values ready for the next iteration. The live loop bound
and final allocation count are still read after the intervening calls.

The [regression](../../scripts/verify-player-storage-setup.py) checks
four words selecting the saved register for the buffer table, six
words scheduling pointer loads and cursor initialization, and one
commutative record address addition. It verifies 32 relocation sites,
the 112-byte frame through the complete linked slot, and the caller at
0x15007EE0. Both other raw functions and data sections were unchanged.

The private N294 replay used fresh raw and fitted objects with the
frozen retail function. All 224 setup cases and 74 connected caller
cases passed per stream. Coverage included all 141 setup words, 11
allocator wrapper words, 426 caller words and 23 of 24 words in the
following callee. The private native initializer stub was adapted from
s32 to the current void declaration. SDK32 passed 1,024 cases each at
-O0, -O2 and -O3. Ten native and two caller mutations were detected.
Resource loading and record initialization were modeled. The historical
fixture remains pinned to its original source. No gameplay test ran.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without address drift.
The ledger contains 66,298 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
