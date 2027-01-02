# Ground splash register and stack experiments

At ffdc11f2e, the production IDO recipe for
[scatterActorGroundSplashes](../../conker/src/game/translation_units/ground_splashes.c#L13)
emitted 165 words. Comparing words and relocations with the guarded target
confirmed exactly two differences.

| Offset | Current raw word | Separate area and retail word |
| --- | --- | --- |
| +0x6C | 0x460C3582 | 0x460C3502 |
| +0xA8 | 0x46163582 | 0x46143582 |

The split computes area = D_800A460C * radius * radius before the random
draw and uses area as the final factor of count. It recovers f20, but
changes the frame from 224 to 232 bytes. All 26 differing words involve
the frame or stack offsets. The point, probe and ground addresses move
up four bytes each. Parameter homes move up eight. Relocations agree.

| Private source experiment | Trials | Best difference count |
| --- | ---: | ---: |
| Insert area at each declaration boundary with or without register | 12 | 26 |
| Derive ground.vertices directly with a separate area | 5 | 64 |
| Separate area and vertex pointer scopes, vary later declarations | 28 | 32 |
| Reuse a point, ground or probe field for area | 5 | 136 |

Trials include repeated declaration orders. Counts compare words by index
and add the length difference. The two scopes alone did not recover stack
reuse. Future experiments should check the 224-byte frame and point offset
0x9C first, then the two floating-point instructions. Avoid repeating the
declaration permutations above. Keep both guards and the original random
draw order. No source or matching credit changed.
