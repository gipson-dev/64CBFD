# Game billboard descriptor stores

[attachActorBillboardPair](../../conker/src/game/generated_100810.c#L71) (func_150D3360) emits 364 of 450 instructions directly, up from 362 in [Note 4798](4798-game-billboard-depth-stores-20261228.md).

Set the first descriptor's height before its width and clear blue after setting alpha. Both dimensions remain 100.0f. All fields are assigned before the first factory call. IDO now emits the retail stores at offsets 0x408 and 0x4A4. Four neighboring guards check the new store order, leaving 86 guards. The 520-byte frame, 35 raw relocation sites and 11 other functions in the source file are unchanged.

The [regression](../../scripts/verify-paired-attachment-stores.py) checks the two stores and all three previously recovered depth stores. The private Note 4798 tests ran 384 cases each on retail, raw and fitted MIPS, including 192 through the caller. The 255,420-byte trace and 131,368-byte buffer comparison passed. Native tests reproduced the trace at -O0 and -O2. Changes to the descriptor code and sound trigger threshold failed at both levels. Factory calls were simulated.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
