# Settings validator cursor relocation order

[Note 2392](2392-game-settings-validator-match-20261113.md) describes func_151DD9E4, now named validateMenuSettings. The function validates 23 signed settings against inclusive limits and restores defaults for out-of-range values. Its C body is unchanged. The settings loader func_151E22BC forwards the return value, so the integer return contract is preserved.

The generated_20AE20 Make target preserves all 38 compiler relocation sites in ELF order. This keeps the cursor at D_800E0BE0 + 3 when its signed low half crosses 0x8000. The two guards binding that address to D_800E0BE3 are gone. The remaining guard at offset 0x1A8 omits a second load of 23 after the loop has already left that value in v0. The 109-word compiler output occupies 108 words after padding. A screen of 360 loop and return forms did not recover a direct match.

Run python3 -B scripts/verify-game-settings-validator.py under WSL. The test uses a temporary consumer tree and fresh IDO compilation. GNU links matched retail across four layouts, including settings at 0x80107FFE. The guest model checked 11,776 cases across retail, raw C, isolated fitted and complete owner streams. Native UBSan passed 11,776 cases each at -O0, -O2 and -O3 and rejected five negative controls. Both caller windows passed 512 combined cases. The fitted stream matched 389 retail fault prefixes. These are bounded tests without gameplay or hardware coverage.

The independent link reproduced the baseline ELF. All 59 neighboring functions retained their code and relocations. The production object matched its private counterpart and all 1,474 other objects retained their hashes. The production ELF, map, binary and progress CSV were unchanged. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,814 guard rows remain across 1,170 functions, including 1,112 Game, 57 Init and one Debugger function.
