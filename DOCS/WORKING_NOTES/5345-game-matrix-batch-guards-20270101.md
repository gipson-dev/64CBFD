# Matrix batch opacity ramp

[drawMatrixBatchWithOpacityRamp](../../conker/src/game/generated_1B5CC0.c#L525)
(func_151897A4) captures the unsigned batch length, then advances through
64-byte matrices while ramping opacity. Each callback can replace the
descriptor or the records pointer. The renderer reloads both and restores
the saved opacity on the final descriptor. An empty batch returns immediately.

Word-sized count and step locals, early index initialization and a folded
block boundary reduce the guarded words from 30 to 14 in the 71-word slot.
The remaining differences involve setup scheduling, the conditional delay
slot and the saved registers for count and increment. The frame remains
104 bytes. No relocation changed. The other 14 raw functions are unchanged.

[Renderer verification](../../scripts/verify-matrix-record-draw.py) checks
567 raw and retail cases and 3,200 native cases per profile at -O0, -O2 and
-O3 with 12 negative controls. A separate 32-case check through the original
indirect caller compared arguments, calls, return values and public memory.
The dispatch entry at ROM offset 0x232054 still points to 0x151897A4.

The fitted object, independent relink and production build retain the baseline
bytes. All 5,919 linked functions match. The full 64 MiB US ROM retains SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. This incremental check leaves
the independent clean rebuild pending. No new guard-free function is claimed.
