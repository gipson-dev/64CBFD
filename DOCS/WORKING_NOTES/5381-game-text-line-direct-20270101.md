# Game text line formatter

func_15042ECC now emits all 252 words directly with an 88-byte frame.
Two explicit control-flow boundaries around conversion advancement
recover IDO's argument and specifier registers. Reloading savedLine
inside the character loop restores the load before the loop branch,
including on continuing iterations. This removes all 16 guards.

The tools regression compiles game_70200.c with the Make profile,
checks 62 relocation sites and binds the raw code against the ELF.
At +0xFC and +0x104 the compiler's .rodata pair names the switch table
at 0x80098B98 after layout. All 204 linked table bytes and 1,008 code
bytes match the US reference. Eight format cases across 32 configurations
exercise the guest code with controlled allocation and formatting.

A private 32-bit harness compared the old and new routines across 512
inputs at each of -O0, -O2 and -O3. It checked the line pool, linked
list endpoints, allocation count, anchor and Y position. Changing line
spacing from 11 to 10 failed the comparison. Allocation and formatting
were modeled. No gameplay test was run.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines match. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The preceding Init screen tested 841 channel pointer lifetime variants
including its control. None improved the two-word difference. The
broader loop screen also identified func_15017640 as a possible
13-to-11 reduction. It remains uncredited. Private evidence is in
conker/build/asm-5386-private.
