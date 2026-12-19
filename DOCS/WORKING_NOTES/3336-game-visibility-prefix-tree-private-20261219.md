# Note 3336 - Visibility prefix tree and row cursors

The caller in `func_150025FC` supplies row width, row count, compressed bytes and a codebook. The last argument starts with the allocation size followed by 256 pairs of 32-bit code and length. The consumer in `generated_D3040.c` reads the resulting cursor and tree globals.

## Reconstruction

`func_15018500` allocates six-byte nodes. Each contains a signed symbol and two signed root-relative byte offsets. The root starts at -1 with both links zero. Skip zero-length codes. Insert each symbol most significant bit first. On a collision, look up the old symbol's original code. Copy its leaf into the next free node and turn the previous leaf into a branch for each shared bit. At the first differing bit allocate the old leaf before the new one. Allocation order affects the stored offsets.

`func_150183D0` saves the stream and allocates four bytes per row. Record the byte offset and remaining bits before decoding each row. The initial pair is 0xFFFF and zero. Advance the byte offset only on refill. Walk from the root once per column, consuming the most significant remaining bit first.

## Evidence and limits

The private N719 directory under `conker/build/game-next-function-150183d0-n719-private` contains two IDO variants. The initial single-argument helper produced 67 and 114 words. Forwarding all four arguments in `abi.c` produced 69 and 117 words and restored the call at 0x15018408. The guest hook checked all four argument registers and return address 0x15018410 at helper entry.

For each variant, 1,024 deterministic cases (seed 719) used complete prefix trees of 2 through 256 symbols, shuffled code assignments, positive widths and 1 through 12 rows. The guest harness ran retail ROM bytes at offset 0x45880 with a simulated allocator. It checked allocation arguments, three global pointers, all code paths, independently calculated cursors, and equality of the output buffers including untouched space. Native 32-bit O0 and O2 each reproduced 3,194,880 output bytes after endian conversion. Four deliberate cursor mutations produced different output. Malformed inputs, real allocator behavior and gameplay remain untested.

Retail uses one 56-byte frame and a helper that saves its return address in s4 and reloads the book from the caller's stack. The four-argument C variant allocates separate 72-byte and 96-byte frames. Its helper exceeds the 116-word slot including padding. Preserve the interior jumps from Note 2970. Fitting the length alone cannot establish equivalent stack behavior. Keep both routines private pending a shared-frame solution. No production credit or denominator change.
