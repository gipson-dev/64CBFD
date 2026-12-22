# Motion integration and command channels - 2026-12-22

## Motion integration

func_150D8D84 snapshots the original velocity before applying vertical acceleration. The height change uses the initial vertical velocity and half the acceleration times the square of the time step. The two retail constants at D_800A0B4C and D_800A0B50 preserve single-precision rounding. All 38 words and four relocations match. The MIPS harness exercised 1,500 inputs through 0x150D8EDC and 0x150D92C8, including the first caller's delay slot that sets the velocity address to position plus 12.

## Command channels

func_15080620 sets bit 7 on nonzero commands before storing one byte at offset 0x74 or 0x75. A zero command clears the selected channel. D_800CC5EC is the first state pointer at offset 0x31C in the actor table. The local view advances by the actor stride of 0x32C. Using the actor table base directly produced equivalent linked addresses but different relocation bindings. The state-pointer view recovers all 34 words and four bindings. The MIPS harness exercised 3,885 cases through 0x1508DED8, 0x150988E8 and 0x15098904, including values above 255.

## Verification

Each function passed 65,536 native 32-bit cases at each of -O0 and -O2 and rejected eight mutations at both settings. Neither function uses guards. Game now has 5,000 converted functions.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,673 converted functions matched with zero address drift. Of these, 3,967 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
