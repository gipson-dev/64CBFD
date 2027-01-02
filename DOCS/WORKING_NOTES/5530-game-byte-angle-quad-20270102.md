# Byte angle quad projection

[buildByteAngleQuadVertices](../../conker/src/game/generated_1BA1D0.c#L1085)
(`func_1518E73C`) now emits 243 of 245 retail words directly. The local
`along` first takes the Z view axis in the projection and later holds the
vertex offset. The assignment keeps the delta in the first operand of
the multiply at word 54. No other selected raw word or binding changed.

Two guards remain at words 116 and 119. IDO spills and reloads the
masked byte at stack offset 0x3E around the sine call. Retail uses a
word at 0x38. Widening the phase local to s32 shortened the routine to
244 words, changed the conversion register and spilled at 0x34.
The current conversion and native out-of-range behavior remain intact.

The [quad tests](../../tools/tests/test_game_byte_angle_quad.py) check
the two guards, linked slot, dispatcher and constants. Each stream
ran 416 direct and 416 caller cases covering all reachable words.
Native tests ran 52 cases each at O0 and O2. The other 59 functions
retained their bytes and relative bindings in all three profiles.
All 15 bindings matched the original selected object. The fitted
object, private ELF and binary matched the baseline. The production
build preserved the 1,502 tracked object hashes and the US ROM.

There are 64,852 guard rows. The callback still counts as guarded.
