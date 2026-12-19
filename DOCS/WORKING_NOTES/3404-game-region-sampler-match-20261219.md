# Note 3404 - Region sampler

## Interface and behavior

The six calls in game_39750 are at ROM 0x398D8, 0x3A0B4, 0x3A45C, 0x3A988, 0x3AED8 and 0x3B6C4. The routine takes a region and four output pointers. It writes X, Z, upper Y and lower Y. The last pointer arrives on the stack.

The low two bits at +0x15 select the mode. Modes 0 and 1 sample a radius and angle. Mode 0 runs from base Y to base plus height. Mode 1 extends by the radius in both vertical directions. Mode 2 rotates a rectangular sample by the heading in degrees and uses the same vertical limits as mode 0. Mode 3 preserves the horizontal center and extends by the height in both directions.

Each random draw uses the low 16 bits of a timer and RNG product. The IDO object calls osGetCount first. The GCC path sequences the calls explicitly.

## Verification

The retail slot spans ROM [0x357F0, 0x35CF0). IDO produces 317 instructions in an 80-byte frame. The 38 checked scheduling rows remove a redundant mode dispatch NOP, move the immediate load to a delay slot, reschedule unsigned conversions and cosine arguments, and restore two copies of the shared return-address load in branch delay slots. The result matches all 318 instructions and both padding words.

Raw and guarded MIPS and native 32-bit GCC at -O0 and -O2 each passed 2,048 cases against retail. The harness checks output guards, input preservation on MIPS, helper order, angles, signed limits and all four modes. Tools commit `93f2f752` checks the linked routine and constants, the six retail calls and an independent rounded float model. Timer, RNG and trigonometric returns are controlled. Live gameplay and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `097bd178800172bde8bb4541c9f8f2b44674cb6969576cbcd7e44940cda7f41c`. No symbol reordering occurred. Checks preserved 5,925 other named functions and 189,088 protected bytes. All 18 regression tests passed.

Total 5,356 / 5,513 (97.15%). Game 4,683 / 4,840 (96.76%). All 157 remaining differences are in Game with zero address drift.
