# Note 3420 - Trail emitter

## Behavior and reachability

The aligned retail pointer at ROM 0x2306EC references func_150C0C38. No aligned direct jump or JAL was found. The function accepts the owner in a0 and returns no consistent value. The owner layout agrees with allocation in func_150C0AC0 and child removal in func_150C1198.

The emitter follows the source or a supplied position, updates active children, and accumulates emission steps on horizontal movement. The speed and optional source-state gates can suppress new children. A successful allocation copies the owner pointer to child offset 0xA8 and transfers an entry from the free chain to the active chain. Failed attempts still consume a step. Expiry or a stale source triggers removal.

## Byte comparison

The retail slot spans ROM 0xEE0E8 through 0xEE647. IDO produced the 264-byte frame and all 344 words. Of those, 325 match directly. Nineteen expected-word guards exchange independent sentinel and emission initializers, reuse the positive zero in f2 for four adjacent stores and move the saved entry offset from stack slot 92 to unused slot 96 across memcpy. The first flip draw controls bit 0x80 and the second controls bit 0x40. GCC sequences them explicitly.

Tools commit `95786266` checks 768 cases. The original C output and guarded MIPS image passed with mocked helpers. The allocator copies 112 descriptor bytes. Tests compare the initialized ranges 0 through 91 and 96 through 101. Freestanding 32-bit GCC passed at -O0 and -O2. All 34 linked regression tests passed. Live gameplay and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `8185b4a7ee91e131e40ebc9c4b5d8d1aca0b59bf036e1d4948bf2c0adf805ef7`. No symbols reordered. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,372 / 5,513 (97.44%). Game 4,699 / 4,840 (97.09%). All 141 remaining differences are in Game with zero address drift.
