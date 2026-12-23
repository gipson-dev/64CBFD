# Blood sprite constructor and scattered drops

The single direct call in func_150265CC at 0x15028358 supplies a two-float origin, size, acceleration, stretch, two opacity bytes, four signed halfwords, a channel byte and a context. The call delay slot passes the channel on the stack. The caller discards the result. The constructor returns the main allocation pointer, including NULL on failure. No aligned function pointer was found in the US image.

The main sprite uses resources 58 and 59. Only 58 consumes the extra flip draw. The sprite factory copies an 88-byte descriptor and reserves an extra 24 bytes for the motion state consumed by callback 3, func_15135BF8. Allocation failure skips the motion copy and all drop draws. On success the constructor uses the returned descriptor dimensions to scale the drops. Each iteration above one draws an angle, samples two directions a quarter turn apart and selects resource 60 or 61 with independent flips.

IDO emits 327 words with a 376-byte frame and 41 relocations. Thirteen guards bind three scale literals, move two stores ahead of their calls, restore empty delay slots and preserve three branch targets. The three shifted compact constants or table references in func_15136404, func_15137610 and func_1513A5E0 keep their retail destinations. The padder rejected deliberate instruction and relocation mismatches. Both the updated caller and the padded owner matched their baselines.

Private tests executed the retail call instruction and delay slot with controlled arguments and instrumented allocation, angle, copy and RNG helpers. Each of 256 cases compared retail with the relocated compiler output and native 32-bit builds at -O0 and -O2. The final seed set exercised all 14 resource and flip combinations. Comparisons covered draw order, initialized descriptor fields, motion bytes and return values. Both native profiles detected changes to the drop threshold and angle offset. Uninitialized padding and visible gameplay were outside this test.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,832 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 219 remaining assembly functions occupy 181,960 bytes with 80 frames for further review.
