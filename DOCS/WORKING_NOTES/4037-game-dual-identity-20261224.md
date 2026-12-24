# Dual identity handler matches directly in C - 2026-12-24

func_15149434 dispatches to func_151B5A9C through slot 21 of D_8008A8D8 at ROM offset 0x22F3EC. Command 0x2D swaps two identities independently. The second identity now uses a shared exit after a forward swap or a miss. This gives IDO a separate branch delay slot for restoring ra after the reverse swap. Plain early returns still produced 63 words.

## Verification

Run `python3 -B scripts/verify-identity-swaps.py` against the current sources.

- The compiler now emits 64 words with a 24-byte frame. The release call relocation to func_1516972C moved from 0xE4 to 0xE8. All 64 words and the trailing zero match the ELF and US image. This removes the four branch and scheduling replacements and the insertion described in [Note 2021](2021-game-dual-identity-event-handler-guarded-match-20261102.md).
- The dual handler passed 9,216 dispatcher cases covering every command byte, both key choices and misses for each identity, and four tag combinations. Another 432 cases overlapped the event with the owner. The harness checks the release argument and simulates the helper return.
- Across 21 handlers, 30,208 MIPS cases and 89,088 native cases passed. Native checks used three 32-bit UBSan builds with strict aliasing disabled. No gameplay session was run.
- Make recompiled only generated_1E26F0.c. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,312 word guards across 1,717 functions and 4,198 guard-free functions (70.97% of 5,915).
