# 3175 – View-angle emitter

## Result

`func_150CD7F8` in `conker/src/game/generated_FA360.c` now matches all 221 retail words directly from C. The slot spans 0x150CD7F8 to 0x150CDB6C exclusive (ROM 0xFACA8 to 0xFB01C). The original three-word stub left 210 differences. IDO now produces the 240-byte frame and all 49 relocations without instruction patches. All four neighbors retained their bytes. Only `func_150CD17C` in this file remains different.

## Dispatch and effect input

The 81-word creator `func_1500FFCC` stores the result of the slot 23 allocation in `D_80088870`. On success it copies two zero floats to offset 0x28. The 17-word updater `func_150CDB6C` writes the second float for unsigned-byte-range inputs when that record exists. The 45-word dispatcher `func_15149264` calls the handler at 0x151492B0 through `D_8008A4E8[23]`, whose address is 0x8008A544 (ROM 0x22F004). The creator, updater, dispatcher, 98-entry table and providers at all five call sites agree with retail.

The first float accumulates 0.08 times the timestep times the second float. Only a value strictly above 1.0 enters the loop. Each iteration copies the five angles from `D_80088874` before the integer draw. The handler selects an angle by unsigned remainder and adds a random offset.

The current view uses a stride of 0x9A0 and heading at 0x380. Subtracting 180 degrees and wrapping into the inclusive range from 0 to 360 leaves exactly 360 intact. The comparison uses the absolute difference in radians without a second wrap. At the cutoff the handler skips the effect. Either path consumes one accumulated unit.

An accepted angle uses the same random draw for the float height and double-precision radius expression. `func_1514373C` fills the other two coordinates. The call to `func_15152874` passes a 76-byte `ColorEffectInput` and the record's priority and context bytes. The matching declaration follows the receiving code. The initial three external floats and 68 literal bytes starting at `D_800A0760` preserve the double alignment in the linked pool.

## Verification

- Both padders and 15 GNU links across five placements agreed. The existing patch CSV stayed identical, including 63 rows for other functions in the file. Both stale-patch controls were rejected.
- Per stream, 2,041 guest cases covered 220 of 221 words. The remaining instruction is the divide-by-zero trap after a remainder by constant 5. The checks include all four rounding modes, angle endpoints, adjacent values around the cutoff and ordered helper side effects.
- The original dispatcher passed 384 cases per stream. All 621 paired memory-fault prefixes agreed. Another 1,728 cases per stream executed both original RNGs and all 22 words of the angle helper. The sine, cosine and effect submission calls used controlled substitutes. Gameplay and rendering remain unverified.
- The 32-bit native harness passed 273 cases each at `-O0`, `-O2` and `-O3`. It rejected ten C mutations. The guest tests rejected 21 instruction changes. The isolated tools overlay and installed checkout each passed 417 tests. The separate dirty tools checkout stayed untouched.
- Production Make compiled one owner. The ELF equaled the independent prediction and the retail assembly substitution link without exclusions. All other 1,454 objects and 5,947 named functions stayed fixed. The 818 changed bytes comprise 703 code bytes and 115 symbol and string metadata bytes. All 189,088 protected bytes across 720 owners remained exact. The follow-up dry run requested zero compiles.
- The sampled `64CBFDOGL` drawroot output has an empty stub for this callback. Active host build provenance remains unverified. Host files, Release artifacts and saves were left untouched.

## Checkpoint

Production recount gives **5,139 / 5,527 (92.98%)** overall and **4,466 / 4,854 (92.01%)** in Game. Init remains 492/492 and Debugger 181/181. Address drift is zero. All 388 remaining differences are in Game. Another 112 matches reach 5,251.

- Production ELF SHA-256 `b64a11f0b7e4ea6b77a203eaeddc5e14a722373e0fe980b8e66181f6d748b9d8`
- Private evidence SHA-256 `ece633e9ea0bb426a197e693fe9881ad5fd03793c7c8f40781eb3542981b0b38`
- Tests in `tools/tests/test_game_view_angle_emitter.py` and `tools/tests/game_view_angle_emitter.py`

Next up is slot 85, `func_150F64DC`. Its 221-word slot differs at 212 words. Verify the owner and countdown gates, sound coordinates and randomized trails before assigning credit.
