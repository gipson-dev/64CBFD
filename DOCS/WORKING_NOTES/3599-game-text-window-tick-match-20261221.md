# Text window update

## Callback and behavior

`void func_1516AA70(WindowTick *w)` replaces the zero-return placeholder in `generated_197C20.c`. The US callback pointer is at ROM 0x230FDC (0x8008C51C). No direct JAL was found. The constructor `func_1516A7B0` allocates 0x74 bytes for the kind 0x51 window. The 48-byte request holds an optional notification callback at +0x2C.

Each frame the dispatcher advances the simple or three-piece opening animation, measures text and interpolates opacity. It handles instant display, segment changes, last-segment restart, skip and script gates. It sets and clears 0x2000, 0x4000 and 0x1000 around change, display and close notifications. Completion releases the player flag. Restricted cancellation returns before the usual clamp refresh.

## Matching evidence

IDO -O2 -g3 emits 786 words with an 80-byte frame. The 39 guarded adjustments bind the 32-entry table to `jtbl_800A6CD8`, move a state store ahead of a branch, insert a delay-slot nop, adjust branches and change the closing alpha temporary from v0 to t4. The linked 3,148-byte slot at ROM 0x197F20 matches SHA-256 `ca9d965414feba2b65b99e36ff8388c50c8968b7940eb380171065a42011491f`. All 11 neighboring routines stayed identical. The test uses the compiler's own dispatch table and checks all destinations including the one-word shift. Keeping the definition after the existing routines preserves the 0.01 clamp literal at pool offset zero.

Independent prediction, mirrored Make and production agree at ELF SHA-256 `8682045376dcce67d8d75678652cc38ee0e50523a2c35549f2e13ebe860ddef6`. All 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes were preserved. Production reports zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_text_window_tick_1516aa70` on Linux with a built US checkout, Unicorn, MIPS binutils and 32-bit GCC. Retail and direct IDO agreed across 2,048 synthetic cases including every dispatch byte and 3,322 modeled helper events. Coverage reached 669 of 787 words.

Native C matched 216,508 bytes across 1,024 cases at each of -O0 and -O2 with undefined behavior traps. Changing opening speed from 45 to 44, closing state from 128 to 129 or advance timer from 10 to 9 broke parity. Live gameplay and rendering remain untested.
