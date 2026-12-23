# Animation duration - 2026-12-22

Animation command 12 selects func_1506D584 via D_800863FC at 0x8008642C. The only direct Game JAL is at 0x1506D734 in func_1506D6B4. That caller checks the floor, selects channel 0x29 or 0x2C according to health, clears priority and preserves duration. The callback returns void.

Actor byte 0x70 equal to 0x2A suppresses the update before any animation state access. Otherwise the top byte of D_800D1580 gives the channel, the next byte gives priority and the low half gives duration. A zero rate uses D_80099D48 (0.01f). Duration 0xFFFF passes through unchanged. Other durations are divided by the rate, truncated to an unsigned word and narrowed to 16 bits for func_1507E7E4.

The explicit masks recover retail register allocation and scheduling. IDO emits all 76 words with a 32-byte frame and seven relocation bindings. The linked raw function matches retail and the guard CSV is unchanged.

Raw and padded MIPS each passed 2,048 cases at each of three entries. These covered direct execution, the dispatch fragment at 0x1506AEB8 and the full direct caller. The channel setter was intercepted to verify all five arguments. Native SDK32 at -O0 and -O2 covered all 65,536 durations per profile with a rotating selection of zero and positive rates. Both detected changes to the channel gate, sentinel and priority shift. Tests assume the scaled value fits an unsigned word and do not cover invalid rates, the full event loop or the setter implementation.

The frozen 541-slot inventory has 316 assembly entries covering 253,008 bytes with 181 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,735 converted functions matched with zero address drift. Of these, 4,008 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
