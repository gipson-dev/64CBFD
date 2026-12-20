# HUD model update at 0x1509093C

The only direct call in the US image is at 0x1508F0BC (ROM 0xBC56C) in `func_1508F0A4`. The frame driver ignores the result. The draft uses a void prototype with no arguments. The adjacent renderer `func_150911F4` reads the same state at 0x800D24C8.

## What the update does

The active player's halfword at offset 0xB2 controls visibility above 90. On first use the routine loads model 185, keeps the original vertex array, copies it for the second frame buffer and stores a compact copy of the original positions and colors. Resource category 24 supplies the second shape. The current frame receives interpolated positions. Texture choices change at 480, 960 and 1200. A color ramp runs from 720 to 1200, with a separate tint for vertices 208 through 219. The vertical angle reflects at ?2. Horizontal movement begins at 1440.

## One-based shape loader and interpolation on 2026-12-20

Resume with the private `hhK.c` and `hhPlan.py` files. The one-based loader restores the retail counter and HUD state registers. Reordering the locals restores the stack offsets for the counter and player value. Adding each base coordinate on the left of the interpolated delta restores the three floating-point operand orders.

The raw C still produces **559 words** with 189 of the first 558 equal in place. IDO copies the allocation result from v0 to a0 at word 175. The private schedule keeps the copy cursor in v0, moves the high half of D_800D2558 from word 211 into the free branch delay slot at 174 and adjusts the two branches crossing the removed word. It also restores the nine HUD address pairs, reorders independent loads and pointer increments and renames the interpolation registers. Tools revision `ef7f48cf` allows one omission only when another replacement preserves the moved word and its relocation.

The 72 private rows produce a 558-word slot with **381 equal words and 177 differences**. Words 0 through 289 match consecutively and all seven call sites align. The previous 140-row experiment matched 342 words. Neither experiment changes the production ledger or earns credit.

```sh
d=conker/build/game-hud-model-1509093C-n2123-private
python3 -B -m tools.tests.test_game_hud_model_1509093c --source "$d/hhK.c" --raw "$d/hhK.bin"
python3 -B -m tools.tests.test_game_hud_model_1509093c --source "$d/hhK.c" --build --patches "$d/hud-loop-schedule.csv" --raw "$d/hud-loop-scheduled.bin"
```

Both runs passed 452 cases and 4,887,969 trace bytes. Isolated Make preserved all 17 neighboring functions. The independent link prediction agreed with the scheduled image, with 13 metadata moves, 5,922 other bodies unchanged and 189,088 protected bytes intact. Slot SHA-256 was `f36b5f7275ced5b838ab6122453cead984ee2fb0404d735955b67b03b692feac`. ELF SHA-256 was `2f4fa9540963796b0604892481e3028aeb53e36646d64db7ecc8b7a529365bf7`.

Next inspect the resource threshold branches starting at word 290. Retail holds the scaled numerator in ra across the color loop and precomputes the three accent multipliers. The draft spills the numerator at sp+52 and computes those channels inside the loop. Simply changing the main tint variables to signed integers produced 563 words and retained the inner multiplies.

## HUD address and scheduling experiments on 2026-12-20

The earlier trial used local `model.c` in the directory below. Production still contains the placeholder. Tools commit `83acb637` tests private replacement rows in a temporary copy of the ledger. Each run rebuilds the owner, checks the result against the supplied bytes and replays the slot.

```sh
d=conker/build/game-hud-model-1509093C-n2123-private
python3 -B -m tools.tests.test_game_hud_model_1509093c --build --source "$d/model.c" --raw "$d/model.bin"
python3 -B -m tools.tests.test_game_hud_model_1509093c --build --source "$d/model.c" --patches "$d/model-bind.csv" --raw "$d/model-bound.bin"
python3 -B -m tools.tests.test_game_hud_model_1509093c --build --source "$d/model.c" --patches "$d/hud-schedule.csv" --raw "$d/hud-scheduled.bin"
```

| Trial | Private rows | Equal words | Different words |
| --- | ---: | ---: | ---: |
| IDO with the US HUD address | 0 | 234 | 324 |
| Nine symbolic address pairs | 18 | 234 | 324 |
| Address pairs plus register, stack and scheduling changes | 140 | 342 | 216 |

All seven calls align at word indices 35, 128, 147, 156, 166, 217 and 518. IDO rematerializes the fixed address across calls. Native GCC uses the symbol. The binding experiment converts the low halves from ORI to ADDIU and attaches HI16 and LO16 relocations for D_800D24C8. The scheduling experiment also exchanges t0 and t1, moves three stack slots, reorders words 130 through 146 and changes the loop counter through word 287. The first 173 words now agree. Extending that counter change into the color loop clobbered a second live value and failed case 49. Keep the two live ranges separate.

