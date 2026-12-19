# Note 3355 - Paired platform height update

Retail stores the address of `func_150BFA7C` at 0x80088C9C and 0x80088CA8. The Game scan found no direct JAL. The callback controls paired 0xA0-byte records. It tracks a signed home height, shakes the platform during the countdown, lowers the paired records and updates the return state. Mode 1 follows the paired timer. Mode 2 hides both records after the long drop.

## Match

All 345 words compile directly from C with a 96-byte frame and no added guards. Keeping the signed halfword threshold separate from the full subtraction allows IDO to reuse both limits. The two home updates use unsigned arithmetic to preserve wrapping. All 21 relocations passed seven link placements. Padding preserved the other nine functions and their bindings.

## Verification

Retail and candidate MIPS agreed on 4,096 fixtures entered through the two table values, with six controlled helpers. Both 32-bit GCC O0 and O2 reproduced 1,376,256 bytes of records and helper call order. The freestanding x86 test entry required stack realignment at O2. Tests detected changes to the initial offset, drop speed, shake cutoff and return speed. This covers synthetic callback execution. Live gameplay and the surrounding dispatcher remain untested.

The independent prediction changes only the target slot and its symbol size. It agrees with the isolated and production Make builds on ELF SHA-256 `51a5e02f234e8c2c61546718cd1c9a5212dbd523e67df99bcc03982bb3163c26`. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,317 / 5,526 (96.22%). Game 4,644 / 4,853 (95.69%).
