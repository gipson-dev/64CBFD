# Linked quad update

## Callback and behavior

`void func_150E1D14(QuadFactoryRecordE1AB0 *q)` replaces the placeholder in `generated_10EF60.c`. The US image has one callback pointer at ROM 0x2301A4 (0x8008B6E4) and no direct JAL. The update uses the same 256-byte record as the adjacent factory and renderer. The alternate source labels this routine non-matching. This reconstruction uses the retail assembly and local types.

The lifetime and owner type gates run before endpoint refresh. Linked quads transform the two local points through the owner bone, check the owner tag and emit children on a separate counter. The player path compares heading and elevation against a 28-byte aim record and can reflect the incoming vector. The non-player path traces the segment and looks up impact material. Movement uses pitch and yaw, half displacement during the initial phase, optional trajectory checks and a stop condition for proximity or overshoot.

## Matching evidence

The IDO -O2 -g3 owner preserves the 296-byte frame and all 29 call positions. Of 754 words, 666 match directly. The regression test derives 88 ledger rows from compiler output. They cover count reloads in branch delay slots, spill locations, zero reuse, floating-point registers and scheduling. Make also compiles the existing wrapper unit for `func_150E2DB4` and `func_150E2EA4`. All seven neighboring functions were preserved. The linked slot matches 3,016 bytes at ROM 0x10F1C4, SHA-256 `8d13cd916a4db6b69d42c143daeb71cc61079c5ed284eac090a547ec36c4f174`.

Image prediction, mirrored Make and production agree at ELF SHA-256 `1a63006b6e774d00fad6980741bc32dbb0a7cdbcda38c7609df7078d260643e7`. All 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes were preserved. Production reports 5,481 / 5,510 exact with zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_quad_update_150e1d14` on Linux with the built US checkout, Unicorn and 32-bit GCC. Retail and direct IDO agreed across 1,024 synthetic cases and 8,804 helper events. The original sine and cosine routines execute in the MIPS replay. Other calls use models. Coverage reached 749 of 754 words, missing indices 30, 163, 327, 544 and 743.

With modeled helpers on both sides, native C matched 220,980 bytes of record and event output across 512 cases at both -O0 and -O2 with undefined behavior traps. Deliberate changes to the texture, first-phase Z movement and endpoint refresh counter broke parity. Live rendering and gameplay remain untested.
