# Game animation launch slots

[launchAnimationEffect](../../conker/src/game_981E0.c#L975) now declares the joint matrix pointer before the launch variant and initializes the offset after the declarations. IDO places the variant at SP+0x54, the optional origin pointer at SP+0x50 and the command 3 position at SP+0x44. The joint matrix pointer uses SP+0x58 and still needs guards for the retail SP+0x3C spill and reload.

The [original match](3927-game-animation-launch-angles-20261223.md) used 121 guards. The new build emits 171 of 287 words directly and needs 116 guards. Five previously guarded positions match and no new guard positions were added. The 160-byte frame and 34 raw relocation sites remain unchanged.

## Verification

- The [launch verifier](../../scripts/verify-animation-launch.py) checks the two opening stores, each moved stack access, the ledger, all 18 switch destinations, the animation event 11 table entry, the direct call at 0x150704DC and the complete linked slot.
- The launch harness replayed commands 0 through 19 across 64 state combinations, using both entry paths. Retail, raw and fitted MIPS agreed on the 93,312-byte helper trace. Both 32-bit native builds at -O0 and -O2 agreed across all 1,280 cases and rejected the wrong joint and wrong variant controls. Helpers were modeled. Gameplay was not tested.
- Sixteen independent GNU links exercised raw and fitted relocation layouts. The four compilation recipes retained their neighbors and literal pools. The fitted object and all 327 neighbors stayed unchanged.
- Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress. The linked recount remains 5,919/5,919 with zero drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The guard ledger has 75,634 rows overall and 68,589 in Game.
