# Game script list insertion - 2026-12-28

[insertOrderedScriptNode](../../conker/src/game_C8950.c#L137) (func_1509B810) now emits 57 of 59 words directly. This removes six guards from [Note 1911](1911-ordered-script-list-insertion-match-20261031.md). The two remaining guards at +0x14 and +0x1C exchange v0 and v1 for the initial tail load and cursor copy. Both relocations still bind D_800D2F48. The slot has no stack frame or padding.

The [caller](../../conker/src/game_C8950.c#L83) supplies a script node. The scan starts at the tail and passes equal keys so the new node precedes them. Keeping the predecessor read before the explicit continuation test preserves the final access and recovers the loop schedule and length increment.

## Verification

- Run `PYTHONPATH=. python3 -B scripts/verify-script-list-insertion.py` with the project toolchain, production build and US image. It checks fresh IDO output against the ledger and fitted object, compares both linked routines with the ROM and exercises raw and fitted code across three rebases.
- The MIPS suite passed 2,433 cases including 324 alias cases, plus 73 access prefix checks. The original caller passed 160 cases with modeled dependencies. Native tests passed 589,825 cases per profile at -O0, -O2 and -O3 with eight effective negative controls. These tests do not cover gameplay.
- The other 16 raw routines retained their bytes and relocations against 82921d7f4. All 773 native aliases are distinct. Unrelated IDO warnings at lines 67 and 70, native return warnings and duplicate Make recipes remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
