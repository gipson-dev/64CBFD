# Camera view matrix

The three retail calls at 0x15122BF4, 0x1512546C and 0x151284CC pass a camera in a0 and ignore the return value. The first two load a0 from s0 in the delay slot. The last saves the incoming camera pointer. These calls correspond to `conker/src/game_14FF90.c` lines 317, 919 and 1564. The recovered void routine takes a `struct108 *` and replaces the 12-byte placeholder in `conker/src/game/generated_159940.c`.

## View updates

The routine saves the original eye and target, smooths lateral and vertical offsets, and constructs a look-at matrix for the current slot and display buffer. Bit 0x80000 selects the pulse and reset calls. Exact mode 0x40000 applies roll and pulse before returning. In the remaining modes the routine uses the camera gain to scale rotation, updates the direction vector, and composes the slot transforms.

Each 24-byte shake sample contains translation followed by rotation. When the sample path is inactive each component decays by eight percent. The signed halfword at +0x298 gates both routes to quarter-strength roll. Mode 0x8000 reuses the existing rotation matrix. The native tests cover these distinctions.

## Compiler and verification

The 408-byte frame and all 760 instructions fit ROM 0x159940 through 0x15A51F. The Makefile binds eight compiler literals at `D_800A36A0` matching ROM 0x248160 through 0x24817F. The 17 expected-word guards move independent argument setup instructions around the call to `func_15047B80`. The audit maps each instruction to its retail position and checks all words. No branch changes were required.

Tools commit `35a185ce` adds both probes. From the repository root on Linux run `python3 -B tools/tests/game_view_matrix_1512c490_native.py /tmp/view.bin` then `python3 -B tools/tests/game_view_matrix_1512c490_guest.py /tmp/view.bin` with Unicorn available. Native 32-bit tests passed at -O0 and -O2. All 1,152 paired retail and unpatched IDO runs passed through the three call sites across 12 modes, four slots, two buffers and both camera state paths. The guest uses retail sine and cosine and test doubles for the other helpers. A gain mutation was detected. Actual rendering and gameplay remain unverified.

Independent prediction, isolated Make and production ELF agree at SHA-256 `61df9ac064b806a9e3483f11bf16274876f1f248ade50d72bc78887932917be8`. All five neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port files changed.
