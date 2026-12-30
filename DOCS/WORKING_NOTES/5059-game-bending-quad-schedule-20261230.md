# Game bending quad schedule

The [slot 3 callback](../../conker/src/game_169510.c#L1035) emits 199 of 231 words directly, up from 170. IDO folds the jump between the third vertex's Y and Z stores. The upper corners now need fewer register and spill corrections. The callback keeps its 144-byte frame and all 15 bindings. The remaining 32 guards still cover copy spills, floating-point register choices and scheduling.

## Verification

- The [Note 2169](2169-game-bending-quad-match-20261107.md) expression check verified the 48-word upper corner calculation, including five ordered stores. Applying its independent normalization to the new raw body reproduced the fitted bytes. All 58 other functions stayed unchanged under the ordinary and basis compiler profiles.
- The [callback suite](../../tools/tests/test_game_bending_quad_1513f114_match.py) replayed the current artifacts. The guest model covered all 231 words in 746 cases per fitted and retail body, with 700 valid-object raw cases. The renderer ran 290 cases per body and entered the target 128 times. The 1,068 fault cuts apply to fitted and retail code. Private raw spill behavior can differ.
- Native C passed 627 cases per profile at -O0, -O2 and -O3. Independent links checked all 15 bindings at two address layouts.
- The private object and ELF matched the baseline. Production Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions match without drift. The 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

All 29 removed guards modified instructions. Guard-free coverage remains 5,086 of 5,919. Assembly and port code are unchanged.
