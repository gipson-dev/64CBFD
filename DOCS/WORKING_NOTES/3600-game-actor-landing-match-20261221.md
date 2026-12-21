# Actor landing and fall damage

## Caller and behavior

`void func_1505A9AC(struct127 *actor, f32 floorY)` replaces the zero-return placeholder in `game_83300.c`. The sole aligned retail JAL at ROM 0x7DAE8 is in `func_1504CB98`. Its delay slot loads the floor height from actor offset 0x180. The caller remains unfinished in C. The alternate source still refers to assembly for this routine.

The routine resolves floor clearance, fall damage, landing animation, sound and vertical rebound. It also handles water, linked actors and level-specific fall thresholds. A subtle retail comparison tests the entire surface word against 0x13 before masking the Boolean result. A packed value of 0x113 therefore fails that comparison.

## Matching evidence

IDO -O2 -g3 emits 786 words with a 120-byte frame. Direct binding matches 717 positions and all 14 helper call offsets. The 38 guarded adjustments reorder the initial clearance store, swap the surface and descent FP temporaries and exchange the heading and frame registers. The final branch moves the flag store before the jump, preloads 20.0f in the delay slot and skips the common load. Earlier branches account for the extra word.

The 3,148-byte slot at ROM 0x87E5C matches SHA-256 `c69cc5a93eb5097c2981a6093fd9639868a72914a8272e6586ebd563f0902fbb`. All 88 neighboring functions stayed identical.

Independent prediction, mirrored Make and production agree at ELF SHA-256 `74dce4995a9c3fcaec3ac38c5cc09a72b44517a120d706ec6c9a1c7ec09503b0`. All 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes were preserved. Production reports zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_actor_landing_1505a9ac` on Linux with a built US checkout, Unicorn, MIPS binutils and 32-bit GCC. Retail and unpatched IDO agreed across 16,384 synthetic cases and 10,516 helper events. The tests compare actor, state and linked actor memory along with helper arguments. They executed 777 of 787 retail words. The ten remaining words follow unconditional branch delay slots and have no incoming local branches.

Native C matched 4,009,776 bytes across 2,048 cases at each of -O0 and -O2 with undefined behavior traps. Changing the fall threshold, animation ID or surface comparison broke parity. Helper calls are recorded without simulating their gameplay side effects. Live gameplay remains untested.
