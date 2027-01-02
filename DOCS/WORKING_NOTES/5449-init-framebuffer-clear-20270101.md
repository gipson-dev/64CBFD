# Init framebuffer clear drops 36 guards

Starting at 52ebb1f50, [clearBothFramebuffers](../../conker/src/init_39C0.c#L28)
(func_10003ACC) snapshots the first buffer, derives one signed pixel count
and uses it for both loops. A separate cursor keeps the initial pointer
and the walking pointer distinct in C. The second buffer pointer is read
only after the first fill. IDO emits 57 of 64 words directly with all six
bindings unchanged. Seven guards remain at 0x18, 0x2C, 0x30, 0x34, 0x38,
0x6C and 0x74 for the first loop and its entry. No new offsets were added.

[The verifier](../../scripts/verify-framebuffer-clear.py) ran 210 guest
cases on each of the raw and fitted images. A new overlap case writes
two pixels across the pointer slots. The first fill changes the second
destination from 0x80100002 to 0x80110002. Only the new destination
receives the second fill. The SDK32 checks passed 52 native pairs per
profile at O0, O2 and O3. Hardware was not tested.

The private link matched the production ELF and binary. Targeted Make
preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched. The complete US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
