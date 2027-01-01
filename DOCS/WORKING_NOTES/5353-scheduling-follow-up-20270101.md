# Game and Init scheduling follow-up

At 3d14a6818, the first three entries in the guard ranking overlap
[Note 5346](5346-two-word-scheduling-screen-20270101.md). Ranking counts
remaining edits and their span. It does not track previous experiments.

I screened 4,880 source variants using the Make compile flags for each
owner. Counts include equivalent spellings. Renamed copies ran in batches
of 32 for scale and 48 for rebound and Init. The rejection test compared
instruction bytes to the fitted object before relocation. No candidate
passed, so there was no new relocation, runtime or production link audit.

| Function | Trials | Findings |
| --- | ---: | --- |
| [buildScaleMatrix](4619-game-scale-matrix-20261227.md) | 1,488 | The standalone control differs at +0x40 and +0x48. Moving the identity store, varying store access and block boundaries (864), then chaining zero assignments or varying the final stores (624) never reproduced all 76 bytes. |
| [initializeAudioChannelState](5102-init-channel-slot-order-20261230.md) | 2,816 | Saving the channel comparison across pointer advances and clears (1,408) left at least four differences, including a changed stack slot. Moving the state80 increment across the advances and clears with folded boundaries (1,408) still left +0xBC and +0xE0. |
| [updateGroundReboundEffect](4839-game-ground-rebound-20261229.md) | 576 | The control reproduced the +0x1B8 and +0x1BC swap. Caching the amplitude before or after the second random call, changing its width and varying the byte mask and block boundaries did not improve it. |

Next inspect func_150E4550 at +0x2A4. Retail reloads the ground style
before loading the slot sentinel. Check the style lifetime across calls
before varying the sentinel expression. Preserve both guards until the
owner compiles and links without them.
