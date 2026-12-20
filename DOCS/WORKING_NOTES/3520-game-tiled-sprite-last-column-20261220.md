# Last-column indexing in the tiled sprite draft - 2026-12-20

Tools `9c4774c7` changes the [division draft](3519-game-tiled-sprite-divisions-20261220.md) to use `sourceWidth - (col - 1) * fullWidth` inside the `++col == columns` branch. The branch guarantees equality of the two values. The 421-word body now matches 202 retail words directly. The test checks the subtraction and the two additional matching instructions.

Words 227 and 398 store and load a1 at sp+176. Retail uses this pair for the updated column index. The draft uses it for firstHeight and stores the column index at sp+304. The register lifetime still differs. The draft's column branch remains at 400 targeting 160. Retail branches at 401 to 162.

A zero-based trial with a last-column test against columns - 1 reproduced both integer division checks and the 422-word length. It shifted the tile descriptor from sp+224 to sp+228 and matched only 159 words. Keeping a separate previous-column variable and updating screenX directly delayed the texture spill to word 156 with the standard profile, but moved the call to 277. Neither trial replaced the verified drafts.

Both IDO owner tests passed. DivisionOwner passed the 4,096 paired guest cases, both native optimization levels and mutation checks, the callback integration suite and the isolated Make link. The call remains at word 270, all 18 neighbors are preserved and the linked slot retains one zero word after the body. No production change or match credit.
