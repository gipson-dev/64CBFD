# Actor colored effect constructor

## Calling convention and behavior

`func_151026BC` calls `func_15100600` at 0x151027D0 (ROM 0x12FC80) with the actor, two vectors, variant, lifetime, RGB, four float parameters, alternate mode, channel and context. The return word holds the parent pointer or zero. Both previous placeholder definitions now share one C implementation.

A lifetime of -1 selects 300 frames with the timed bit clear. An actor with a camera supplies its camera index and requests sound 0x4D0 before allocation. On success the parent receives 0x94 bytes of state at +0x110. Each of the five dependent allocations can fail independently. The particle and glow each consume two random draws in order for bits 0x40 and 0x80.

## Matching and verification

Primary IDO emits 676 words with a 936-byte frame. Of these, 409 words already match at their original positions. The 211 ledger rows account for register assignment, spill offsets, independent scheduling and the parent-failure branch displacement. Retail rebuilds the table address instead of saving and reloading a1. One omission and one insertion shift the intervening instructions. The test reconstructs the adjustments from compiler output and relocations. The second compiler profile still supplies the caller.

Run `python3 -m unittest tools.tests.test_game_colored_effect_15100600` on Linux with the built US checkout, 32-bit GCC and Unicorn. All 256 synthetic cases agree across retail MIPS, unadjusted IDO and native C at -O0 and -O2. The cases cross all 64 allocation failure masks with camera and lifetime choices. Comparisons cover service order, scalar arguments, defined descriptor and state fields, child links and return values. Changing 300 to 301 fails comparison. No visual or hardware test was performed.

The padded object and ELF match 2,704 bytes at ROM 0x12DAB0, SHA-256 `440634116b1bf0729b53b90f3a09c32622be2457cf343e109e31ce55caac106e`. All 22 neighbors stayed unchanged. Independent prediction, isolated Make and production agree at ELF SHA-256 `412f6e3927d0b75af3c46c40dffc9f5a6820d4185e8368fddd25418e5a332e07`. The prediction accounted for 44 symbol-table permutations. The audit preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. Production reports 5,474 / 5,510 exact with zero address drift.
