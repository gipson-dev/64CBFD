# Buffer allocation tag guards - 2026-12-23

## func_151D5E30

The four-slot loop tests each word before assigning the occupied slot to a local. IDO keeps the value in v0 and copies it into a0 in the null branch delay slot. This eliminates the three guards at +0x20, +0x24 and +0x28. All 23 words and the call relocation match directly. The Init helper func_100043B4 updates the high byte of the preceding allocation header to tag 3 under an interrupt mask.

Seven Game JAL sites pass the group address in a0 at 15106EE0, 1513CA54, 151478DC, 15149324, 15156FA0, 151A856C and 151B4C2C. Extra arguments at some sites are unused. No pointer to this function was found in the US image.

## Verification

Retail, raw IDO and padded MIPS each passed 1,024 handle lists with the header helper modeled. Tests covered all occupancy masks, caller-saved register clobbering and a helper clearing the final slot during traversal. Native 32-bit -O0 and -O2 reproduced the call traces and rejected two mutations. There was no gameplay test.

All 1,475 production objects, the ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,880 converted functions match. The independent 67,108,864-byte US ROM verification passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Guard rows fell from 96,146 to 96,143.

## Open impact candidate

The private func_151D4DAC candidate has direct calls from func_150F78B4 and func_151C2EF0 and no US image pointer. Its 231-word length, 40-byte stack frame and ten relocation bindings agree. At words 118 through 120 IDO loads health into v1, branches on it and copies it to v0. Retail reverses those registers. Both paths then have the same value in both registers. All 4,096 modeled impact cases matched retail on raw MIPS and native -O0 and -O2. Keep the assembly until the remaining register differences are resolved and the production gates pass.
