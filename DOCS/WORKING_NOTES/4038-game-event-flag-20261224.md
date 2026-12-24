# Event flag handler matches directly in C - 2026-12-24

The sole direct caller func_151A9024 passes events when owner byte 0x4C equals one. Command 0x17 sets bit zero at offset 0x28 and command 0x18 clears it when the event byte matches owner byte 0x80. Both paths for command 0x17 share an explicit return. This keeps the store ahead of the return and leaves the delay slot empty.

## Verification

Run `python3 -B scripts/verify-event-flag.py` against the current sources.

- The compiler emits the full 29-word leaf and the 15-word caller with its single call relocation at offset 0x24. Both match the ELF and US image. The four remaining guards described in [Note 348](348-game-identity-gated-event-flag-match-20260927.md) are gone.
- The extra word moves the next three compact functions and their relocations by four bytes into existing tail padding. Their text is unchanged. The entire padded object matches the baseline.
- The caller passed 4,096 MIPS cases including high command bits, four enable values, matches and misses, and both starting bit values. Three 32-bit UBSan builds passed 1,179,648 native cases covering every initial flag byte and command byte. No gameplay session was run.
- Make recompiled only generated_1D4E00.c. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,308 word guards across 1,716 functions and 4,199 guard-free functions (70.99% of 5,915).
