# Effect allocation - 2026-12-22

func_15164780 reads the selected view's actor from struct108. It skips allocation when the actor and its player record both exist and the byte at player offset 0x198 is set. It requests the caller's trailing size plus 0x68 bytes through func_15167A68. On success it copies the 56-byte descriptor, clears six floats and sets six enable bytes to 1. The two bytes before the caller's trailing data stay untouched.

All 66 words and four relocations match without guards. The MIPS test ran 4,096 cases from func_150FC438 and func_15165628 at 0x150FC5F0 and 0x151658A4. It executed the linked allocation wrapper and memcpy, with controlled heap and registration calls. The test checked allocation failure, every branch of the player check, the complete descriptor and untouched trailing bytes. The native 32-bit tests ran 131,072 calls at two optimization levels and rejected 16 mutations. The neighboring distance routines passed 1,296 dispatcher cases and 864 native calls.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,666 converted functions matched with zero address drift. Of these, 3,960 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
