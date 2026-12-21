# Camera orbit and collision

## Caller and behavior

`void func_15123A54(struct108 *camera)` replaces a zero-return placeholder in `game_14FF90.c`. Six retail calls pass a camera pointer. The callers are `func_15120158`, `func_15121C80`, `func_15122170` (twice), `func_15122980` and `func_1512C068`. None needs a returned value. The independent generated caller in `generated_157840.c` still declares an unused s32 result. Other generated callers use void pointers. The object comparison keeps those translation units unchanged.

The routine tracks recenter input, updates yaw and casts two terrain probes. A triangle normal and the separation between hits determine when to shorten the camera radius. Mode 3 scales the height by the ratio of the clamped radius to the radius saved before the clamp. A requested radius of 256, height of 128 and hit distance of 100 produce a radius of 88 and height of 44 in the first replay. The routine selects smoothing parameters, places the camera horizontally and restores the requested radius. Mode 0x2000 skips placement and retains the adjusted radius.

## Matching evidence

IDO -O2 -g3 emits 839 words, a 280-byte frame and all 25 calls at their retail offsets. Direct binding matches 815 words. The regression derives 24 adjustments from compiler output for temporary registers, independent loads and two delay slots. Each likely branch preloads the same halfword at camera offset 0x7F4 as the shared successor. The retail branch targets that load and uses a neutral delay slot. Neither form changes the load on the taken path.

The 3,356-byte slot at ROM 0x150F04 matches SHA-256 `f9a9897fc75d4bb01ac4393f1647325c5f9c267c410bf4744c90cd1a232c3b99`. All 44 neighboring functions stayed identical. Independent prediction, mirrored Make and production agree at ELF SHA-256 `1c290682ee68d35c3f25e13bf66124a79b6c670c5d5ad0284faffa8ac8f911c3`. Checks preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. Production reports zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_orbit_camera_15123a54` on Linux with a built US checkout, Unicorn and 32-bit GCC. The test checks all six retail call sites and compares unadjusted IDO with retail across 768 synthetic cases covering 824 of 839 retail instruction positions. It checks camera state, button state and modeled helper events. The native tests at -O0 and -O2 each matched 2,039,804 bytes with undefined behavior traps. Changing the distance floor, height divisor or radius restoration broke parity. The helper models use controlled trig, smoothing and collision results. Live camera motion and terrain interaction remain untested.
