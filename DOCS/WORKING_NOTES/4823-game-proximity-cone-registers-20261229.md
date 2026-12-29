# Game proximity-cone actor search

[selectNearestActorInCone](../../conker/src/game_A28B0.c#L530) (func_150768DC) emits 150 of 160 words directly. Comparing the candidate ID first matches retail load order. Capturing the selected slot after the lookup and reading the script byte directly recovers the register assignments used to update the selected actor. The search still visits slots 0 through 24, excludes the current actor and preserves the strict distance comparison.

The remaining ten guards only rename registers. IDO uses s5 for the current actor index, s6 for the ID policy address and fp for the loop bound. Retail uses fp, s5 and s6 respectively. The 88-byte frame and all 19 relocations are unchanged. No new guard offsets or replacements were needed.

## Verification

After a US build, run `python3 -B scripts/verify-proximity-cone.py` in WSL. The [verifier](../../scripts/verify-proximity-cone.py) checks the register fields, guard coverage, bindings, linked and retail code, command 0x4B pointer and the 103-word dispatcher slot.

Replayed the [Note 2238](2238-game-proximity-cone-actor-search-guarded-match-20261110.md) models with the new objects. The 105 cases per body passed on raw, fitted and retail code with 158 of 160 words exercised per body. Twelve rebased cases passed. The dispatcher ran 126 times and entered the target 114 times. Script lookup and the next handler were modeled. Native SDK32 UBSan builds at -O0, -O2 and -O3 each passed 105 cases and detected 18 mutations. Hardware gameplay was not tested.

Independent fitting reproduced the entire 211-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
