# 3298 - Script actions

The script dispatcher reads the action callback from D_800884D4 at slot 0x800884E4 (ROM 0x22CFA4). The two indirect call sites are 0x1509C100 and 0x150AE180. The callback takes a script index, command and pointer to script words. Commands outside 1 through 23 return zero.

Command 1 consumes the pending flag or enables the script and falls through to command 3. Commands 2 and 9 deliberately intersect the original byte with 7 and the selected bit, which discards every other bit. Command 12 stores one shared timer reading for negative input. Otherwise it discards the first reading and stores the second. Command 18 includes the last channel. Command 19 sign extends the first stored byte.

## Match evidence

The 72-byte frame and 367-word length match the retail function at ROM 0xCCD00. IDO emits 356 matching words. Four guards schedule the flag clear and return, one reverses the operands of an addition, and six preserve register choices. Two of those six retain LO16 relocations. All 93 relocations passed comparison with retail assembly across five link layouts.

The Makefile binds the pool to D_8009F4A0. The format string and 23 action targets precede the existing 20 query targets. The neighboring query uses a 0x60 addend, preserving its resolved table address and all 182 instructions.

Each of retail, raw C, padded object and private Make ELF passed 1,600 guest cases. Word 263 is skipped because the taken branch at 251 loads the argument in its delay slot and jumps to 264. The other path branches away at 261. Native tests passed at -O0, -O2 and -O3 with undefined behavior traps and detected four mutations. Provider calls were simulated. Gameplay remains untested.

The production ELF matches the independent prediction. All 5,947 other named routines, 1,454 other objects and 189,088 protected bytes were preserved. ELF SHA-256 `7ad759007e85f5a3b6fe1ae2556fb8890a6e55f837800fe33a16d61c30969ca5`.
