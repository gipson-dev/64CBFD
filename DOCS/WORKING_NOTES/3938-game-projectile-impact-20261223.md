# Projectile impacts and owner commands - 2026-12-23

## func_151D4DAC

This completes the pending conversion from Note 3937. The direct calls at 0x150F7A38 and 0x151C2F30 in func_150F78B4 and func_151C2EF0 now use one declaration from game/projectile_impact.h. No function pointer was found in the US image. The trail contact exposes distance at +4, priority at +0x58 and kind at +0x59. The projectile wrapper forwards the same contact through its opaque hit argument.

Selected target IDs trigger type 9 impact audio. The function snapshots health after the audio call. Kind 3, priority 10 hits decrement health at three or more. Lower health triggers the zero-health reaction and replaces the damage command. The impact effect still runs on previously dead targets. Only previously living targets receive the directional damage event. Missing owners use index -1.

IDO emits 228 of 231 words directly, including the 40-byte frame and all ten relocation bindings. Three checked words at +0x1D8 through +0x1E0 exchange v0 and v1 in the unsigned byte load, zero test and delay-slot copy. Both versions read the same byte, take the same branch and leave both registers equal on both successors. This is a guarded C match.

## func_151D4C38

Slot 53 of D_8008A8D8 dispatches this callback through func_15149434. Scoping the flag pointer inside the matching command 4 block restores the original store and delay-slot return-address reload. All 51 words and two call relocations now match directly. Removed the six guards from Note 1817, including the inserted word. Net guard count fell from 96,143 to 96,140.

## Verification

Retail, raw IDO and padded MIPS passed 4,096 impact cases and 1,024 command cases per image. The latter exercised the retail dispatcher, every command byte and all four link comparison outcomes. Downstream helpers were modeled. Native 32-bit -O0 and -O2 traces matched and rejected three impact mutations and two command mutations. No gameplay test was performed.

Production Make rebuilt the owner and both callers. All 1,475 object hashes, ELF, map, decompressed images and 189,088 protected Game bytes were unchanged. All 5,881 converted functions match. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Remaining assembly covers 170 slots and 129,156 bytes, with 35 frames for further review.

## Next render callback

The sole US pointer to func_151D2830 is 0x8008C0E0, descriptor 60 at +8. Check func_151674F8 with its Gfx cursor, entry and signed 16-bit view. Entry1FFB70 already describes the ID, phase and fade fields updated by func_151D275C. Preserve the final four bytes of alignment separately from the 159 instruction words. The only direct helper call is func_1510D0EC.
