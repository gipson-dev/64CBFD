# Note 3466 - Long-block audio synthesis

## Classification

The original slice `asm/225D20.s` contains the 958-instruction transform at 0x151F8CF0 and two alignment words. Unlike the short transform in Note 3402, this entry has no explicit handwritten marker. The assembly classification is an inference from the code and its relationship to the short transform.

Among 301 US Game slots with at least 12 single-precision multiplies, only the two transforms have a NOP after every multiply. The long transform has 121 such pairs and the short one has 26. Both start with a private stack scratch buffer addressed through t0 and t1, use repeated constant loads through at, and keep the return delay slot empty. The long routine partitions 144 bytes into two 18-float buffers. It uses a fully unrolled transform and separate even and odd output paths.

## Calling convention and verification

`func_151F78B4` calls it at 0x151F7B94 and 0x151F7CFC. The first four arguments are the in-place spectral input, subband number, output and overlap buffer. The fifth argument at entry SP+16 is the window pointer. The routine updates 18 inputs, combines the first half of the windowed transform with prior history and stores the second half for the next block. Odd subbands invert odd output samples.

Tools commit `22fdb61c` checks the retail code, constants and both calls. The 512 MIPS cases exercised all 958 instructions. They covered every input basis vector with both parities, zero input and randomized windows and history. Maximum absolute deviation from the cosine definition was below 0.000008. Input changes matched exactly, and buffer guards and stack bounds held. All 80 selected tests passed. Playback and hardware remain untested.

All 3,840 bytes at ROM [0x2261A0, 0x2270A0) match without guards. The independent image prediction, isolated Make build and production ELF agree at SHA-256 `ca2ab5e354dc85a2102f96be396883f5c9d0d477c782b507516ec1fb7946b7f2`. Eight symbol entries changed order. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged.

## Recount

The C count decreases by one because the previous zero-return body was a placeholder. Exact C stays at 5,415 overall and 4,742 Game. The denominator is now 5,512 overall and 4,839 Game. The 97 remaining C differences are all in Game.
