# Trail distance fade (2027-01-02)

Game function `func_151B6420` (`updateTrailDistanceFade`) ages a trail ring, retires expired points and derives opacity from the distance to the oldest retained point. The opacity ceiling stays at 155.

Keeping the distance difference in a separate float and multiplying by the original single-precision scale recovers all five floating-point register differences. IDO emits the 0x3EFCED92 literal at offset zero. The owner-specific Makefile setting binds it to D_800AA470. Native builds continue reading the mapped scale.

## Verification

- Compared all 109 IDO words and relocations, resolving the literal pool base. Checked the scale against both the ELF and the retail image. All 16 neighboring raw bodies and relocations stayed unchanged. The fitted object matched byte for byte without the five ledger rows.
- Adapted the trail guest harness privately to compare the original and new fitted objects. Each passed 1,652 cases covering four rounding modes and aliasing. Compared 105 fault prefixes and rejected five mutations. Execution reached 106 words. Static equality also covers the three unreachable duplicate instructions at offsets 0x2C, 0x13C and 0x19C.
- Ran the two-unit SDK32 harness on the selected source with updated distance and multiplication mutations. All 8,192 cases passed at each of -O0, -O2 and -O3. Seven negative controls failed as intended. Native cases use valid typed rings and finite in-range conversions.
- The private link matched the ELF, binary and path-normalized map. Production Make preserved all 1,502 object hashes, the ELF, binary, map and progress CSV. All 5,919 linked functions and the US ROM match.
