# Note 3365 - Visibility prefix tree and row cursors

The call at 0x150026A4 supplies width, row count, the bitstream and the codebook to `func_150183D0`. The decoder stores its arguments in the incoming argument slots and calls `func_15018500` at 0x15018408. This helper saves the return address in S4, allocates the prefix tree, reloads the codebook at SP+0x44 and builds six-byte nodes. The decoder then records a byte offset and remaining bit count before each row.

The [private C versions](3336-game-visibility-prefix-tree-private-20261219.md) used separate frames. The restored pair shares a single 56-byte frame. Six internal branch destinations retain their original addresses. The two fragments contain 76 and 114 instructions respectively. Two trailing padding words complete the 768 bytes at ROM 0x45880 through 0x45B7F. All bytes match without word guards.

The guest test exercised 1,024 valid inputs with a simulated allocator. It checked the argument slots, helper return address, stack pointer at both allocations, stack canary, S0 through S7, three globals, tree paths and row cursors. The input and output fixtures matched the earlier native test files byte for byte. Malformed streams, the real allocator and in-game behavior remain untested.

The isolated and production builds matched the predicted ELF SHA-256 `0f99486cb375569dec33ee9ccde5c48e9cc4dde3b9c65f59d22f2fba08f610d5`. All 5,927 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

The two assembly restorations earn no C matching credit. The recount gives 5,323 / 5,518 (96.47%) overall and 4,650 / 4,845 (95.98%) in Game.
