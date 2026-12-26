# Dispatch a script command byte

`dispatchScriptCommandByte` (`func_1507B884`) retains the generic `void(s32)` callback interface documented in [Note 2759](2759-game-actor-corner-quad-guarded-byte-match-20261129.md). Its table address appears at US offset `0x22B544`, slot 589. It takes the actual command byte from `D_800D1890`, looks up the callback in `D_80086150` and preserves the current actor and page around that call.

A plain void cast left an unused incoming argument store. A short-circuit discard in C keeps the parameter and suppresses the spill in IDO. The former omission guard is gone. All 28 instructions, 12 relocations and the 32-byte frame match directly.

## Verification

- `scripts/verify-script-command-byte.py` checks unpadded code, bindings and linked Game code and data. It exercises 2,048 cases per MIPS image and per SDK32 optimization level (-O0, -O2, -O3). A synthetic 256-entry table covers every byte with a null or mutating callback and four input words. The MIPS check also verifies the incoming argument home remains untouched.
- All five tests in `tools.tests.test_game_script_effect_presets` passed. Synthetic slots do not imply every byte is a valid retail script command. No gameplay claim.
- The private padded object, 1,475 production object hashes, map, ELF, extracted image and progress rows were unchanged. The retention audit preserved 132 assembly functions. All 5,919 linked C functions match and the independent US ROM rebuild matched 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- Game reached 3,948 of 5,246 direct matches. Overall 4,546 of 5,919 (76.80%) now match without word guards. The other 1,373 functions use 93,988 guard rows.
