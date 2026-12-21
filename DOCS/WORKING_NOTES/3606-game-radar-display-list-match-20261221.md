# Radar display list

## Callers and behavior

The retail calls at ROM 0xBD4B0 and 0xC0C84 pass a graphics cursor, texture step, signed halfword coordinate table and mode 0x2C30. The first caller, `func_1508FD38`, enables inset positioning. The assembly for `func_150918EC` passes zero for this fifth argument. Its C placeholder remains separate work. The alternate source also retained the radar assembly.

The recovered `func_15093B58` in `src/game_BC510.c` returns the original cursor if resource 0xCF3 is unavailable. Otherwise it loads a 32 by 32 IA8 texture and draws a clipped background for each eligible view. It rotates relative positions for up to 25 actors, applies visibility and distance checks, and draws a black marker above or below an actor on another floor. Type 0x25 uses slot zero or one as the origin.

## Matching evidence

IDO -O2 -g3 emits 855 words with a 232-byte frame. All nine calls are at the original positions and 665 words match directly. The 77 expected-word guards move the viewport input loads, normalize temporary registers and preserve branch targets. The texture origin initialization moves from raw word 315 to output word 174 through one insertion and one omission. Both Make compiler passes ran. The no-unroll pass still supplies `func_1508F9F4`.

The full 3,432-byte slot at ROM 0xC1008 includes three trailing zero words. Its SHA-256 is `880d10bc66748aa80f62d3fba52c82ffdc88fac19d8e3fbcdd7b8688b4e6ce67`. All 17 neighboring functions passed comparison. Independent prediction, mirrored Make and production agree at ELF SHA-256 `9419a83624c6fe932fc0d4eb7035ef6e5a33032f17fdb3be7c83e054effa22c9`. Checks preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. Production reports zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_radar_15093b58` on Linux with the built US checkout, Unicorn and 32-bit GCC. Unadjusted IDO agreed with retail in 96 scenarios covering 837 of 855 executable instruction positions. Native C matched 194,788 bytes of cursor lengths, display lists and helper traces at both -O0 and -O2. Deliberately changing the inset offset, graphics mode or spectator type broke parity.

The fixture models texture lookup, eligibility, trigonometry and floor classification. Live graphics output and hardware behavior remain untested.
