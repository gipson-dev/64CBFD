# Floor impact fragment callback matches directly

Starting at 97fef1aec, [scatterFragmentsOnFloorImpact](../../conker/src/game/generated_1B81D0.c#L55)
(func_1518AD20) emits all 291 words and 28 relocation sites directly.
Scoping the child pointer inside the impact path resolved six differences.
Reversing the chained scale initialization resolved the other two. The
strict comparison now branches directly, removing the old jump and label.
Equality and unordered heights still skip the impact and return one.

## Verification

The [verifier](../../scripts/verify-floor-impact.py) requires identical raw
and fitted code and binding maps, no ledger rows and the complete linked
retail slot. The guest fixture ran 144 cases each on the linked and freshly
bound compiler outputs. Native SDK32 tests passed 192 cases each at O0,
O2 and O3, including equality, unordered heights and failed child creation.
Changing the comparison, scale or inherited floor independently produced
the expected failures. No gameplay or hardware test ran.

## Scope search

A private screen tried moving declaration groups into narrower scopes.
Of 463 fixed-size groups, 263 produced variants, 158 had no candidate,
40 used intermediate sources and two definitions were not recognized.
The compiler accepted 9,231 of 9,648 attempted variants or batch entries.
The other 417 entries belonged to failed batches. Whole-unit replay of 17
promising candidates identified func_1512C490 as the next direct-match
lead. Moving yaw and pitch into the view setup block removed 17 raw
differences in that replay. No credit is assigned before full verification.

All four neighboring functions compiled unchanged. The private link reproduced
the ELF and binary. Targeted production Make preserved all 1,475 object
hashes, ELF, binary, map and progress CSV. All 5,919 linked routines matched.
The complete 67,108,864-byte US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
