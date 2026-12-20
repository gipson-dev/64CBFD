# Note 3446 - Transition effects

## Behavior and caller

The direct call in func_1511C638 passes the transition index from the high bits of the child field at 0x3C and slot 255. Retail assumes a valid index into three position and heading records. The ID pairs are (0, 1), (2, 3) and (4, 5). The routine triggers a player action, a burst and one or two randomized effects, submits a wide packet and two spray variants, then uses the heading to place particles and plays positional sounds 231 and 34. The alternate CBFD-Recompiled draft guided the investigation. Packet layouts follow the recovered providers, including the 64-byte view consumed by func_150B3F5C.

## Match and validation

IDO emits the complete 477-word routine with a 504-byte frame. 416 words match directly. The 61 guards preserve the instruction multiset in three windows after accounting for a closed s2/s3 exchange. They normalize the spray copy and angle, particle opacity and paired ID copies including both HI16/LO16 relocation pairs. The compact float 0x3C1D89D9 maps to D_8009FB5C through the slice Makefile setting. All 1,908 bytes match ROM 0xDFBF0 through 0xE0363. The other five functions retain their text and relocations.

Retail, raw and guarded MIPS agreed in 1,024 cases with modeled engine helpers. The native 32-bit harness used modeled constants and ran 1,024 cases each at -O0 and -O2. Tools commit ec61c59d checks the three linked presets, both loop counts, particle submissions and sounds. All 60 tests passed. Rendering and sound playback remain untested.

The independent comparison accounted for 69 reordered symbol records. Predicted, isolated Make and production ELF SHA-256 is `bbe1c759fb370082d4661700827e6ddb6ad3b44f8b61052d414db6b6a2d2100b`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

Total 5,398 / 5,513 (97.91%). Game 4,725 / 4,840 (97.62%). All 115 remaining differences are in Game.
