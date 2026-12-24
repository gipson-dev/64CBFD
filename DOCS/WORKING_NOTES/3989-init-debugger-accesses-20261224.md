# Init access order and Debugger TLB consumer - 2026-12-24

Run `python3 -B scripts/verify-init-debugger-accesses.py` with Unicorn and the US build. The verifier checks linked section bytes against conker.us.bin and runs the guest instructions in private memory. No hardware registers are accessed on the host.

## Init

The retained inventory, MMIO, bitmap and allocator contract suites passed all 26 tests. These cover the 47 linked assembly slots, Init code and data, and protected Game data. Preserve 30 boot, SDK and hardware entries, ten coupled decoder entries and five shared diagnostic entries under the decisions in Note 976. Two other entries have isolated C experiments.

- **func_100038E0** publishes the word 0xBC000C02 at 0x80038070, stores halfword 0x4040 at 0x80038074, then writes the same halfword to the device address. The emulated bus saw exactly three stores in this order. Keep the marked handwritten owner. Note 978 records compiler differences.
- **func_10005BE0** follows func_10001420 at all four call sites. The test starts at each bitmap JAL (100013FC, 1000146C, 10001530 and 100080BC). It checks the two pointer reads, inclusive fill, late count read, optional last-byte overwrite, adjacent sentinels and final one-past v0. Five byte lengths and all eight bit remainders give 160 comparisons. A removed delay-slot increment fails. Preserve the loop until the source reproduces its register lifetime and slot layout. Note 985 records the earlier one-past candidate.

## Debugger

The one remaining entry, func_16003650, is a handwritten CP0 TLB reader. Keep all 40 words including the two alignment words. A plain C loop cannot issue the required privileged instructions by itself.

The test starts at 16000B9C. Only the index write, TLBR and four CP0 reads are modeled. For each index from 0 through 31 the guest stores EntryLo0, EntryLo1, EntryHi and PageMask in four arrays starting at 160038AC. The return hook captures those arrays before the caller replaces entry 15 with the four words from 8003C8E8. The test then runs through the validity scan to 16000D2C and checks 16003AF0.

All 130 cases passed. They include both page halves with opposite validity at every index, a missing page and a PC outside the Game region. In-memory mutations removing the MMIO store, bitmap cursor increment, caller EntryHi replacement or snapshot loop delay increment each failed verification. This checks instruction ordering and the consumer with synthetic values. CP0 timing and real device behavior remain untested.

No production source, guard, image, host-port or progress changes.
