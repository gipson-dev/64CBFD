# MP3 side information

## Call path

`func_151F8088` installs this parser at decoder offset 0x847C for Layer III and checks its return value. The reader at +4 receives the stream handle, header buffer plus the four- or six-byte header length, requested side length and -1. A short read returns zero before advancing the stream count. A full read consumes 9, 17 or 32 bytes according to version and channel mode.

The parser reads the bit reservoir offset, skips private bits and handles MPEG-1 scale factor reuse flags. Switched blocks have two table selectors and three subblock gains. Other blocks have three selectors and two region sizes. The granule and channel indices contribute equal strides to the field addresses, which preserves the overlapping accesses of the original decoder. The final rate lookup and padding calculation give the payload length used by the refill routine. See [Note 3432](3432-game-mp3-granule-match-20261219.md) for granule processing.

## Direct match

Selecting the existing IDO -g profile for this function recovers the 56-byte frame. The conditional expressions retain live operands across the branch paths. Indexing a typed 64-byte header member fixes the final address-add operand order at word 36. All 569 words match directly after binding. No guards were added. The 2,276-byte slot at ROM 0x224480 has SHA-256 `7ffe9699c3a8cf673c36d94382a7b817ef377162b4ec402d99c3fc7496a17d10`.

Tools commit `477f726b` provides `python3 -B -m unittest tools.tests.test_game_mp3_side_info`. With US inputs, a built ELF, IDO, Unicorn and 32-bit GCC it rebuilds the owner, checks 12 neighbors and compares the parser with the ROM. The guest uses the original 13-word bit reader and a controlled input callback. The 384 scenarios exercise both versions, all four modes, both header lengths, short reads and varied bit patterns. The native bit reader independently consumes one bit at a time. Both -O0 and -O2 matched 377,280 bytes covering field widths, decoder state and return values. These tests do not establish playback quality.

The predicted, isolated Make and production ELF agree at SHA-256 `fc81aa1e1edb19fadd1b38c2ec3ad205827d32f5c23d6dd5c0b3ef30fee47537`. The audit preserved 5,922 other functions, 1,454 other objects and 189,088 protected bytes with no symbol movement. The production recount reports 5,464 / 5,511 with zero address drift.
