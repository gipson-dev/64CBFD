# Game point batch pointers

[transformPointBatch](../../conker/src/game_16EE20.c#L1792) (func_15145DB4) sets up the Z destination pointer before Y. The matrix kernel still receives X, Y and Z in order. IDO now emits the Y argument store and Y pointer advance at words 41 and 48 directly. Eleven guards remain for the saved registers and pointer setup. The two call relocations and 152-byte frame remain fixed. Only this routine changed among 84 raw symbols. The existing pointer assignment warning at line 1563 is outside the routine.

The [regression](../../scripts/verify-point-batch.py) now executes the unguarded MIPS code as well as the retail code with the same matrix kernel. Both and three native profiles (-O0, -O2 and -O3) passed 114 cases each, covering signed offsets, counts from -1 to 36 and the untouched tail. Rotation is fixed to identity. The linked caller and kernel still match their US ROM ranges.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
