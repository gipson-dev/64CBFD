# Note 3369 - Text measurement

The text window constructor and drawing loop in `generated_197C20.c` pass a byte string and three output pointers. Replaced the zero-return placeholder in `generated_6E770.c` with a void routine that measures glyphs, spaces, line breaks and inline icons. It skips the two-byte 0xBC command and applies the horizontal and vertical scales. A 96-glyph test produced a width of 43,104, confirming that the widest line needs a 32-bit accumulator.

## Compiler and verification

Only this routine uses the additional IDO options `-Wo,-rege,7 -Wo,-no_const_in_reg`. Raw IDO matched 109 of 219 positions. The 35 guarded edits reconcile byte registers, shared flag initialization, delay slots, scale address reuse and icon store scheduling. Four insertions balance four omissions. The resulting 876 bytes match retail at ROM offset 0x6FD84.

Guest checks covered all byte values, output aliasing, stack alignment and rounding. At 882 injected interruptions the raw build reproduced memory and event traces but matched temporary register state at only 140 points. The guarded build matched all 882. Native 32-bit checks passed 733 cases each at -O0 and -O2. Installed regression tests are in tools commit `8e065761`.

The production ELF matched the independent prediction `c7af1e934a86ae65422c5ad8a078135310f0c9873a54ff26198ba3b6ea6b9ec0`. Only the target slot and its symbol size changed. All 5,925 other named functions and 189,088 protected bytes remained intact. No visual gameplay check was performed.
