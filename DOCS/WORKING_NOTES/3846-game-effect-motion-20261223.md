# Effect motion callback - 2026-12-23

func_15135BF8 is method 3 in D_8008ACC8. Its only aligned pointer in the decompressed US image is at 0x8008ACD4, file offset 0x22F794. The Game scan found no direct JAL. The dispatcher func_15154C90 in generated_17CAF0.c masks the low nibble of owner byte 0x68, passes the owner and releases the effect on a zero result.

A positive timer selects linear motion and constant growth for that update, even when the decrement crosses zero. Subsequent updates keep X fixed, integrate Y with acceleration and grow both dimensions according to absolute horizontal speed. An updated coordinate outside the inclusive range from -200 to 200 expires the effect.

## Compiler comparison

Moving the velocity copy into the accelerated branch and limiting the growth temporary to the final pair of stores recovered the instruction schedule. IDO emits all 118 words with six relocation bindings and a 24-byte frame. The special owner rule still includes the separate actor effects object. The private padded object matched the complete original. No guards were added or changed.

## Checks

Retail, relocated raw and padded MIPS each passed 576 cases. Half ran through the linked dispatcher with method byte 0xA3 and intercepted the release helper. The other half verified the callback result directly. Checks compared all 144 owner bytes and stack restoration across four timers, four time steps, both velocity signs and nine positions. The native 32-bit harness ran 11,284 five-update sequences at each of -O0 and -O2 with undefined-behavior traps. Both builds rejected changes to the timer gate, positive bound, absolute value and acceleration factor. No gameplay test was run.

Production Make rebuilt the owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,769 existing word guards. All 5,795 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 256 assembly functions occupy 213,480 bytes, including 119 frames for further caller and ABI review.
