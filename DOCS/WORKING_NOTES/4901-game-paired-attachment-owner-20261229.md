# Game paired attachment owner

[createPairedActorAttachments](../../conker/src/game/generated_1E73B0.c#L1533) (func_151BD828) emits 247 of 345 instructions directly, up from 243 in [Note 4801](4801-game-paired-attachment-stores-20261228.md).

Set the primary owner pointer immediately after copying the record. Initialize parameter zero after parameters one through three. Both edits reorder independent local assignments before the factory call. Six words now match at indices 53, 54, 60, 61, 62 and 140. Two new differences at 48 and 51 leave 98 guards. The 528-byte frame, 41 relocation bindings and 55 other raw functions are preserved.

The [regression](../../scripts/verify-paired-attachment-stores.py) checks the six newly recovered positions, prior direct stores, remaining guard offsets and linked US bytes. The neighboring number popup passed its own checks. Retail, raw and fitted MIPS each passed 256 cases covering direct and original caller entry at 0x15031B68, allocation failures and child masks. The native harness passed 128 cases each at -O0 and -O2. Callback and scale mutations failed at both levels. Factories were simulated.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
