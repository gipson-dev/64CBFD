# Linked effect - 2026-12-22

func_151B85AC is callback 27 of D_80089CB8. The entry at 0x80089D24 (extracted image offset 0x22E7E4) points to this function. The dispatcher func_1513CFE4 selects the callback from record byte 0x70. There are no direct JAL sites.

With a live source at offset 0x110, the callback copies its three position words from offset 0x38 to record offset 0x34. It advances the three floats at 0x40 by their rates at 0x4C times D_800BE9A4. With no source it sets bit 0 of the flags at 0x58, enabling the dispatcher's lifetime countdown on a subsequent update. Both paths return 1.

All 36 instructions and two relocations match directly from C. The MIPS harness entered the linked dispatcher for 3,072 cases, checking active and inactive records, linked and missing sources, preservation of other flags and the entire 384-byte record. Native 32-bit tests passed 65,536 cases at each of -O0 and -O2 and rejected eight mutations at both settings.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,678 converted functions matched with zero address drift. Of these, 3,972 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
