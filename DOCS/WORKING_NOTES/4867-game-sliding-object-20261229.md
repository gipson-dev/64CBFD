# Game sliding object motion and sound

[updateSlidingObjectMotionAndSound](../../conker/src/game/generated_142560.c#L2564) (func_1511B07C) reads the saved X coordinate directly as a signed halfword after loading the saved word. The high bit marks initialization. An unused stack slot preserves the sound request offset in the 80-byte frame. The original IDO profile now reproduces the register allocation and spill order.

The [verifier](../../scripts/verify-sliding-object.py) checks all 296 words and their relocations. Only +0x12C and +0x134 still bind the local table at .rodata+0x104 to jtbl_800A3198_game. The linked entry pointer, eight-case table, motion, sound calls and actor bytes passed 648 guest cases. A private native harness checked the motion and saved state across the same vectors at -O0, -O2 and -O3. Removing sign truncation failed the negative control at each level.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
