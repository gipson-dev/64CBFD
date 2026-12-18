# 3300 - Line camera

The mode 0x800000 path in `func_151283B8` calls `func_1512DEA4` at 0x151284AC with the camera pointer. The updater projects the distance from the camera to the endpoint along the line direction. It applies the horizontal direction and vertical offset, then either snaps to the target or calls `func_150495B0` five times to smooth the rate, damping and three coordinates.

## Incoming stack values

[Note 2389](2389-game-line-camera-consumer-stack-screen-20261113.md) found that only kinds 0 through 3 write both horizontal offsets. The producer can forward any byte. A draft that left two automatic floats uninitialized was rejected even though its IDO build reproduced the guest behavior.

In the installed o32 build the address of the top two frame words identifies entry SP minus 8. Integer address arithmetic locates a volatile three-float view at SP minus 20. The middle component is always written. For kinds 4 through 255 the two outer components retain the incoming bits at SP minus 20 and SP minus 12. The dispatcher's 24-byte frame puts these at minus 44 and minus 36 relative to dispatcher entry. This depends on IDO layout. Recheck the emitted frame and addresses after compiler or source changes.

Native compilation requires a `lineCameraStackFloat(s32 byteOffset)` adapter reading the corresponding guest stack. The regression harness supplies this input for the two default-path reads. A future host integration must connect it to the emulated stack. This change does not modify the PC port.

## Match evidence

The IDO object has 168 words and a 104-byte frame. Two expected-word checks omit the address calculation after folding its base into all twelve stack accesses. Of the 166 remaining words, 127 agree directly. The 39 adjustments cover eleven scheduling and spill positions, twelve stack accesses, five kind-register choices and eleven commutative floating operands. All nine relocations match in five link layouts. ROM 0x15B354 through 0x15B5EB contains the body, followed by one zero word.

The raw and padded versions each passed 2,048 snap and 512 connected smoothing cases. Another 1,024 cases exercised the actual dispatcher with both stack phases and every kind in both modes. These reached 165 of 166 words. Word 53 repeats a load from a taken branch delay slot and is bypassed. Native tests compared thirteen result fields against the guest at -O0, -O2 and -O3 with undefined behavior traps. Four intentional mutations failed. These finite fixtures do not establish exceptional floating-point behavior or in-game acceptance.

The initializer and all 5,947 other named routines, 1,454 other objects and 189,088 protected bytes were unchanged. The isolated Make and production builds matched the independent prediction. ELF SHA-256 `4cd9cee7a6e4c221ab9af2125b7919af47bfaae275b35dabe62f7c175ac5daf4`.
