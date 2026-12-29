# Game resource query - 2026-12-28

[queryResourceRecordsAlongSegment](../../conker/src/game/generated_1188E0.c#L29)
(func_150EB484) now emits all 100 words and 16 relocation sites directly
from IDO. This removes all 23 guards from
[Note 2705](2705-game-resource-record-query-match-20261125.md).

The priority loop indexes the four entries directly. Its local index
survives callbacks, while the resource table base is reloaded for the
effect. IDO folds division by one after preserving the signed loop
comparison. The ordinary comparison alone changed the branch and its
delay slot. Keeping the secondary cursor initialization on the same
line as the loop restores address order. Declaring the context last
restores the 80-byte frame. All three neighboring bodies and their
relative relocations stayed fixed.

## Verification

The [verifier](../../scripts/verify-resource-query.py) compares fresh
compiler output with the fitted object and checks the linked instructions
and lookup data against the US image. The 1,120 guest cases visit all
100 words. Ten vector wrapper cases and 160 cases through the caller
window in func_15081E78 check argument forwarding and return handling.
The window covers the prologue, call region and epilogue only.

The updated native fixture runs the installed query and gate with
modeled geometry and effect providers. All 4,480 cases passed at each
of O0, O2 and O3. All eight negative controls were detected.

Independent fitting and linking reproduced the previous object and ELF.
Production verified 1,475 objects, 20,292 symbols, 848 native names, 132
retained assembly entries and 5,919 linked matches. The complete
67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
