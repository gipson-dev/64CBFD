# Note 3377 - Scene buffer update

The retail call at 0x15007E6C in `func_15007B3C` loads the word at 0x800BE9F0 in the delay slot. The restored function saves that argument without using it. The caller does not consume a result.

The first pass walks 0xA0-byte records. It sets state 3 for three callback cases, updates either the active matrix or the current vertices, and copies the results to the other buffer. The temporary callback is cleared before testing the vertex path. Each vertex preserves its ten trailing bytes. Notifications depend on the flags at offsets 0x6F and 0x4F. The second pass skips records with byte 0x6E equal to one and writes the surface and height outputs only when flag 0x20 is set.

## Verification

The 992-byte slot starts at ROM 0x31A74. The query's -10000.0f and 20000.0f bounds are adjacent retail literals. The Makefile binds compact .rodata for game_30E90 alone to D_800959D0. No word patches were added. The independent prediction accounts for the slot, the symbol size and four reordered linker symbols with stable addresses. Private Make and production agreed at SHA-256 `b07adf04001cf6b8b053306f8b6064d603f7493b5bc599bec2910ac0b8f01b35`. All 5,925 other named functions, 1,454 other objects and 189,088 protected data bytes stayed unchanged.

Retail and compiled guest code passed 336 cases covering both buffers, negative through positive counts, callback selection, vertex truncation, notifications and query gating. Native 32-bit C passed the same cases at -O0 and -O2. Guest execution visited 247 of 248 words. Word 190 is a duplicate load bypassed by both paths through the preceding branches. Tools commit `38680f16` checks the installed slot, constants and expected results. Graphics, copy and surface helpers were modeled. In-game rendering remains unverified.
