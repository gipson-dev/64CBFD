# Global identity handler matches directly in C - 2026-12-24

func_15149434 dispatches to func_1519E818 through slot 4 of D_8008A8D8. On command zero, naming the owner comparison preserves the short-circuit identity check and the clear of D_800E0920 after func_1516972C returns. Command 0x2D saves the original event pointer during the first comparison and reads the companion byte after replacing the owner.

## Verification

Run `python3 -B scripts/verify-identity-swaps.py` against the current sources.

- All 45 instructions match the retail slot after relocation. The 24-byte frame, helper call and both global address relocations are intact. The raw text changed only at the 18 former guard sites. The padded object matched production.
- The twenty handlers passed 20,560 MIPS dispatcher cases including overlapping events and 61,440 native cases across three 32-bit UBSan profiles with strict aliasing disabled. The MIPS test checks the global at helper entry, changes it during the simulated call and requires a clear after return. Unrelated paths preserve the initial value. No gameplay session was run.
- Make recompiled only generated_1CA420.c. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,317 word guards across 1,718 functions and 4,197 guard-free functions (70.96% of 5,915).
