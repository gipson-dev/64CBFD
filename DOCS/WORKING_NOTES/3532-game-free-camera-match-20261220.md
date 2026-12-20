# Free camera controls

The 12-byte placeholder in `conker/src/game/generated_1570E0.c` now fills the 460-word retail slot at ROM 0x1570E0 through 0x15780F with a 144-byte stack frame. The loads from a0 and final call support a void function taking a `struct108 *`. A scan for direct jumps, calls, address words and source references found no verified caller. The nearby call from `func_15128540` targets `func_1512A360`. The tests enter the recovered routine directly. In-game access remains unverified.

## Controls and freeze behavior

The signed stick axes ignore values from -4 through 4. D-pad down toggles bit 31 at +0x5F0. C-up and C-down control height. A and B adjust pitch within ?89.5 degrees. C-left and C-right strafe, or adjust roll within ?45 degrees while holding Z. The routine caps per-camera rates after movement and projects a target 600 units away.

The first guest comparison caught an incorrect write to +0x394. Only the frozen path saves yaw there. Both paths refresh the common yaw and surface information. The corrected C emits the branch directly.

## Compiler and verification

The Makefile binds the 12 literals at ROM 0x2480E0 through 0x24810F to `D_800A3620`. After resolving references, 441 words match directly. All 19 expected-word guards change only floating-point register assignments.

Tools commit `ef95050e` adds the probes. From the checkout on Linux run `python3 -B tools/tests/game_free_camera_15129c30_native.py /tmp/free-camera.bin` followed by `python3 -B tools/tests/game_free_camera_15129c30_guest.py /tmp/free-camera.bin` with Unicorn available. The 32-bit native harness passed at -O0 and -O2. All 2,048 paired unpatched IDO and retail cases passed across four slots, signed axes, button combinations and both freeze states. The guest runs retail sine and cosine and checks all 14 arguments to a test double for `func_1510E7A4`. A deliberate projection distance change failed as expected.

Independent prediction, isolated Make and production ELF agree at SHA-256 `88741eaf551a5f4bf141fdff4aa4d12a4cd14d8c11aa727615c99f41a7ed3340`. The neighboring function, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port files changed.
