# Animated segment selection - 2026-12-22

func_1510B9D0 selects func_150D765C for category 0x33 at 0x1510BB8C. It passes the current display list in the JAL delay slot. The helper advances the cursor by six Gfx entries and assigns segments 2 through 7 using the SDK gSPSegment macro.

The high byte of D_800D9910 supplies the initial frame. The frame advances by 13 after each command and indexes a five-element bank modulo 5. The pointer pair at D_80088900 selects 4702, 4704, 4706, 4708 and 4710 for the first four commands, then 4697 through 4701 for the last two. Each lookup requests priority 3 without retaining the resource.

All 77 words and five relocations match directly with a 112-byte frame and no guards. The 1,024 MIPS cases executed the original JAL and delay slot and linked func_1510D0EC with controlled cache entries and zero-size resources. All 256 high bytes were tested at four low-byte values. Checks covered ordered resource requests, priority, retention, range tracking, command bytes, canaries and the returned cursor. The native 32-bit SDK harness tested all 65,536 timer values at -O0 and -O2. Eight mutations failed at both settings.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,691 converted functions matched with zero address drift. Of these, 3,986 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
