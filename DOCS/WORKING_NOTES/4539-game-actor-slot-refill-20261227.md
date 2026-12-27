# Game actor slot refill

[refillActorSlotMarkers](../../conker/src/game/generated_157840.c#L372) (`func_1512B53C`) now emits 38 of 48 words directly. The local SlotSetting type describes the float count at offset 4 and the 0x180-byte stride. Its other fields are opaque. Indexing this type restores the register choices throughout the loop and removes 11 guards from [Note 1764](1764-actor-slot-refill-match-20261028.md).

## Remaining differences

The ten guards are confined to the first 12 words. Retail forms the address of D_800BE628 before the inactive check. The compiler does so on the active path. The HI16 and LO16 relocations follow the corresponding instructions from +0x14 and +0x20 to +0x04 and +0x08. The conditional branch still targets the same return. Neither version dereferences the settings pointer for an inactive actor.

## Verification

- [Regression](../../scripts/verify-actor-slot-refill.py) checks the raw words and relocation sites against the ledger, installed object, linked ELF and retail bytes. It uses the original caller window to verify the skip decision in 15 cases.
- The MIPS comparison passed 576 cases across all 256 selector values and 260 paired access-boundary checks. Overlap cases exercised writes into the count, counter, selector, table pointer and destination pointer. It visited 47 of 48 words. The duplicate zero return at +0xB4 was not executed.
- Native 32-bit tests with valid storage passed 67,584 cases per profile at -O0, -O2 and -O3. All seven deliberate mutations were detected, including a shortened settings stride. Guest overlap cases are separate from native tests. Full gameplay and hardware were not tested.

Focused Make preserved the complete 15-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,271 guard rows remain across 986 Game, 57 Init and one Debugger function.
