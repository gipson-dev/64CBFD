# Actor charge commands - 2026-12-22

func_1504CB98 and func_150528C8 call func_150D7790 at 0x15050580 and 0x15052CE4 with the low seven command bits. A nonpositive signed charge at control offset 0x1AE suppresses the command when control exists. Commands 0x30 and 0x31 require control, set the timer to 120, consume one charge and request sound 0x628.

Commands 0x32 and 0x33 allow spawning without control. The alternate path falls through to the shared spawn logic. Only 0x33 marks the spawned actor at offset 0x221 and attempts a record copy. Both indices must be valid. The function reloads control and consumes a charge when present even if spawning failed.

All 102 words and seven relocations match directly with an 80-byte frame and no guards. This removes the final GLOBAL_ASM in generated_1048D0.c. The 8,960 MIPS cases executed both original calls and delay slots across 128 commands, seven control states and five spawn or record outcomes. The linked record helpers preserved destination identity with controlled copy, spawn and audio endpoints. The native harness ran 65,536 cases each at -O0 and -O2 including control replacement. Eight mutations failed at each setting.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,692 converted functions matched with zero address drift. Of these, 3,987 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
