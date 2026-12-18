# 3285 - Arc motion

## Behavior

The function pointer at ROM 0x22DA68 (0x80088FA8) selects `func_1511EF40`. The routine allocates 36 bytes on first use. Phase one takes the indexed position and marker 40 as horizontal endpoints. It truncates the starting height before adding 100 to the object coordinate, while the arc center retains the fractional height.

Phase two copies the previous coordinates into two actor position fields for an eligible index, sets the vertical component to 300 and refreshes a 60-tick timer. It advances the object using sine for horizontal movement and cosine for height. An angle of exactly 90 degrees is still active. Exceeding 90 completes the motion. Timer expiry and eligible completion call `func_151239CC` with slot 10.

## Verification

IDO emits the 80-byte frame and all 247 words directly. The guard ledger is unchanged. Assembly preprocessing preserved all ten assembly inclusions. Both compact and padded comparisons left all 83 neighbors unchanged. The 25 relocation sites matched at five link layouts.

MIPS replay checked 216 cases against retail, compact, padded and private Make instructions. It visited 246 words. Word 123 duplicates the phase constant after an unconditional branch delay slot. Game services and trig results were simulated. Native 32-bit GCC exercised a full arc, timer expiry and an out-of-range final tick at -O0, -O2 and -O3. Four mutations failed as expected.

GCC warns that the actor pointer may be uninitialized. The harness keeps this diagnostic visible and nonfatal. On the skipped actor path the index and limit remain unchanged across the two libultra trig calls, so the completion check skips the actor too. This assumes stable actor bounds and valid separate object and arc storage. Neither gameplay nor hardware has been tested.

Private and production Make matched the independent ELF prediction. All 5,947 other named functions retained addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `43b5fde712d7a4b54ece3c7fab529577ff71e8c49866d9812e35dccb3e8fd8a8`.
