# Carried actor update - 2026-12-23

Converted func_150562FC in conker/src/game_83300.c. The calls at 0x150526F8, 0x150B1A94 and 0x150C367C each pass one actor and ignore the result. All three callers now declare the same void signature.

The encoded carrier index starts at 100. Types 0x57 and 0x8C return before frame synchronization when the updated timer is below ten. The animation header points back to the row table through the word at -8. In water the second clip only overrides the selected variant when present. The signed height is inline at model offset 0x25A. Integer division by 100 truncates the lift before scaling it over the first fourteen ticks. Carrier state 21 uses lookup key 57 and a separate positioning path.

## Verification

- Raw IDO emitted 399 words with a 0x88 frame and 23 relocations. The 74 guarded edits cover the carrier spill, scheduling, projection arguments, animation rate conversion and address calculation. They split the 0x25A displacement into 0x240 plus 0x1A, fold the zero pitch transfer into an immediate argument and restore a delay in the unsigned conversion. The padded object matches the previous object exactly.
- scripts/verify-150562fc-carry.py ran 3,960 cases per image starting at the three actual jump instructions. Retail, raw IDO and linked code agree on actor and carrier records and observed helper calls. The row lookup runs directly. Frame copying, turning, projection and playback are simulated. Changes to immunity, the timer limit and the default key were detected.
- The private 32-bit C harness passed 248 cases per optimization level at -O0, -O2 and -O3 with undefined behavior traps. It rejected three incorrect controls. Gameplay remains untested.
- Targeted production Make reproduced all 1,475 objects, the ELF, link map, both binaries and 189,088 protected bytes. Only the target language changed in the progress CSVs. Independent US ROM reconstruction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,898 converted functions match after linking. There are 95,836 guard rows and 4,108 guard-free functions. The inventory has 153 assembly slots (111,552 bytes) and 16 Game frames left for review. No host-port source change.
