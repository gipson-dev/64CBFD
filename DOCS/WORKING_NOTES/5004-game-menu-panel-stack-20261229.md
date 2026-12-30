# Game menu panel stack

[drawMultiplayerMenuPanel](../../conker/src/game/generated_215960.c#L1531)
names `func_151EC648`. Its caller `func_151EC3E8` passes the display-list
cursor for state one. Move player preview locals inside case four and
declare the carousel indices before the signed slot count.

The [stack verifier](../../scripts/verify-menu-panel.py) reverses the 16
stack offsets and checks the result against the previous raw IDO digest.
The 280-byte frame and 98 relocation sites are unchanged. The suggestion
array at SP+0x8C fits below the cursor at +0x98. The roster helper
`func_151E24F0` returns at most two suggestions. Five words now match
without guards at raw indices 415, 418, 613, 642 and 643.

Private mode-four checks compared previous raw, new raw and fitted MIPS
in 1,024 scenarios with simulated helpers. Native SDK32 checks compared
the old and new C at -O0 and -O2 across 1,024 scenarios each. No gameplay
test was run. The focused Make rebuild preserved 1,475 object hashes, map,
binary, ELF and progress. All 67,108,864 US ROM bytes matched retail with
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The raw body remains 669 words for a 661-word slot. Length-matched
experiments still differed at 304 or more words after alignment. Keep
the heading style and progress reloads under investigation.
