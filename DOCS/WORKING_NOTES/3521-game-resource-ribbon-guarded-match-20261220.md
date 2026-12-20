# Resource-pair ribbon renderer

`func_151B5328` replaces the zero-return stub between the resource constructor and the identity event handler. The callback address is in the US image at 0x22F134, immediately after the endpoint quad callback. The recovered arguments are the display-list cursor, owner and signed 16-bit view index. The function returns the advanced cursor. An expired resource marks the owner at +14 for removal. Missing matrices skip rendering without expiring it.

The renderer transforms two attachment points, uses the cross product of the segment and eye direction to orient its width, and emits ten textured quads in one of two 44-vertex banks. Only 40 vertices are touched. The fourth vertex adds the step before the width offset to retain single-precision rounding.

## Verification

The unguarded IDO body has the retail 320-byte frame, 477 words and all 11 static call positions. It matches 307 words directly. The 170 guarded words account for temporary registers and scheduling, including the high relocation for D_800AA41C moving from word 175 to 176. A direct compiler match remains open.

Tools `31a610c8` includes two standalone probes. Run `python3 -B tools/tests/game_resource_ribbon_151b5328_native.py /tmp/ribbon.bin` with IDO and 32-bit GCC support, then `python3 -B tools/tests/game_resource_ribbon_151b5328_guest.py /tmp/ribbon.bin` with Unicorn. The native probe passed 20 cases at each of -O0 and -O2. The guest probe compared 1,024 cases against retail with deterministic helpers and detected a changed texture coordinate. This checks callback behavior in isolation. Indirect dispatch and on-screen rendering remain untested.

The independent prediction, isolated Make and production ELF agree at SHA-256 `0263ee179802af11f34f08cb9fbb6af042ed23cf300179d93af0b87d717d895d`. Both neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. This updates the N64 decompilation only.
