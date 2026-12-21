# Linked record effects

## Caller and behavior

`func_150F887C` passes the owner at ROM 0x125DC4 when command 0x3F carries the matching reference. The recovered `func_150F892C` scans 25 actors for type 0x98, halfword 0x1EB and a clear byte at 0x222. The count drives two signed timers and four fractional effect accumulators. A timer expiry can switch the active record, play a positional sound and issue a pulse. The effect paths generate points, bursts, particles and sprites on the selected side.

The alternate draft used widened loads for several byte and halfword fields. The C implementation follows the retail loads and keeps the random draws in call order.

## Matching evidence

IDO emits 888 words with a 520-byte frame. Before adjustment 214 words match at their original offsets. The test derives 96 guards including bindings for 19 floating-point literals, register and stack assignments, scheduling and five inserted words. The added literal pool advances five compact offsets in `func_150F78B4` by 76 bytes. Each value was verified against the ROM and its final binding stayed unchanged.

The 3,572 bytes at ROM 0x125DDC match SHA-256 `4e449f220b1095cdbe95e86ad15ed64fb1ca4d175cb9eedaaa249bf4e560f142`. All 16 neighboring functions passed comparison. Independent prediction, mirrored Make and production agree at ELF SHA-256 `ab96c1471ba29e11f4c9fe18208f3a449fa34f43fe822f225deee10c9840f9f4`. Checks preserved 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes. Production reports zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_linked_effect_150f892c` on Linux with the built US checkout, Unicorn and 32-bit GCC. Unpatched IDO matched retail across 128 scenarios covering 890 of 893 instruction positions and all 11 helper targets. Native C matched 759,920 bytes at both -O0 and -O2. Mutating the actor filter, the halfword check or the heading range broke parity.

The fixture models random draws, direction calculations and external effects. It compares the state and submitted packets. Live rendering, sound and hardware behavior remain untested.
