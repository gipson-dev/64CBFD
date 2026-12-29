# Game interaction movement

[selectInteractionMovementClip](../../conker/src/game/generated_90840.c#L565) (func_15064B94) emits 897 of 946 words directly, up from 894 in [Note 3775](3775-game-interaction-movement-animation-20261222.md).

Set clip 0x4E after computing the running rate. IDO now initializes t8 to 0x2D and loads the upper half of 9.0f into at before the branch. Word 873 sets v1 to 0x4E in the ordinary delay slot. The branch reads t5, so the three independent writes at 870, 871 and 873 finish on both paths. All other raw words and the 114 relocation sites remain unchanged. A separate blend trial moved the bias relocation and introduced new mismatches. Keep the current blend order.

The [regression](../../scripts/verify-interaction-movement.py) preprocesses the source using the Make recipe and checks the branch, 49 guards, linked slot and call at 0x1504C2E0. The neighboring command routine retains its separate -Olimit 5000 compilation. The size warning for that neighbor in the default compilation does not affect the selected command object.

A focused retail and compiler comparison entered through the original caller with 360 combinations of velocity, threshold, run disable, previous clip and controller button. Both streams agreed on return, helper calls, actor memory and the transition global. The running branch executed 108 times, including 36 fallthroughs. A native 32-bit fixture checked clip, rate, blend and the actor byte across 360 cases per profile at -O0, -O2 and -O3. Helpers were modeled. These tests focus on the changed branch and do not repeat the full historical interaction corpus.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
