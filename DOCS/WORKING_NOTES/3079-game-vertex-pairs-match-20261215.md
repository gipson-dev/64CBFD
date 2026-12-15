# 3079. Indexed vertex pairs in `func_15165C80`

2026-12-15 · Game · `generated_193130.c` · N440

The recovered C routine matches 186 instructions and the two zero alignment words in ROM `[0x193130, 0x193420)`. Its symbol spans 744 bytes and its stack frame uses 72 bytes. The project compiler profile and all 57,340 guard rows remain unchanged.

## Interface and behavior

The two call sites at `0x15183E80` and `0x15183F10` in `func_15183D28` pass different vertex buffers with the same eight-argument interface. The caller's full 252-word slot is unchanged. Both sample helpers retain their original assembly. The three words at `func_150AD780` adjust the angle before falling through to `func_150AD78C`.

1. Read the current angle and increment. Multiply the angle by `D_800A6C70` and sample the two helpers in retail order. Truncate the scaled offsets to signed halfwords.
2. Split the unsigned index count into two equal halves, ignoring the final index when the count is odd. Write opposite X coordinates and a common Y coordinate to the indexed vertices. The last store wins when indices repeat.
3. Advance the angle by the saved increment times `D_800BE9E4`. At either limit, including equality, reverse the increment and clamp the angle. The upper comparison comes first.

## Verification

- The direct IDO output and assembled original agree in instructions and all six relocation sites. Both padders produce identical objects. Fifteen GNU links cover the three objects at five placements, including low-half carry boundaries.
- The isolated and installed builds each passed 51 focused tests. Across 108 cases, a 32-bit native fixture and a bounded retail instruction interpreter agree on helper arguments, vertex contents and final angle state. The samples, angle multiplier and tick count are controlled inputs. The tests cover counts through 255, repeated indices, odd tails, exact limits and overshoot in both directions.
- All 185 reachable instructions were exercised. The duplicate lower-limit load at `0x15165F30` is bypassed on both branches and remains covered by byte comparison. Four instruction mutations were detected. Four missing-index tests checked which stores occurred before the fault and confirmed the angle and increment remained untouched.
- Both project-tools checks passed. The separate tools checkout was preserved using an isolated copy for testing. Hash checks covered 11,349 unchanged helpers and prior fixtures. Unchanged broad suites were not rerun.
- Ordinary production Make compiled only this source. All 1,454 other linked objects, 5,947 other named functions and 189,088 protected data bytes across 720 owners remained unchanged.
- The reference link, image prediction and production ELF agree without exclusions. The 546 changed bytes comprise 506 in the routine and 40 in metadata. The symbol table accounts for 19 bytes and the string table for 21. The target symbol grew from 12 to 744 bytes. `D_800A6C70` and `func_150CCEB0` exchanged symbol table positions without changing their definitions. The image size stayed fixed. All eight image mutations failed verification.

## Checkpoint

Production reached **5,041 / 5,527 (91.21%)** overall and **4,368 / 4,854 (89.99%)** in Game. Init remains at 492 / 492 and Debugger at 181 / 181. There are 486 differences, zero address drift and 210 matches remaining to 95%.

| Evidence | SHA-256 |
| --- | --- |
| Production ELF | `3acf0bc3317c5298c7a0ac90c1b0131931e32b48f0582eaefef3d743fe86e976` |
| Private verification archive | `1b39ba6040b27d253e84e1b1387ce208fd919c8a2b7fb58c2302f224002f63f6` |

The sampled PC-port source contains empty bodies for the target and caller. Active host build provenance remains unverified. No host files, Release artifacts or saves changed.

Next inspect the 188-word slot for `func_1511BB04` and its caller `func_1511BDF4`. No matching credit has been added for that candidate.
