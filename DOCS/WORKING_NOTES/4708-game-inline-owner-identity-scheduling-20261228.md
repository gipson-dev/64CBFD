# Game inline owner identity - 2026-12-28

[handleInlineOwnerIdentity](../../conker/src/game_DBA60.c#L273) (func_150AEDF8) now shares one firstIdentity local across the retarget and release paths. Each path reads the event only after testing its command. The first identity takes priority when both match. The replacement identity is still stored before reading the new key, which matters for overlapping records.

IDO now emits 42 of 43 words directly with the same 24-byte frame and release binding. The remaining guard at +0x50 reverses the two registers of bnel (54990013 to 57240013). This retires ten of eleven guards without adding a guard-free function.

[Verification](../../scripts/verify-inline-owner-identity.py) checks the 43 words and three padding words against the US image at 0xDC2A8. It covers 7,168 guest cases across nine alias layouts, 32 release cases and 10,752 dispatcher cases with the 74-entry registry. Native 32-bit tests with trapping UBSan passed 786,432 handler and 131,072 dispatch cases per profile at -O0, -O2 and -O3 with 12 negative controls. The alias check passed for 784 names and the isolated handler exports handleInlineOwnerIdentity. Compiling the full owner under strict native flags still encounters unrelated diagnostics in func_150AE5B0 and func_150AED9C.

Compared with efc49da02 all 1,475 production objects stayed byte-identical. Independent and production links preserved the entire ELF including 20,292 symbols, map, binary and progress CSV. The assembly audit retained 132 entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
