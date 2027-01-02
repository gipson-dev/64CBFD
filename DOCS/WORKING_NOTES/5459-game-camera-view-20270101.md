# Camera view matrix matches directly

Starting at 134d6e22f, [buildCameraViewMatrix](../../conker/src/game/generated_159940.c#L45)
(func_1512C490) emits all 760 instructions directly. Moving the yaw and
pitch locals into a block beginning at the look-at call recovered the
retail argument schedule. All 17 guards were removed. The camera mode
branches, calculations and call sequence are unchanged.

## Verification

[The verifier](../../scripts/verify-camera-view.py) checks raw instructions,
94 relocation sites and the 32-byte constant pool. The 16 pool references
use the existing D_800A36A0 binding for the local rodata section. The
tools fixture at 753362c1 now requires exact retail code instead of
accepting the earlier permutation. The frame remains 408 bytes.

All 1,152 paired guest cases passed across the three original caller
sites and twelve camera modes. A gain mutation was detected. Nine native
mode cases passed at each of O0, O2 and O3. The separate
[actor pulse verifier](../../scripts/verify-game-actor-pulse.py) also passed.
These fixtures use deterministic helpers. No gameplay, physical controller
or hardware behavior was tested.

Five neighboring functions compiled unchanged. The private link reproduced
the ELF and binary. Targeted production Make preserved all 1,475 object
hashes, ELF, binary, map and progress CSV. All 5,919 linked routines matched.
The complete 67,108,864-byte US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
