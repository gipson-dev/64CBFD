# Game water buoyancy schedule

[applyActorWaterBuoyancy](../../conker/src/game_83300.c#L1200) (func_15058F24) updates vertical motion when an actor enters water, settles near the target height or exits. The single direct call at 0x15059248 supplies the actor, blend and 1.0f. The function overwrites the third parameter before use to preserve the original blend for entry.

Building on [Note 494](494-game-water-buoyancy-response-match-20260929.md), the C now separates height error, settling correction and velocity limit, simplifies the water gate and removes a dead branch. IDO matches 116 of 135 words directly, up from 105. The 19 remaining guards change floating-point register fields only. The 16-byte frame and both relocations for D_800994A4 are intact.

[The regression test](../../scripts/verify-game-water-buoyancy.py) checks the compact IDO output against the fitted object, linked ELF and retail bytes. It replays 3,360 inputs through the retail call with both code bodies and compares position, velocity, gravity and water state with native C at -O0, -O2 and -O3. Four controls perturb entry scaling, positive and negative limits and the water threshold.

The fitted owner and independent link match the baseline byte for byte. Production retained 5,919 of 5,919 linked matches and 132 assembly entries. The full 67,108,864-byte US ROM matches retail with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. This check covers the N64 decompilation only.
