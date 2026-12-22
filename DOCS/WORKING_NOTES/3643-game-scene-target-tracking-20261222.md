# Scene target tracking - 2026-12-22

Three routines in [generated_142560.c](../../conker/src/game/generated_142560.c) now compile without word patches. All 254 instructions and 20 relocations match the retail routines.

| Function | Words | Frame bytes | Role |
| --- | ---: | ---: | --- |
| func_15116984 | 12 | 24 | Check bit 1 of the state byte before tracking |
| func_151169B4 | 126 | 40 | Approach three targets and record signed displacement |
| func_15116BAC | 116 | 80 | Trigger a sound as the farthest axis approaches its target |

## Dispatch and movement

The 12-byte SceneAction entries at D_80088C90 select func_15116984 for action 43 and func_151169B4 for action 74. The [dispatcher](../../conker/src/game/generated_13D350.c) invokes the pointer at +0x38 with one record argument. The two direct calls are at 0x1511699C and 0x15116A14.

The motion parameter packs the selector above bit 9. The low speed bits and frame ticks determine the step. Indexed access to the three halfword positions, word targets and halfword displacements recovered the retail loop. The sound table has a 12-byte stride. Its final two signed halfwords hold the approach sound and lead time. The alternate path plays the approach sound when the remaining gap minus the lead distance is nonpositive and either greater than the negative step or accompanied by a new start sound.

## Verification

The first build passed 1,920 MIPS cases through normal and grouped dispatch, 1,920 native cases and 16 negative controls. It intercepted the alternate path and sound submissions. The second build executed the alternate path through the actual dispatcher for 1,200 cases, including zero ticks, overshoot, negative lead times and both start sound states. Native checks passed 2,400 cases and rejected 12 mutations. Sound submission was intercepted to inspect arguments and order. Audible playback and gameplay were not evaluated.

Both production Make builds preserved all 1,475 inventoried objects, the map, linked ELF, guard table and 189,088 protected bytes. The final linked recount was 5,544 exact C functions with zero drift and zero differences. Both [US ROM checks](../../scripts/verify-us-rom.py) matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Next scene action

Action 72 pairs func_151177C0 with the event handler func_15117D3C. Action 1 shares the handler. Check the low half of the motion parameter and the owner pointer at event+0x31C against the existing func_15116930 handler.
