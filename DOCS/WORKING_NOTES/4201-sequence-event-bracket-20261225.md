# Find the sequence events bracketing a timestamp

`findSequenceEventBracket` (`func_15023DE0`) now emits 212 matching words and eight relocations directly from IDO with the retail 32-byte frame. Removed 72 replacements and one omission from the [previous guarded match](2860-game-sequence-time-bracket-guarded-match-20261204.md). The address symbol stays in the retail build.

The only direct Game call is at US offset `0x578F0` in `func_15029BB8`. The caller seeks a color event using the channel, tag and value and reads the preceding event's mode. The twelve arguments and optional before outputs are unchanged. Access the stream table directly, recompute the cursor offset before reloading the count after publication and explicitly reset delta on an absolute time marker. Hoisting the time addition into a common tail grew the routine to 216 words. Removing the reset changed register allocation.

## Verification

- `scripts/verify-sequence-event-bracket.py` checks unpadded code and bindings against production and the linked Game section against retail. The script compares 8,640 cases on each MIPS image and at each of SDK32 -O0, -O2 and -O3. Cases include both slots, stream endpoints, null streams, optional outputs, divergent inner and outer times, signed fields and backed tail reads. Native fixtures use disjoint outputs. No gameplay or hardware claim.
- Private padded object, all 1,475 production object hashes, ELF, map, extracted binary and progress CSV matched the preceding build. All 5,919 linked C functions remain exact. The retention check verified 132 assembly functions covering 69,572 bytes.
- The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- Game now has 3,947 of 5,246 C functions without guards. Across all sections 4,545 of 5,919 (76.79%) require none. The other 1,374 functions use 93,989 guard rows.
