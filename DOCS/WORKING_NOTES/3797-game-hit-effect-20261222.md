# Hit effect dispatch - 2026-12-22

The two dispatch sites in func_1505B9C4 and func_1505C1E4 load D_80086694[4] at 0x800866A4. Both pass two actors and a pointer into the caller's stack. The callback returns void. The retail Game section has no direct JAL to this function.

State 0x11 calls func_151942E8 before reloading the actor state. States 2, 0x12, 3 and 6 select attachments 0x2A, 0x2F, 0x39 and 0x51 respectively. These states clear the actor's health even when the other actor's health suppresses the attachment. Interaction state 25 independently emits a directional effect using vertical and horizontal velocity, the high byte of the moving angle and three truncated coordinates.

IDO emits all 91 words with a 56-byte frame and six relocation bindings. Raw and padded MIPS each passed 1,024 cases per entry at the function and both caller fragments. Helper hooks checked arguments and simulated a state change after the initial call. Native SDK32 tests ran 65,536 cases per optimization level at -O0 and -O2. Both caught deliberate changes to an attachment ID, the angle offset and the interaction gate. The tests cover helper boundaries, not their implementations.

The frozen 541-slot inventory has 304 assembly entries covering 248,804 bytes with 169 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,747 converted functions matched with zero address drift. Of these, 4,016 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
