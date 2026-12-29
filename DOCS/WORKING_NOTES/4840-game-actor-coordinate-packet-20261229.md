# Game actor coordinate packet

[writeActorCoordinatePacket](../../conker/src/game/generated_11C2B0.c#L1347) (func_150F1B48) emits all 90 words and 12 relocations directly. A six-iteration loop writes each X coordinate, reads the shared Y and advances the byte pointer four bytes. Reading Y after the X write matters when the destination overlaps the table. IDO now emits the initial pairs and the unrolled remainder, including the three instructions previously inserted during fitting.

The [type 0x7B dispatcher](../../conker/src/game/generated_61490.c#L59) still takes a byte pointer and slot and receives the end pointer 24 bytes beyond the initial output.

## Verification

After building US with tools revision f6484987, run `python3 -B scripts/verify-actor-coordinate-packet.py`. The verifier checks zero guard rows, both objects, the linked slot and retail bytes at 0x11EFF8. Guest coverage includes 2,304 cases per stream, 216 cases through the call site at 0x15034114 and 92 fault prefixes. The caller check covers the three-instruction window. The historical and current native bodies passed 2,304 cases each at O0, O2 and O3. All seven mutations were detected, including reading the coordinate too early and returning the wrong end pointer. Gameplay was not tested.

The independent 44-function object including the two companion units matched the baseline. The independent ELF and production build preserved all 1,475 object hashes, ELF, map, extracted binary and progress. The assembly inventory passed. All 5,919 converted functions match with zero drift. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The Debugger float regression passed 6,144 cases per stream and rejected both partial guard removals.
