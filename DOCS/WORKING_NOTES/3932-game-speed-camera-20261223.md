# Speed camera callback - 2026-12-23

func_15130230 dispatches func_150D1530 through D_80089670[20] at 0x800896C0. The aligned target word occurs once in the decompressed US image at 0x22E180. No direct Game JAL was found. The callback takes a struct108 camera pointer.

State 0x40 bypasses all work. Flag 0x80 at 0x5F0 selects the active path. Horizontal velocity is clamped to 0 through 170 and scaled by D_800A08D0. A successful slot 3 request updates flags and two halfwords. Distance and offsets still update on failure. The level 50 script group uses four IDs and a separate final check for bit 0x1000. Other levels use five IDs. The inactive path clears three offsets on successful release.

## Verification

The original slot is 184 words including alignment. IDO emits 182 words with the 56-byte frame and all 13 retail bindings. Eight guards schedule three clamp setup instructions, move the offset store before its branch, insert the empty delay slot and adjust three branch distances. Alignment supplies the last zero. The linked match still depends on these guards.

Retail, raw IDO and padded MIPS each passed 2,048 cases directly and 2,048 through the dispatcher. The comparison covered full camera records, helper order and arguments, both slot outcomes, level selection, flag paths and eight speeds including negative zero and both clamp boundaries. The three helpers were modeled. Native SDK32 tests at -O0 and -O2 reproduced the output fields and caught mutations to the clamp, request flags and fallback angle. No gameplay or host-port acceptance is implied.

The production owner and ELF matched the independent prediction changing only the named symbol size from 736 to 732 bytes. The 1,474 other objects, map, decompressed image and 189,088 protected Game bytes stayed identical. The complete US ROM passed at 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. All 5,876 converted functions match. The original 541 slots now include 175 remaining assembly routines totaling 134,876 bytes with 39 frames awaiting review. The guard CSV contains 96,146 rows.

The separate projectile candidate func_15073FA0 stays private. Disabling constant registers increased its owner-pointer relocation count from 18 to 36 against 20 retail. None of 128 tested pointer variants with that flag restored the count.
