# Owner payload float scheduling

At d0df23813, func_150CE150 still needed seven guards for the float load
and header schedule. Initialize both float fields before header.active.
The null owner still returns before either read. No calls or observable
stores intervene. The 46-word raw body retains the 0x918 frame.

Only offsets 0x20, 0x24, 0x2C, 0x38, 0x3C, 0x40 and 0x44 changed.
D_800A07FC HI16/LO16 moved from 0x38/0x3C to 0x20/0x38.
Tools 30d0a947 validates the new whole text hash, function hash and
relocations. Both profiles passed and mutations at all seven sites failed.

Five guards remain for two branch distances, one pointer register and
two omitted return copies. The original caller discards the result.
Keep the defined C return for successful allocation and both null paths.
No new guard-free credit.

## Verification

- Private replay of test_game_large_owner_payload methods 02, 03, 04 and
  07 used the current source and raw and fitted objects. The caller source
  check used the recovered func_150265CC call instead of the historic
  zero-return stub assertion. ROM window and call scan remained intact.
- Passed 1,020 guest cases, 24 caller cases and eight connected helper
  cases. Native 32-bit tests passed 3,072 cases each at O0, O2 and O3
  with ten negative controls. Unspecified payload bytes remain unspecified.
- Private fitted object, ELF and binary matched. Targeted production Make
  preserved 1,475 object hashes, ELF, map, binary and progress CSV.
  Linked matches remain 5,919/5,919. US ROM SHA-1 remains
  4cbadd3c4e0729dec46af64ad018050eada4f47a across 67,108,864 bytes.
  The independent clean build remains pending.

Private evidence is in conker/build/asm-5440-private.
