# Game route record separation - 2026-12-28

[packRouteRecordSeparation](../../conker/src/game/generated_B3020.c#L1146) (func_150882E4) now emits all 51 words and four relocations directly with the existing no-unroll profile. This removes the 15 guards from [Note 1540](1540-packed-record-separation-query-byte-match-20261018.md).

A separate target ID lets the offset register expire before the scan. Computing the starting position with the truncated fraction first, then subtracting the other record's two components, recovers the original temporary registers. Unsigned arithmetic preserves wraparound. The search skips the input slot and packs the first matching slot below the absolute distance in sixteenths. A null table or missing match returns 0x10.

## Verification

- [The regression](../../scripts/verify-route-record-separation.py) runs the assembly processor and IDO with the owner flags. It checks raw and fitted code and bindings, the linked US slot and the full command dispatcher func_1509E3DC, including its call at 0x1509E524.
- The Note 1540 guest model checked 6,402 cases, including all count bytes, ordered reads, saved registers and coverage of all 51 words. The SDK32 driver checked 115,457 cases per profile at -O0, -O2 and -O3 with UBSan traps, including all own halfword patterns and finite scaled values representable as signed words. Four -O2 controls detected changes to self exclusion, distance packing, scan bounds and ID signedness. No gameplay or hardware check ran.
- The independently predicted object and ELF were identical to production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
