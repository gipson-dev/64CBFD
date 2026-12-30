# Game channel preset initializer

[initializeChannelPreset](../../conker/src/game_36680.c#L647) keeps a pointer to the channel value and reuses the preset argument for the final pair of base bytes. The temporary holds a byte or its decrement, so its range is -1 through 255. Storing -1 to the unsigned byte produces 0xFF. The reset of the enable flag and the base-byte lookup use separate arrays. IDO preserves the retail memory access order.

Twenty words now match directly and five different words require guards. This leaves 47 guards in the 97-word function. All 32 raw relocation sites are unchanged.

## Verification

- Run `python3 scripts/verify-channel-preset.py` in the US build environment. It checks the raw and fitted instructions, guard coverage, linked and retail bytes, caller window and 3,240 ordered memory comparisons.
- Private MIPS tests visited every word. Raw and retail memory and access traces also agreed at 27 fault boundaries. The caller passed 3,240 cases and 32 separate 15-channel loop fixtures. The full parent was outside those windows.
- Native 32-bit O0, O2 and O3 profiles with UBSan each passed 3,240 cases and rejected 12 negative controls. The tests used synthetic backing for 256 preset records.
- Sixteen GNU link rebases passed. All 81 neighboring functions and all 1,475 fitted objects remained unchanged. The independent and production ELF files agreed byte for byte.
- All 5,919 converted functions matched with zero address drift. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
