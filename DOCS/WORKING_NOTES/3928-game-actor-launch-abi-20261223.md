# Actor launch interface - 2026-12-23

func_1506C460 remains in assembly. The six direct Game calls now use one declaration in conker/include/game/actor_launch.h. The old declarations disagreed on the return type and passed a pointer as s32. The ninth argument is an optional read-only struct17 pointer. Every return path copies the selected actor from s0 to v0.

| Caller | JAL | Origin and return use |
| --- | --- | --- |
| func_15063FA0 | 0x150641C0 | Local origin, ignores result |
| func_1506CE6C | 0x1506D2D0 | Optional command 3 origin, ignores result |
| func_15073DA4 | 0x15073E14 | Null, ignores result |
| func_15073E2C | 0x15073E8C | Null, ignores result |
| func_15073EA4 | 0x15073F04 | Null, ignores result |
| func_150D7790 | 0x150D7888 | Null, updates bytes 0x124 and 0x221 in the returned actor |

## Retail behavior for the C recovery

The launcher counts interaction_state 4 in slots 0 through 24. At five or more it reuses a slot. Below five it requests a free actor first. If the resulting unsigned slot index is at least 25 and the count is positive, it switches to reuse. func_15060F28 runs on the reused actor. Preserve the branch that accepts slot 25 when the count is zero.

The explicit origin copies three floats at 0x1506C560. Without an origin or matrix the initial position is the source position plus 50 on Y. A nonzero seventh argument sets a lower bound relative to source Y. The low duration byte goes to actor offset 0x83. The final argument controls allocation at 0x1506CD00 and is stored at 0x284.

The next implementation needs the matrix path, targeting flags and both jump tables at 0x80099C4C and 0x80099C98. The 643-word function has a 256-byte frame. Keep both tables and the downstream compact data from Note 3927 under review.

## Verification

Run `python3 -B scripts/verify-1506c460-launch.py` with Unicorn and both decompressed US images. Each passed 640 launcher cases and two ride caller paths. The probe models helpers, disables matrix and targeting paths, and stops before the ride caller's next helper. It does not verify full gameplay. Four IDO compilations across three translation units reproduced all 1,475 production objects, ELF, map and decompressed image. The 189,088 protected Game bytes and all 5,874 linked matches stayed exact. Independent US ROM verification passed at 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No conversion credit or new guards.
