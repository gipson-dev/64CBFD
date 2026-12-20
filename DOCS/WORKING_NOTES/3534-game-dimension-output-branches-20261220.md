# Actor dimension output branches

Tools commit `63628f58` keeps the [scale reuse draft](3515-game-dimension-scale-reuse-20261220.md) and adds a separate output layout for `func_1507C3E0`. Both are private. The production ELF remains at SHA-256 `61df9ac064b806a9e3483f11bf16274876f1f248ade50d72bc78887932917be8`.

| IDO comparison | Scale reuse | Output layout |
| --- | ---: | ---: |
| Direct word matches | 131 / 317 | 92 / 317 |
| Branch position, primary opcode and target | 45 / 49 | 47 / 49 |
| Jump table entries | 122 / 122 | 122 / 122 |
| Frame bytes | 160 | 160 |

## What changed

Saving the height destination on entry and accessing the argument slots through pointers moves the first two nullable stores into the retail blocks. The compiler now emits branch-likely instructions at 290 and 298 targeting 298 and 306. Their delay slots load the next output pointer from sp+168 and sp+172. Halfword stores at 296 and 304 publish height before base radius. A local volatile pointer holds the expanded radius destination. The change also shifts temporary register assignments throughout the switch, which reduces the direct match count.

## What remains

Retail puts the scaled height store at 285 and a branch at 287 with the base store in its delay slot. The alternate emits the height store at 287 and falls through. Retail tests the final pointer at 306 with a likely branch to 313. The alternate uses an ordinary branch at 308 to 315. Retail saves ra and the f20 pair, while the draft leaves those registers untouched. Keep the two drafts separate while investigating register lifetime and the final store.

## Checks

Run `python3 -B -m unittest -v tools.tests.test_game_dimension_switch_1507c3e0_study tools.tests.test_game_dimension_link_1507c3e0` on Linux with Unicorn. Both IDO outputs passed their own byte fingerprints, all three switch tables and isolated Make links. Each link preserved four neighbors and the rest of the predicted image. Each guest comparison passed 8,192 paired cases, all 64 output pointer combinations and the retail caller probes. The alternate also passed all 16 native dimension tests at each of -O0 and -O2 in a temporary harness.

No production C, patch ledger or totals changed. All 74 unmatched functions remain in Game.
