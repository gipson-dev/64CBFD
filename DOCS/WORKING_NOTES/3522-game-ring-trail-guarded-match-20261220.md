# Ring trail renderer

`func_1515C6F4` replaces a zero-return stub in `conker/src/game_1897A0.c`. Slot 8 in D_8008A2A4 (US file offset 0x22ED84) selects it. The dispatcher at 0x15147CE0 supplies the actor in a0, display-list cursor in a1 and signed halfword view index in a2. The callback returns the cursor unchanged for fewer than two samples or a failed allocation.

The renderer walks the point buffer backwards from head minus one to the tail, wrapping at capacity. It computes camera-facing edges using a normalized cross product, starts with transparent vertices and increases texture position and alpha using separate integer steps. The previous pair is shared with the next quad. The parameter fields use the same layout as the motion and decay callbacks.

## Verification

The unpatched IDO function has the retail 320-byte frame, 554 words and nine static call positions. It matches 324 words directly. The remaining 230 expected-word guards cover register allocation and scheduling, including the ring pointer decrement and the timing of the second cross product. The raw and retail instruction mnemonic counts agree. The render-mode table relocations stay on words 165 and 166. A natural compiler match remains open.

Tools `63e434dd` contains the standalone checks. Run `python3 -B tools/tests/game_ring_trail_1515c6f4_native.py /tmp/ring.bin` with IDO and a 32-bit capable GCC, then `python3 -B tools/tests/game_ring_trail_1515c6f4_guest.py /tmp/ring.bin` with Unicorn. The native probe checked 256 cases at each of -O0 and -O2. The guest probe entered the retail dispatch fragment for 1,024 paired cases and detected a changed texture coordinate. It checks saved registers, helper arguments, vertex bytes, output packets and the returned cursor. Helpers are simulated. Full gameplay and on-screen appearance remain untested.

The independent prediction, isolated Make and production ELF agree at SHA-256 `23d5dbae8c11d74283c6973f6bf87ca42f9ce6cd78c1c1d9dbe4d9713069abb4`. All seven neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. This updates the N64 decompilation only.
