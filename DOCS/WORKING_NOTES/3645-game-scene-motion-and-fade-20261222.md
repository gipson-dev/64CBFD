# Scene motion and fade - 2026-12-22

Three more [scene callbacks](../../conker/src/game/generated_142560.c) compile directly from C. They occupy 246 words with eight relocations and no word guards. All three are leaves without stack frames.

| Action | Function | Words | Behavior |
| --- | --- | ---: | --- |
| 63 | func_1511F3E8 | 58 | Wait for the initial delay, then scale opacity by the remaining time |
| 67 | func_1511EC50 | 77 | Rise or settle at the saved height |
| 68 | func_1511ED84 | 111 | Move 350 units along Z or return to the starting coordinate |

## Behavior and callers

The [action table](../../conker/asm/data/22D710.rodata.s) supplies the three pointers at 0x80088F84, 0x80088FB4 and 0x80088FC0. Each occurs once in the extracted image. No direct JAL targets these routines. The [dispatcher](../../conker/src/game/generated_13D350.c) checks the inactive byte before invoking the callback at record+0x38.

Action 63 stores the delay in the high half of the parameter and the fade duration in the low half, both scaled by 60. Only crossing the end of a nonzero delay loads the remaining duration. The last tick sets the inactive byte without forcing opacity to zero. Action 67 deactivates only after exceeding the upper limit. Action 68 uses the low variant bit to select the direction.

## Verification

The MIPS dispatcher passed 3,456 movement and 1,170 fade cases. A separate 123-frame sequence covered initialization, delay, opacity updates and skipped frames after deactivation. Native runs at -O0 and -O2 passed 9,252 calls and rejected 18 mutations. The fade cases exclude inconsistent records with a zero duration and positive remaining time, which would divide by zero on the fading path. No gameplay or visual acceptance is claimed.

Production Make retained all 1,475 inventoried objects, linked ELF, map, guard table and 189,088 protected bytes. Only the three language entries changed in the aggregate and Game progress files. The previous lift and command-packet suites passed again. The linked recount found 5,549 exact C functions, including 4,876 Game, with zero drift or differences. [Independent US ROM verification](../../scripts/verify-us-rom.py) matched 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Remaining assembly in this file

func_1511DF6C calls func_1511DD98 at 0x1511E548. Recover the sound-selection helper first. Check its 54 jump-table entries at 0x800A3218 against the existing Game data labels before adopting any switch reconstruction.
