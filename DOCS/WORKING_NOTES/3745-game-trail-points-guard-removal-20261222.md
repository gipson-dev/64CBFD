# Trail point accessor guard removal - 2026-12-22

The sampled trail constructor reserves 0x88 bytes before a variable number of 52-byte segments. The points follow the last segment. func_151061EC reads packet.pieces at offset 0x48 and multiplies it by sizeof(MapTrailSegment133190) in a separate unsigned byte count before adding the base and header size. This keeps the original byte-pointer interface and gives IDO the retail operand order at +0x18.

All ten words now match directly with no relocations or guard entries. The deleted CSV row had exchanged the operands of one addu. The raw output now contains 0x008E1021 at +0x18. The padded owner is unchanged.

The caller in func_15106610 passes s6 at 0x1510664C and the caller in func_151067B8 passes s3 at 0x15106854. The 8,192 MIPS checks ran the original JALs and delay slots through the return, including wrapping offsets. The native 32-bit test covered 65,536 valid counts at each of -O0 and -O2. Four mutations failed at both settings. The connected sample test exercised all 108 helper words and 256 angles in 548 cases. This does not cover the full assembly renderer.

Production preserved all 1,475 object hashes, the linker map, ELF, four progress files and 189,088 protected bytes. All 5,688 converted functions still match with zero drift. Of these, 3,982 have no CSV entry and 1,706 have at least one. The 92,907 rows include relocation bindings. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. This removes a guard without changing conversion totals.
