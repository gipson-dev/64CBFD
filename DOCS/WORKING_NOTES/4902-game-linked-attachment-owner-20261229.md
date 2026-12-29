# Game linked attachment owner

[createLinkedAttachmentPairs](../../conker/src/game/generated_126F60.c#L140) (func_150F9BB0) emits 279 of 386 instructions directly, up from 275. [Note 3146](3146-game-attachment-constructor-match-20261216.md) describes the 70-tick record and callback slot 77.

The assignment order recovered for slot 64 in [Note 4901](4901-game-paired-attachment-owner-20261229.md) also works here. Save the owner pointer after the record copy and clear parameter zero after setting parameters one through three. Words 54, 55, 61, 62, 63 and 141 now match. Two new differences at 49 and 52 leave 107 guards. The 552-byte frame, 45 relocation bindings and other 16 raw functions are preserved.

The [regression](../../scripts/verify-paired-attachment-stores.py) compiles both source files and checks the recovered instructions, guard offsets and linked US bytes. The constructor tests in tools/tests/test_game_attachment_constructor.py passed for direct and caller entry. Retail, raw and fitted MIPS each passed 65 direct and 17 caller cases. Native tests passed 128 cases each at -O0 and -O2. Factories were simulated. Existing duplicate Make recipe warnings remain.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
