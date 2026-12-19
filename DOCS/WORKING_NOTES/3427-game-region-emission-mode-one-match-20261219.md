# Note 3427 - Region emission mode one

## Behavior and reachability

func_15013C38 passes a region pointer and scaled density to D_80082F28[mode]. Slot 1 at ROM 0x2279EC selects func_1500C8D0. It returns void.

Each emission uses ten clock and random pairs plus three individual random draws. Palette 88 retains the sampled size. Palette 64 scales it by 0.7. The region sample supplies horizontal coordinates and vertical bounds. The nearer boundary limits the amplitude. Successful allocation copies 28 motion bytes to child offset 0xA8. Tests compare the 102 descriptor bytes and 24 motion bytes initialized by retail. Trailing bytes remain unspecified.

## Byte comparison

The compact object and the final slot both have 351 words and a 288-byte frame. Fourteen relocation entries bind seven verified literals at D_8009613C through D_80096154. The other 63 expected-word checks handle initialization and size stores, the flag spill, temporary registers, height calculation, and the delay slot. A nop moved from the angle calculation to initialization. All 351 words match ROM 0x39D80 through 0x3A2FB. Neighbor text and relocations are unchanged.

Raw and adjusted MIPS each agreed with retail across 672 deterministic cases with mocked helpers. Native GCC at -O0 and -O2 also passed all 672 cases. Tools commit `6534d8f9` adds 256 cases with an independent descriptor and motion model. All 41 linked regression tests passed. Live graphics and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `52831fa08699ca97b8b8e4389d1b5e7d72444063a412c8719f68b554651a3c3f`. The prediction accounts for four symbol swaps and one rotation of four symbols. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,379 / 5,513 (97.57%). Game 4,706 / 4,840 (97.23%). All 134 remaining differences are in Game with zero address drift.
