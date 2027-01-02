# Sphere sampler stack replay

At 3ccb76828 the 218-word descriptor sampler func_1514470C still differs
at words 176 and 181. The first draw spills to sp+0x30 instead of sp+0x28.
The second draw uses sp+0x2C. Retain both guards.

Run the [MIPS replay](../../scripts/verify-sphere-sampler.py) under WSL
from the repository root with the usual verification dependencies.

    python3 -B scripts/verify-sphere-sampler.py
    python3 -B scripts/verify-sphere-sampler.py --object conker/build/asm-5444-private/game_16EE20.c.o.compact
    python3 -B -m unittest tools.tests.test_game_descriptor_position_writer

The optional object path above is a local example from Note 5431. The
default regenerates the raw owner using Make's compiler flags. Each run
checks the linked binary slot against retail, then separately executes
256 retail and 256 raw cases with modeled draw and spherical helpers.
All cases passed for fresh and archived objects. The replay changes the
period on each draw, changes width after sampling starts, and changes
the coordinate base during the spherical helper. It checks f12, f14,
a2, the point address, output canaries and stack restoration. A control
redirecting the first angle reload to the second slot failed at the
argument check. All 12 existing descriptor tests passed.

The replay tests sphere behavior only. A pass does not establish a raw
byte match. The compiler still warns about the unrelated pointer assignment
at line 1575 in game_16EE20.c.

Private IDO trials compared instructions and relocation lists by position.
Adding a fourth scalar moved the first angle into the right relative order
but increased the frame from 152 to 160 bytes. No improvement came from
396 declaration and storage variants or 288 nested expression variants.
Keep the three explicit draws. For func_150380C0 a named actor pointer
recovered sp+0x50 in one variant but grew the 128-byte frame by eight.
The 600 actor lifetime and label trials missed at least four words.
These diagnostic trials are unsuitable for production. No credit changed.
