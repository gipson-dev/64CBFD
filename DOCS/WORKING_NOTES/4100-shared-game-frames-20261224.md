# Game assembly with shared frames - 2026-12-24

The audit moves three Game slots from review to retained assembly. The evidence establishes how the entries share registers and stack storage. Original authorship remains uncertain. The decision applies to the byte-matching build. A future semantic port can still use the observed behavior.

## Actor triangle bounds

At 0x1502BEAC, func_1502BD84 passes an actor to func_150A4B04. Its 112-byte frame holds s0 through s7, fp, gp, f20 through f31 as individual words, and ra. The vertex buffer pointer lives in f31 across later allocation calls. Successful processing falls through to the restore at 0x150A4EF4. Cleanup at 0x150A4F5C uses the existing s0 and clears each field before releasing its former nonzero pointer. It jumps to that same restore. Neither interior label can run as an independent C function with an ordinary entry and return.

[The actor test](../../scripts/verify-actor-triangle-bounds.py) checks eight combinations of pre-existing buffers at actor offsets 0x264, 0x268 and 0x26C. It exercises the initial gates, the last neighbor at the inclusive XZ radius, failures at each needed allocation, an empty group followed by a nonempty group, a nonidentity matrix, and six vertex orders. It checks transformed signed coordinates, XZ and Y bounds, untouched bytes, calls, register preservation and stack balance. All 108 cases passed, reaching 295 of 295 instruction addresses. Removing the s0 or f31 restore, the first pointer clear, the upper Z store or the lower Y store failed the corresponding test.

## Visibility row decoder

The call at 0x150026A4 in func_150025FC enters func_150183D0. The decoder saves four arguments in the incoming homes and calls func_15018500 at 0x15018408. The builder reuses the decoder's 56-byte frame and reloads the codebook from SP+0x44 after allocation. Its return through s4 at 0x150186C0 reaches 0x15018410. Only the outer routine restores the saved registers and stack. The builder and scanner should stay together.

[The visibility test](../../scripts/verify-visibility-decoder.py) builds 256-entry codebooks with sparse symbols, varying code lengths and insertion orders. It checks six-byte nodes and row cursors against the input messages. The first cursor is (-1, 0). Subsequent cursors encode the last byte loaded and its remaining bits. The 147 cases reached all 190 executable words. Two zero alignment words at 0x150186C8 and 0x150186CC were checked separately.

## Reproduction

Run from the root in WSL with Unicorn and a built US checkout.

```sh
python3 -B scripts/verify-actor-triangle-bounds.py
python3 -B scripts/verify-visibility-decoder.py
python3 -B scripts/verify-assembly-inventory.py --boundaries --registers --interiors
```

The tests execute the linked instructions after comparing them with the reference image. Allocator and release calls use controlled responses. Instruction coverage does not establish every input, branch combination or hardware behavior.

The inventory verified 541 original slots and 22 register decisions. Five Game review holds remain for stack-dependent behavior in func_15001460, func_15044660, func_150538CC, func_1505C7D8 and func_15079B30. Other assembly categories are listed in [Note 4091](4091-game-assembly-20261224.md), with the scene allocator superseded by [Note 4099](4099-scene-allocation-20261224.md). This audit changes no production source or conversion counts.
