# Game animation sound schedule

[dispatchAnimationSound](../../conker/src/game_981E0.c#L615) (func_1506BF5C) decodes a packed command, filters the actor and selects the sound and volume. IDO folds a jump just before the surface lookup that can update volume. The raw function now matches 72 of 244 words directly. The remaining 172 guards are a strict subset of the previous 182 offsets.

## Verification

- Checked each remaining word and relocation pair. Offsets 0x18C, 0x190, 0x194, 0x19C, 0x1A4, 0x1A8, 0x1AC, 0x1B4, 0x1BC and 0x1C4 now match directly.
- Confirmed retail calls at 0x1506BF44 and 0x1506C400. With modeled sound helpers, 4,096 commands produced identical state and event records across retail, raw and assembled guest code. Each 262,144-byte result matched the [native test digest](../../tools/tests/test_game_animation_sound_dispatch.py) at -O0, -O2 and -O3. This verifies dispatch behavior without evaluating audio playback.
- All 325 neighboring raw functions were unchanged. The independent object and ELF matched the baseline. Production retained 1,475 object hashes, ELF, map, binary and progress CSV.
- All 5,919 converted functions matched with zero drift. The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The separately recompiled PC port needs no scheduling change.