All three trials preserved 17 neighbors and passed the 452 guest and native cases over 4,887,969 trace bytes. Both isolated links agreed with their respective candidate predictions, preserving 5,922 other bodies and 189,088 protected bytes with 13 symbol metadata moves each. The scheduled ELF SHA-256 is `6d8cf5a39ed92d7dd6a7e02392a87da1d880177f164679e5cd3a9abf9b2567c9`. These checks grant no matching credit.

Next compare the base shape copy at word 173 and the second shape loop's zero-based induction variable with the retail one-based loop. Recover the accent calculations before the color loop without the earlier stack spills. Keep the schedule as diagnostic evidence while improving the C.

## Earlier in-slot draft verified on 2026-12-20

The previous in-slot experiment used `bt4.c` and `bt4.bin`. The files named `current.*` below retain the earlier overflow case for regression testing. Both drafts remain in the ignored local build directory. Production still has the placeholder and gets no credit.

The new draft keeps the base shape pointer while saving vertex attributes, reads the loop limit through the HUD state address and computes the three accent channels before the color loop. It uses the retail 160-byte frame, saves ra at sp+36 and no longer saves s0. The 558 words fill the slot without a trampoline or new guards. **36 words match in place and 522 differ.** Equal length and matching traces do not establish a retail match.

Tools revision `a93ce87b` can rebuild the complete owner in isolation before replaying it. From the repository root run

```sh
d=conker/build/game-hud-model-1509093C-n2123-private
python3 -B -m tools.tests.test_game_hud_model_1509093c --source "$d/bt4.c" --raw "$d/bt4.bin" --build
```

The build preserved all 17 neighboring payloads and relocations. The padded slot agreed with the supplied bytes and the independently linked draft. All 452 cases and 4,887,969 trace bytes agreed with the US routine at both native optimization levels. The check rejected the overflow draft and a stale binary paired with the new source.

The isolated link agreed with the draft prediction, including 13 symbol metadata moves. All 5,922 other linked bodies and 189,088 protected bytes remained unchanged. The draft ELF SHA-256 is `5ced8d6ed8210c272acff2ddcfd7cb5a31b21fef732b41d3aa62f4e10e957d67`. Its slot SHA-256 is `d13522165272208df1abf854dd1fe55f724f0c27b0a7fe917356a3c94231e1b3`.

The next differences start at the HUD address setup. The draft saves t1 at sp+56 and reloads it around calls. Retail rebuilds the address with LUI and ADDIU. Compare the zero-based JAL word positions before changing register allocation. The draft has 34, 127, 145, 153, 162, 215 and 523. Retail has 35, 128, 147, 156, 166, 217 and 518. The draft also stores the accent bytes on the stack where retail uses registers.

## Initial overflow draft

### Replay evidence

Tools commit `c4b821b7` adds a US reference test and a comparison command. From the project root with Unicorn, the US image and 32-bit GCC available, run

```sh
python3 -B -m unittest tools.tests.test_game_hud_model_1509093c
d=conker/build/game-hud-model-1509093C-n2123-private
python3 -B -m tools.tests.test_game_hud_model_1509093c --source "$d/current.c" --raw "$d/current.bin"
```

The second command requires the local draft and its relocated raw bytes. The comparison covers 452 inputs, including 176 initializations, both buffer choices, the color boundaries, timer expiry, angle reflections and zero crossings. The US code, raw IDO code and native builds at -O0 and -O2 agreed on 4,887,969 trace bytes. The fixtures control asset loading, allocation, copying and randomness. They compare calls, HUD state, both buffers and the saved base shape. No live display or PC port behavior was tested.

### Initial compiler differences

The local draft is outside production. Its raw SHA-256 is `056e56e63acc578545f6ce1ed0cccf4b2390aac438d60d7e4e062e79830e3a29`. It emits 573 words in a 184-byte frame. Retail uses 558 words in a 160-byte frame. The isolated Make build preserves the payloads of 17 other functions including the caller and renderer, but the padder starts this slot with an overflow jump. A successful Make exit alone cannot qualify this function.

The first investigation compared the HUD state pointer across helper calls. The draft spills the pointer and keeps a second copy in s0 for loop bounds. Retail reloads the address into t1 and saves no s0. Also compare the color multipliers. Retail computes both tints before the loop, while the draft computes the accent tint inside it. The no-unroll trial alone did not resolve the size difference. Verify the final in-slot object, full image, production build and recount before assigning credit.
