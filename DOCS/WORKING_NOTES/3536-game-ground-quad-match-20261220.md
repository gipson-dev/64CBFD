# Ground quad update

The last placeholder in `conker/src/game/generated_13AE20.c` now projects a four-vertex quad onto the supporting surface. The updater clears visibility before checking the owner. It caches X, Z and ground height before rejecting a point below the surface. A successful slope query lets it rotate, normalize and scale two axes, write opposite pairs to the active vertex bank and set visibility.

## Callback and inputs

The retail table at ROM 0x230EA4 contains the update address and the renderer `func_1510E120` eight bytes later. The constructor `func_1510D970` requests type 0x4B and initializes both banks. Its callers in `generated_58F80.c` and `generated_13D350.c` supply kind 0 (actor contact) and kind 1 (record with a height query and fallback). These are the two supported input kinds. Actor type 0x25 uses ground height for the projection. Variant bit 0 selects a time-based fade in place of height-based opacity.

## Verification

The 1,692-byte slot starts at ROM 0x13AF34. The unguarded object matches 353 words directly. The audit checks 13 actor pointer register changes, 14 words rescheduling the slope arguments around the same height rejection, two angle spill accesses and 41 floating-point register or operand-order changes. The 224-byte frame and all five calls agree. The owner binds ten literals at `D_800A2D20`. All 423 words match after checking and applying the guards.

Tools commit `1c411577` adds two tests. Run `python3 -B tools/tests/game_ground_quad_1510da84_native.py /tmp/quad.bin` and then `python3 -B tools/tests/game_ground_quad_1510da84_guest.py /tmp/quad.bin` with Unicorn on Linux. Native i386 passed at -O0 and -O2. The guest ran 1,024 paired retail and raw IDO cases using retail trigonometry and test doubles for the two height queries and slope calculation. Both vertex banks, early exits, nonzero and wrapped angles, zero radius, steep slopes and opacity limits were exercised. Removing the visibility clear failed the negative test. This checks the callback in isolation. In-game rendering remains unverified.

Independent image prediction, isolated Make and production agree at ELF SHA-256 `2dfbedd89acb40d706b801119cc165e4e16415bd72e96e6c459271c074cecedc`. All four neighboring functions, 5,925 other named functions overall, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host files changed.
