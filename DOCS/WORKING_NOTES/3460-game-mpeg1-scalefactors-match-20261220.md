# Note 3460 - MPEG-1 scalefactors

## Behavior

func_151F63C4 calls func_151F4F38 at 0x151F63FC with the decoder, granule and channel. The decoder selects bit widths, reads long, short or mixed bands through func_151F8960 and handles group reuse in the second granule.

## Verification

The codec -g profile matches all 533 words directly with no guards. The function grew from 992 to 2,132 bytes within its slot. Unicorn used the retail bit reader and verified tables for 4,096 synthetic cases covering both channels and granules, four block configurations, 16 width indices and 16 reuse masks. The independent model checked read sequences, buffers, return and stack. Native 32-bit tests used a controlled reader for 4,096 cases each at -O0 and -O2. All 74 selected tests passed including the regression in tools 56e3c3c4. Audio playback remains untested.

Predicted, isolated Make and production ELF SHA-256 agree at `d8d94c7c8c394fe01c7a0812b969604d4d0deda4980154314f757f5a079e0af6`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. No symbol-table reorder was needed.
