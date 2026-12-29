# Game camera orbit

[resolveCameraOrbit](../../conker/src/game_14FF90.c#L660) (func_15123A54) emits 822 of 839 words directly, up from 815 in [Note 3602](3602-game-orbit-camera-match-20261221.md).

The reverse terrain probe has finished before the final horizontal distance is measured. Reuse its X offset temporary for the final Z difference. This changes the compiler's floating-point register allocation at words 274, 277, 800, 806 and 809 through 811. The radius calculation still squares X and Z in that order. The 280-byte frame, 63 relocations and 43 other raw functions are unchanged.

Tools commit 5da75bd4 updates the [orbit regression](../../tools/tests/test_game_orbit_camera_15123a54.py) to use the current direct compilation recipe. It checks all six caller windows, the seven direct words, the 17 remaining guard rows and the full linked slot. The guest replay passed 768 fixtures covering 824 of 839 instruction positions. Native builds at -O0 and -O2 each matched 2,039,804 bytes, and all three negative controls diverged. Collision, trigonometry and smoothing use controlled helpers. The existing duplicate Make recipe warnings and two unrelated pointer warnings in the same translation unit remain.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
