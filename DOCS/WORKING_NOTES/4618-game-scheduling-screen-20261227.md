# Game instruction scheduling screen - 2026-12-27

At 9eb2fa413, 40 of 925 guarded Game functions have the same multiset of expected and replacement words without insertions or omissions. Fresh IDO output narrows that to **34 candidates covering 364 guard rows**. In each case the entire function has the same words paired with the same relocation kinds and symbols, including duplicate occurrences. Exactly the guarded offsets differ. This screen does not establish that the order is safe to change. Keep all guards until the source, caller, behavior and production checks pass.

Run [screen-game-schedules.py](../../scripts/screen-game-schedules.py) with python3 -B in the project WSL environment after building the US target. It reads the forced Make plan, follows split translation units and regenerates asm-processor inputs in temporary storage. It compares each fresh body with the fitted object and checks the complete linked ELF slot against the US binary. It does not check HI/LO pairing under alternate link layouts.

## Next source experiments

- Start with func_1501E2F8. All 17 differences are in the opening 19 words. Test the placement of the slot copy relative to the four table bases and callee saves. Keep the loop and call sequence intact.
- In func_151D69B4 the first emitter already matches. The second setup begins diverging at word 78. Moving the two chance stores together or to the end did not improve the 52-word difference. Keep the position reread after the first emitter.
- In func_1503D774 a direct return schedules the final store correctly but adds a register move after the helper. The existing source has the correct length. In func_1505A3A8 reversing the multiplications also changes argument registers.
- For func_151C5280, inlining both draws grows the frame from 224 to 232 bytes. Interleaving each axis calculation restores the frame and both sample offsets but loses instructions in the fallback path. For func_151B48DC, computing the step before a single ten-point loop reads the scale too early for the first-point alias cases. Neither change was installed.

## Confirmed permutations

| Function | Guard rows | Raw words | Fitted owner |
| --- | ---: | ---: | --- |
| func_1503D774 | 2 | 36 | generated_6A3D0 |
| func_1502378C | 2 | 54 | generated_49D30 |
| func_151D40D4 | 2 | 133 | generated_200930 |
| func_1505A3A8 | 2 | 137 | game_83300 |
| func_151A4A38 | 2 | 170 | generated_1D0840 |
| func_151D5E90 | 2 | 200 | generated_203340 |
| func_150E4550 | 2 | 246 | generated_111670 |
| func_15119FC0 | 2 | 276 | generated_142560 |
| func_150CBF80 | 2 | 430 | generated_F9430 |
| func_150A7CB0 | 3 | 20 | game_D5160 |
| func_1518C69C | 3 | 109 | generated_1B8F40 |
| func_1507C22C | 5 | 62 | generated_A9260 |
| func_1503B840 | 5 | 71 | generated_68C70 |
| func_15140190 | 5 | 134 | game_169510 |
| func_150D01A0 | 6 | 69 | generated_FC5F0 |
| func_150D0534 | 6 | 70 | generated_FC5F0 |
| func_151AE984 | 7 | 76 | generated_1D92F0 |
| func_150C01DC | 8 | 185 | generated_EC420 |
| func_15104C44 | 8 | 237 | game_131F30 |
| func_15178268 | 8 | 314 | generated_1A5440 |
| func_151BA518 | 8 | 715 | generated_1E73B0 |
| func_151A4590 | 9 | 42 | generated_1D0840 |
| func_15036570 | 9 | 213 | generated_63A20 |
| func_150E0870 | 11 | 220 | generated_10DD20 |
| func_1514A6A0 | 11 | 303 | generated_176A00 |
| func_150B6110 | 13 | 208 | generated_E2DA0 |
| func_15084D70 | 16 | 424 | generated_B21B0 |
| func_1501E2F8 | 17 | 66 | generated_49D30 |
| func_151AABC4 | 18 | 126 | generated_1D6E80 |
| func_150CA150 | 20 | 504 | generated_F5800 |
| func_15080828 | 27 | 240 | generated_AD9B0 |
| func_1516DB90 | 33 | 762 | generated_19A8B0 |
| func_150C1F60 | 38 | 204 | game_EF410 |
| func_151D69B4 | 52 | 146 | generated_203E20 |

## Additional object differences

func_15007168, func_151B1B34, func_1500F40C, func_15036148, func_151B8DB0, func_1512C490. Check the compact object and pool bindings before treating these as scheduling work.

## Baseline

No source or guard edits. C without word guards remains 4,938 of 5,919, including 4,321 of 5,246 Game, 437 of 492 Init and 180 of 181 Debugger. The ELF, map and binary matched the Note 4617 hashes. The independent US ROM check passed for all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay test ran.
