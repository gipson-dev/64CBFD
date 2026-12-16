# 3116. Resource pair loader in `func_150031EC`

On 2026-12-16 the Game slot from `0x150031EC` through `0x150034B0` matched all 178 words directly from C. The three-word placeholder differed in 177 words. The production recount gives **5,080 / 5,527 (91.91%)** overall and **4,407 / 4,854 (90.79%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. There are 447 differences, zero address drift and 171 more matches to reach 5,251.

## Behavior

The retail caller `func_15007B3C` passes the signed value at `D_800BE9F0` in the delay slot at `0x15007E18`. It discards the result. The caller remains a stub. The [recovered loader](../../conker/src/game_305D0.c) takes one signed index and returns void.

1. Map indices at or above 69 to zero. Load the resource pairs and clear three entries in each of three tables before resetting resource state.
2. When a resource is present, allocate four bytes per pointer and one byte per count. Retail clears exactly count bytes in each allocation, including the pointer table.
3. Skip pairs with an absent header or zero size. Relocate the nonzero offsets at 0, 8 and 16 within the header. Install each record list. The first four slots also publish their command, data and extent values. Slot zero reloads its command pointer after the callback.
4. Read the scene selector at offset 0x4B. Walk the zero-terminated asset list, reading the selector again after each load.

## Why relocation order matters

The compiler uses `D_800B0E44 + 12` as the end of a three-word array. Retail names that address `D_800B0E50`. IDO emits two HI16/LO16 pairs for the array in relative byte order 96, 100, 84, 112. Sorting those entries by instruction address paired the upper half at offset 84 with the wrong low addend. At synthetic base `0x804B7FFC` the old padding path produced `0x3C02804B` at word 21. The original assembly and corrected path both produce `0x3C02804C`.

- [The padder](../../tools/pad_c_object.py) accepts `--preserve-relocation-order` for an unpatched function that fits its slot. The [Makefile](../../conker/Makefile) enables it only for this function. All 40 relocation entries stay in compiler order. The guard ledger is unchanged.
- [The binding helper](../../tools/experiments/game_path_heading_turn_roles.py) accepts `elf_order=True` when reading an actual ELF table. Simulated patch maps still use instruction order. The midpoint motion regression caught that distinction.
- The [synthetic regression](../../tools/tests/test_pad_c_relocation_order.py) checks four bases using both the assembler and linker. The complete routine also matched independently assembled code in ten GNU links at five placements preserving the array boundary.
- Scanning 698 linked C objects found 57 potentially order-sensitive symbol groups across 40 objects. That inventory alone establishes no defects in those functions. The private and production builds left the other 1,454 objects and all eight neighboring functions unchanged.

## Verification

The [resource pair tests](../../tools/tests/test_game_resource_pairs.py) exercised every instruction with 48 combinations of index, count and callback behavior. The native 32-bit replay checked the call arguments and resulting tables against the guest traces. Both runs passed 195 tests and detected 20 deliberate mutations. Shared checks passed in the embedded tools and isolated sibling overlay. They rechecked 11,383 unchanged helpers and fixtures.

Across all 698 linked C objects the legacy binding path returned identical results for 4,758 existing symbols with relocations, including `func_15077F64`. Both versions rejected the same 26 symbols containing unsupported `R_MIPS_PC16` relocations. The full-image comparison includes their objects.

Three historical suites could not initialize against this checkout. The heading-turn suite requires its predecessor ELF. The resource pair payload and release suites require archived input snapshots absent from the overlay. These three suites are excluded from the 195-test count.

The complete linked ELF matched the independent prediction with zero exclusions. All 5,947 other named functions and 189,088 protected bytes across 720 owners stayed fixed. The 546 changed bytes comprise 544 code bytes and 2 symbol-table bytes. The ELF size is unchanged. Ordinary Make compiled only the affected source. The subsequent dry run scheduled zero compiler invocations.

The production ELF SHA-256 is `1bc9bafd3b7da489a6aef614443fb803fe86a97041cdeb2420f26b7b5ba00a38`. The private evidence archive SHA-256 is `e6497fc64177ab5446761d7f0748127026c1bc39463afad125294b7e2390d668`.

## Port and next step

Five sampled symbols in the host output are empty stubs. The active host build's provenance remains unverified. No port files, Release artifacts or saves changed. Gameplay was not tested.

Next inspect `func_15017930` in `game_44C40.c`. The 124-word slot differs in 122 words. The sole direct retail call is at `0x15007D80` in `func_15007B3C`. Of the five outgoing call sites, four lead to exact functions. Check `func_15017B20` separately.
