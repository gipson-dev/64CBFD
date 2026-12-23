# Linked billboard trail update

Recovered func_150D3A68 in generated_100810.c. The aligned retail scan found no direct JAL and one pointer at ROM 0x22ED30. The corresponding word at 0x8008A270 is D_8008A23C[13]. The dispatcher func_15147740 selects this table with owner byte 0x30, passes the owner at 0x15147820 and treats zero as expiration.

## Behavior

The callback rejects a deleted or recycled actor. A failed transform hides both billboards and clears the endpoint flag. A transformed pair updates both positions and enables the billboards. A vertical fallback keeps them hidden. The first valid sample resets the previous point before measuring distance. When the ring fills, advancing its head discards the oldest point.

The state used by the sound callback in Note 3914 depends on actor field 0x44 or controller byte 3. The controller thresholds are strictly above 20 and below -20. Entering state zero calls func_150D4D58 with the lower point, motion or D_800A5480 fallback, actor field 0x40, slot and context. The state two transition check has no side effect in retail. The value at link offset 0x18 is the target for interpolation of offset 0x14, so the shared field is now named targetWidth. Interpolation continues even with no positive tick.

## Verification

The 346-word raw body has a 136-byte frame and 18 relocation bindings. Sixteen guards restore the link reload schedule, one width load in a branch delay slot and the associated branch distances. All 347 words match. Total guard count is 95,229.

Private tests in conker/build/asm-3915-private compared 1,536 cases on retail, raw and padded MIPS. Half entered through the retail dispatcher. Modeled helpers covered identity failures, all endpoint outcomes, missing billboard pointers, ring wrap, threshold boundaries, motion fallback and expiration. The native tests reproduced the 336,224-byte trace at -O0 and -O2 and detected both threshold and ring mutations. Gameplay visuals remain untested.

All 1,475 objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,860 converted functions match and the independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 191 remain in assembly totaling 148,256 bytes with 54 frames for further review.

## Next related functions

The new C caller reaches func_150D4D58 at 0x150D3F34. Two neighboring callbacks have retail pointers at 0x8008A288 for func_150D3FD4 and 0x8008A2D8 for func_150D4300.
