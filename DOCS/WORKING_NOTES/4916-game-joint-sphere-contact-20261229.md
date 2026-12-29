# Game joint sphere contact

[queryJointSphereContact](../../conker/src/game/generated_AE1D0.c#L24) (func_15080D20) emits 140 of 219 words directly, up from 136 in [Note 4855](4855-game-joint-sphere-contact-20261229.md).

Read the sphere table base before its count. In both distance checks, add the Y and X squares first, then add the Z square. This exchanges the operands of the first addition without changing the grouping or either comparison. IDO emits the part-index shift at word 56 and the retail multiplies at 108, 172 and 174. No new guard sites were introduced. Two existing guards at 57 and 110 check different raw words. The 208-byte frame and 18 bindings remain intact. The high half of D_80086C60 still needs to move from word 96 to 92.

The [regression](../../scripts/verify-joint-sphere-contact.py) checks the new raw digest, 79 remaining guards, four direct words, the linked slot and the static caller pair. Retail and raw IDO agreed across 128 fixtures covering 212 of 219 words. The seven other words are fallback paths for unsigned conversion. The native fixture passed at -O0, -O2 and -O3 and rejected six controls. The fixture models trigonometry, transforms and contact submission.

Separate scratch trials for func_151B9690 and func_151C5280 did not recover the two remaining stack guards in either function. Inlining both attachment draws grew the frame to 232 bytes. Moving the radial speed local disturbed the RGB spill locations.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
