# Linked-state refresh matches directly in C - 2026-12-24

Moving the output pointer before the actor declaration in `func_151A084C` puts the saved output base at SP+0x28 in the 48-byte frame. Both the store and reload now match directly. The result uses the original output base and the mode read after the refresh call. Cleanup follows the current link.

## Verification

- Run `python3 -B scripts/verify-linked-refresh-151a084c.py` from the repository root. The full owner and isolated body agree on 55 words and both call relocations. The historical oracle runs without its two stack corrections.
- The callback at index 11 passed 48,384 guest executions across three link layouts, plus 5,376 dispatcher executions with the retail cleanup routine. The refresh helper is modeled. Native 32-bit tests at -O0, -O2 and -O3 each cover 8,192 cases including all 256 modes and changes to the link and mode during refresh.
- Make rebuilt one owner. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,652 word guards across 1,781 functions and 4,134 guard-free functions.
