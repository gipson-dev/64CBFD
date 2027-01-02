# Audio frame dispatch

At 0c8651c5e, func_151F86B0 needed six instruction guards. The audio
caller in game_21FC90.c checks its status and consumes the output pointer
and count. The decodeNextAudioFrame alias keeps the existing interface.

The codec build uses IDO -g. Its six output frames start at context offset
0x2070 with a 1,160-byte stride. Indexing an array of that stride restores
the operand order at +0xDC and the register assignments at +0x10C,
+0x110, +0x118, +0x124 and +0x12C. The native path retains byte arithmetic.
The metadata read loop and callback logic are unchanged.

## Verification

- [Direct check](../../scripts/verify-codec-frame-direct.py) selects the
  codec compile recipe. All 109 raw instructions with eight relocations
  bound match the US reference. The remaining three words in the 112-word
  slot are zero alignment. Both compiler profiles preserved the other 12
  definitions and the padded object is identical.
- The MIPS model passed 1,800 cases and 199 memory fault prefixes. Cases
  exercise five output alias layouts, status values, callback replacement
  and metadata through 256 bytes. They reached 107 of 109 instructions.
  The SDK32 harness passed 1,500 cases each at -O0 and -O2. Incorrect
  frame wrapping and callback commands both failed as expected. Providers
  were simulated. These tests do not establish audible playback.
- Private link and production Make preserved the ELF and binary. All
  1,475 production objects, the map and progress CSV are unchanged. The
  linked recount matched 5,919 of 5,919. Native names, guard counts,
  Debugger floats and assembly inventory passed. The 67,108,864-byte US
  ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private trials of particle position temporaries in func_150C1A40 and loop
limits and table pointers in func_150768DC did not yield direct matches.
