# Camera axis and bounce sound - 2026-12-22

## Game slice 1F4650

func_15154C90 selects func_151CC77C through D_8008ACC8 index 9 at 0x8008ACEC. The callback returns zero when the camera has no target or the target has no attached data. Otherwise it obtains two angles from func_15145974. Effect type 0x9A writes a negated horizontal offset at 0x60. Other types write the vertical offset at 0x64. The two distinct float literals, multiplication order and final addition preserve retail rounding.

All 49 words match with five relocations and no guard. Guest tests ran 2,048 dispatcher cases with both controlled angles and the linked angle helper. They compared the complete 128-byte effect region and checked the release path.

## Game slice 15F680

func_15132DDC selects func_15133D20 through D_80089934 index 11 at 0x80089960. It calls func_15133B98 before drawing a random number. An odd draw selects a second unsigned draw to choose a sound from 440 through 449. The sound uses the original truncated contact coordinates. The callback returns one on both paths.

All 50 words match with four relocations and no guard. Guest tests exercised 4,096 floor contacts through the dispatcher and linked bounce routine with controlled collision, random and sound helpers. Both native harnesses together ran 262,144 calls and rejected 32 mutations. Two pre-existing integer and pointer warnings remain at the func_100043B4 calls in 15F680.

The combined production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,645 converted functions matched with zero address drift. Of these, 3,939 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
