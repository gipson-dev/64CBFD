# Game four menu records direct match

[replaceFourMenuRecords](../../conker/src/game/generated_E4070.c#L574) (func_150B791C) matches all 137 words and 17 relocation sites directly. Set the first coordinate before the byte fields and convert the second coordinate after assigning the asset. For the next two records, set the alpha byte after converting the coordinate. The three conversions retain their order, as do the releases gated by slots 6 and 7 that use the current slot 5 pointer.

The raw compiler output changes only at the 18 previously guarded indices in the production profile. All other 19 functions retained their code and bindings under both compiler profiles. No guard rows remain for this function. This supersedes the guarded result in [Note 2534](2534-game-four-menu-record-replacement-guarded-byte-match-20261118.md).

The [regression](../../scripts/verify-four-menu-records.py) verifies the raw object against the fitted object, linked ELF and US slot. All 800 direct cases and 800 command 10 dispatcher cases passed. The direct cases cover all 137 instructions and the caller covers 20 of 52 instructions. Native 32-bit builds passed 800 cases each at -O0, -O2 and -O3 and rejected eight mutations. Native checks cover 56 defined descriptor bytes. The four unwritten bytes are checked only on MIPS.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
