# Scene placement loader

## Interface and behavior

`void func_150039E0(s32 scene, s32 unused)` replaces the zero-return placeholder in `game_30E90.c`. The call at ROM 0x352D4 in `func_15007B3C` passes the scene and 1. Adding the declaration to `game_34F20.c` leaves its object byte-identical.

The loader combines 68-byte primary and supplemental placements into 160-byte records. It resolves actions, shares geometry, derives bounds and prepares two vertex buffers when a transform needs them. Actions 40 and 66 set a flag that also affects later supplemental placements.

## Matching method

The owner uses IDO -O2 -g3 -Wo,-noheurAB. The compiler emits a 184-byte frame and 741 words. All 18 calls match in location and destination. The unadjusted binary matches 509 words. The test derives 232 guarded changes from the compiler output, including stack slots, register allocation, instruction order, equivalent multiplication by the 12-byte action stride and reuse of the converted zero. The padder rejects altered expected words and relocation bindings. The other eight functions retain all 502 words.

## Stack-dependent behavior

A resident placement can reach relocation before the first geometry load. Retail then reads the incoming contents at entry SP minus 0x20. The IDO build intentionally retains this uninitialized local. GCC initializes it to NULL for deterministic native testing. The two paths can produce different relocated addresses for nonzero incoming stack contents. Native comparisons use a zero initial base.

## Verification

Run `python3 -m unittest tools.tests.test_game_scene_loader_150039e0` on Linux with the built US checkout, Unicorn and 32-bit GCC. Retail and direct IDO MIPS agreed on 1,024 synthetic scenes across four initial stack patterns, 35,124 helper events and 732 of 741 retail instructions. Bounds, ID allocation and display-list relocation execute original MIPS code in this replay. The separate native comparison models helpers on both sides. At -O0 and -O2 with undefined behavior traps, 512 scenes matched 1,378,284 output bytes per run. Four negative controls changed the results. Live gameplay remains untested.

The padded object and linked function match 2,964 bytes at ROM 0x30E90, SHA-256 `3a55de2e33c4c47cf412d1b8c601ab53de1edf0a721abc039a4c2c9da5358e28`. Independent image prediction, mirrored Make and production agree at ELF SHA-256 `5c762e2437cb803d8e2fd3542440f6b75d0369f37ddf1e0bcdc3d86ffa7d2f31`. All 5,914 other sized functions, 1,454 other objects and 189,088 protected data bytes were preserved. Production reports 5,478 / 5,510 exact and zero address drift.
