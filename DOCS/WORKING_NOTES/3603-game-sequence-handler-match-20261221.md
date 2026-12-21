# Final sequence event handler

## Caller and behavior

`func_15029BB8` in `generated_50D80.c` replaces the zero-return placeholder at ROM 0x57068. The queued event router `func_1502A8A0` calls this handler at ROM 0x57EF8 and 0x57F84. The ninth argument carries group flags. The tenth word at caller stack offset 0x24 selects ordinary playback or state restoration. The alternate game_50D80.c draft had only nine parameters and used word loads for byte and halfword fields. The recovery uses the project's eight-byte sequence record and the retail argument widths.

Tags 6 and 10 allocate a 16-byte sound state, resolve fade markers and register `func_150238D8`. Tag 8 controls music. Tag 2 can switch the active animation before computing playback rate from the clip duration. Tag 5 handles fades and other timed effects. Recognized tags return one even when an action is suppressed. Unknown tags return zero. The first two handlers in the same file remain separate work.

## Matching evidence

IDO -O2 -g3 emits 826 words, a 208-byte frame and all 41 calls at retail positions. Direct binding matches 739 words. The test independently derives the 87 expected-word adjustments for the sound state write order, animation and palette temporaries, the moved D_800C3C8A relocation and a final t8/t9 exchange. Both normal and no-unroll object recipes ran. The latter continues to supply only `func_150241B4`.

All 3,304 linked bytes match SHA-256 `dbf58f2f0b8431f599920722b99fb5a40ba9b56891af422beee0b85aac7b9213`. The other ten functions in the object were unchanged. Independent prediction, mirrored Make and production agree at ELF SHA-256 `1084f588efbc161aab6c6516d3ee3baf64c204e5e52c012750fbb3a1e21a5d85`. Checks preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. Production reports zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_sequence_handler_15029bb8` on Linux with the built US checkout, Unicorn and 32-bit GCC. The replay compares unpatched IDO with retail for 1,440 cases covering 811 of 826 retail instruction positions and all 23 distinct helper targets. It checks arguments, return values, callback identity, sound state and global flags. Native C with undefined behavior traps matched 76,876 bytes at both -O0 and -O2. Mutations of the sound volume scale, flags and animation rate each broke parity.

Search results, allocation, clip changes and external effects are modeled. Actual playback, audio output and scene transitions remain untested.
