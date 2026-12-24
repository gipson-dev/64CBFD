# Removing the final Game overflow bodies - 2026-12-23

## Animation command 79

The command table at D_800863FC dispatches element 79 (0x80086538) to func_1506EE60. A nonzero word supplies an unsigned 16-bit timer and signed upper half to func_15188810. A zero word calls func_15188A9C with just the owner key. Its list walk clears every matching timer. Removing the unused second argument eliminates a duplicate mask. All 19 words and eight relocations match directly, replacing the trampoline and 19 guards.

## Camera water distance

The four direct calls at 0x151232F4, 0x15124F48, 0x15125998 and 0x1512A914 retain their pointer interface. func_15125490 returns null unless in_water equals one and the truncated absolute distance reaches 100. It returns the actor through 300 and the sentinel pointer 1 from 301 onward.

The raw 26 words retain the actor in v1 and the distance in v0. Thirteen expected-word guards replace 25 trampoline guards. Ten exchange the register assignments. Three adjust the return branch, clear its redundant copy and omit the final copy, fitting the 25-word slot. The active comparison against 301 is in the delay slot at +0x38. The duplicate at +0x44 is skipped. This function still needs normalization.

## Verification

- Private comparisons preserved the raw instructions and relocations for 325 and 44 other C functions respectively. Both padded owners preserve their entire text, symbols and relocations. Production Make changed only these two of 1,475 objects.
- scripts/verify-game-overflow.py exercises the real animation dispatcher and both list helpers on existing nodes for 90 commands, including duplicate keys, signed modes, timer extension and clearing. It checks 72 camera inputs including fractional threshold boundaries. Retail, raw IDO and linked executions pass. Mutations of the timer mask and both live thresholds fail.
- Private native 32-bit checks passed 65,536 commands and 9,003 water cases at each of -O0, -O2 and -O3 with helper argument checks. Two incorrect C controls failed.
- The ELF has no .game_overflow section. Removing 184 body bytes and eight alignment bytes makes build/conker.us.bin identical to conker.us.bin (SHA-1 842e3d348e3c8ae0039e2ab367ad492f9b5266d8). The linked ELF SHA-256 is 1a051ec0dfc3fdc32b50704c6cad4bc04a5ab99ad7005545f1fe3ae2e081ce2c. All 189,088 protected bytes match.
- Independent reconstruction reproduced the full 67,108,864-byte US ROM at SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. All 5,896 converted functions remain byte-exact. Guard rows fell from 95,765 to 95,734 and guard-free functions rose to 4,108. Assembly inventory remains 155 slots.

Older private qualification scripts for 1506E0EC, 15070F60 and 15070D24 explicitly expect the previous 1506EE60 overflow rejection. They describe earlier snapshots. Use the current production padder and verifier for this state. This is an N64 build change, with no host gameplay claim.
