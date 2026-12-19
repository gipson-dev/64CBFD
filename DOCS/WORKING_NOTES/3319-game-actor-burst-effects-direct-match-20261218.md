# 3319 — Actor burst effects

`func_15136C3C` in `conker/src/game_161520.c` takes an actor, five byte flags, a byte channel and a context word. It returns early on a null actor or type 99. The initial burst uses the mean of the two actor scale fields. Descriptor byte 14 can suppress the later effects. The three special descriptor addresses select particle and plume flags. Only the first two select the alternate final helper.

All 197 words match directly from IDO with a 184-byte frame and 39 relocation sites. The repeated descriptor expression preserves the retail stack offset without instruction patches. The separate effects translation unit supplies `func_15138BC0`. All 63 other compact functions and all 64 other padded functions stayed unchanged. Five paired link layouts passed.

There are 15 retail calls. Twelve byte-exact callers account for 13 sites, including four in assembly. The calls at 0x15028AD8 in `func_150265CC` and 0x1509D3E0 in `func_1509D180` remain retail-only. All nine outgoing providers match. Some caller declarations still use an integer return type and discard the result. The recovered implementation supplies no return value.

The 1,344 guest cases reached every instruction. Native i386 GCC at -O0 and -O2 reproduced all 258,048 observation bytes with simulated helpers. The native harness reads descriptor flags in guest byte order. Gameplay remains unverified.

The predicted link, isolated Make build and production ELF share SHA-256 `8fbb0bffcab0c17e1f7b7f44fdfb40ded960a08df1abdfdff7f9db746fbf1299`. Twelve symbol positions moved. All 5,947 other checked slots and 189,088 protected data bytes stayed unchanged. Both compiler commands matched the build plan. All 766 tests passed.
