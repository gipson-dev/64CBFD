# Note 3459 - EEPROM page reader

## Behavior

The single direct caller func_1501C57C dispatches a page index and ignores the result. Both source files now declare the reader as void. The caller object stayed byte-identical.

The reader snapshots the current 27-byte progress bitmap, reads 128 bytes at block 4 + 16 * page and compares the stored big-endian checksum with the 16-bit sum seeded at 0xCC. A bad page resets state and can restore the bitmap during a scan. Valid pages supply a slot, generation, progress flags, settings, counters and 69 fields packed most significant bit first. The existing width table determines each field's size.

When scanning pages, the reader updates a slot summary only for a newer generation. It retains the previous bitmap on a stale generation or lower bit count. Block 52 ends the scan on both paths.

## Matching and checks

The owner build emits 394 of 407 words directly. Thirteen expected-word guards normalize checksum and slot register allocation and the ordering of independent instructions. The adjacent writer and the existing no-unroll override for func_15007440 remain unchanged.

The unguarded object passed 1,024 synthetic MIPS comparisons with controlled EEPROM, cache, reset, allocation, field update and shift helpers. Independent checks covered packed widths through 64 bits, invalid pages, generation selection and bitmap restoration. A 32-bit native harness passed 1,024 synthetic cases at each of -O0 and -O2 using host-order checksum storage. Tools commit e14e8e46 exercises valid and corrupt pages in the linked ELF. All 73 selected tests passed. No physical EEPROM, real saves or gameplay were tested.

Predicted, isolated Make and production ELF SHA-256 agree at `4e77d82a67527f6070a2be66f35a73e46c60553dc59d7618ea1e2818c7603b52`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. No symbol-table reorder was needed.
