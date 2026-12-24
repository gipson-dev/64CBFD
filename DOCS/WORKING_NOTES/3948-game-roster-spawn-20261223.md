# Roster slot spawn - 2026-12-23

`func_151E7F60` receives the slot and entry indices at 0x151E0DF4 and 0x151E110C in func_151E0B70 and at 0x151ECD70 in func_151EC648. A separate reference in generated_E7380.c uses its address as a checksum boundary. The address and all linked bytes are unchanged.

Removing the slot, object table and position table pointer locals and reordering the remaining declarations restores the 80-byte frame from Note 357. IDO now emits all 163 words and 23 relocation bindings directly. All 24 stack corrections were removed. The other 59 functions in the object retain their existing build settings, including the separate profile for func_151E1744.

With modeled helpers, 432 MIPS cases checked the descriptor, full object, slot pointer, auxiliary buffer and call order across four slots, two modes, occupied and empty slots, three table IDs, three spawn results and three object IDs. Native 32-bit tests passed the same cases at -O0 and -O2 and rejected five mutations at each setting. The roster dispatch test and both elevated burst tests passed.

Production Make preserved 1,475 object hashes, the complete ELF, map, binary, progress files and 189,088 protected Game bytes from 08fe1b67. The entire Game section matched retail. The recount remains 5,888/5,888 linked matches, now with 4,101 functions without word patches and 95,629 guard rows. Independent US ROM verification passed at 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay test was run.

The elevated burst at func_151C9740 still needs its register copy and 152-byte frame. Scope changes and casts alone did not recover both. The next related frame checks are the point snapshots in func_15107924 and func_15107E48.
