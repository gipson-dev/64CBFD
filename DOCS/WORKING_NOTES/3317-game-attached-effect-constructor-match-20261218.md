# 3317 — Attached effect construction

The 11-argument constructor in `conker/src/game_981E0.c` replaces a 12-byte placeholder. It returns the new actor. A missing matrix or a bone index of -1 selects the parent position. Otherwise the code uses a 64-byte matrix stride and converts fixed-point matrices when requested. The effect inherits two parent flag bits and receives its own velocity, heading, animation, scale and resource pointers.

The angle sum converts to an unsigned 32-bit value before narrowing to the two 16-bit fields. This preserves the low bits when a positive sum exceeds 65,535. The player loop includes the highest player index. Retail checks the last allocated slot, or the preceding word when the index is negative. As in retail, the constructor assumes an available actor slot and valid matrix and player indices.

All **197 words** came directly from IDO with a 160-byte frame and 16 relocation sites. No ledger changes were needed. All 327 other object functions stayed unchanged. Five paired link layouts passed. The current call at 0x150C8850 in `func_150C8730` and all eight outgoing calls match retail. Four more calls in `func_1507342C` exist only in retail at 0x15073534, 0x15073740, 0x150737B4 and 0x150738D0. They receive no matching credit here.

The 1,024 guest cases reached 176 of 197 words. They exercised matrix and parent-position paths, player indices from -1 to 3, allocation failures, and effect types 31, 66 and 72. The unvisited instructions handle the negative branch of unsigned halfword conversion and exceptional floating-point conversions. Native i386 GCC at -O0 and -O2 reproduced 208,896 bytes of observations. The fixture simulates helpers and tests finite nonnegative angle sums. Negative or exceptional inputs, visible effects and 64-bit portability remain unverified.

The prediction, isolated Make link and production ELF share SHA-256 `ea543cf239ea5e5e8889856307711617b487753ba80bde6b5a0fae04a0d6ffbe`. Two symbol table positions moved. All 5,947 other checked routine slots and 189,088 protected data bytes stayed unchanged. The full suite passed 764 tests.
