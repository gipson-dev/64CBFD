# Record command handler matches directly in C - 2026-12-24

The sole direct caller func_1513BA78 routes owner type 1 to func_15109064. Both units now declare the same void interface with a struct132 pointer, a 32-bit payload address and a command byte. The command handler indexes the variable allocation as bytes to preserve the owner-first address addition. Sharing the default and copy return keeps the final store outside the delay slot.

## Verification

Run `python3 -B scripts/verify-record-command.py` against the current sources.

- All 30 handler words and 23 caller words match retail, including the call at ROM 0x168F5C. This removes the four guards from [Note 441](441-game-two-command-record-update-match-20260929.md). The next routine starts at 0x151090DC, after the delay slot at 0x151090D8.
- The compact caller text, symbols and relocations are unchanged. The additional instruction in the handler shifts subsequent compact routines and relocations by four bytes into tail padding. Both complete padded objects match production.
- The 9,224 MIPS cases cover every command byte, four owner types, three offsets, three initial flag values and eight overlapping copies. The type 2 path checks dispatch to func_151BA468 and simulates its return. Three 32-bit UBSan profiles with strict aliasing disabled passed 2,359,296 native cases, including every starting flag byte. No gameplay session was run.
- Make recompiled both units. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,281 word guards across 1,712 functions and 4,203 guard-free functions (71.06% of 5,915).
