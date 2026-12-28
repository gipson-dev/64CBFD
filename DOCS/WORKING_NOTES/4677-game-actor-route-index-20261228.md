# Game actor route index - 2026-12-28

[findActorRouteIndex](../../conker/src/game/generated_B3020.c#L1229) (func_1508855C) now emits all 36 words and eight relocations directly with the existing no-unroll profile. This removes the 22 guards from [Note 281](281-game-indexed-record-lookup-match-20260927.md).

The routine checks for a null table before handling slot zero. Unsigned address subtraction preserves the MIPS word difference before signed division by the 812-byte actor stride. Initializing the route index to one before summing the two signed counts and comparing against the last valid index recovers the retail register lifetimes and loop branch. Each 132-byte record stores a signed slot at offset 0x31.

## Verification

- [The regression](../../scripts/verify-actor-route-index.py) runs the assembly processor and IDO with the owner flags. It checks raw and fitted code and bindings, the linked US slot and the four caller bodies with direct calls at 0x80E0C, 0xB5C48, 0xB6234 and 0x104D74 in the prepared image.
- The relocated MIPS code passed 3,882 cases with ordered record-read checks. The same cases passed at -O0, -O2 and -O3 with SDK32 and UBSan traps. The matrix includes null tables, signed slot extremes, duplicate matches, partial strides and count boundaries. Four -O2 controls detected changes to the starting index, slot signedness, loop bound and stride. No gameplay or hardware check ran.
- Separate word copies in the cache installer func_1502AB04 still need 41 guards. The aggregate copy rejected in [Note 995](995-game-cache-installer-alias-preserving-word-copy-and-guarded-match-20261005.md) remains excluded because overlapping input changes the observed descriptor.
- The independently predicted object and ELF were identical to production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
