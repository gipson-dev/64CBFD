# Note 3394 - Sequence selection and recent history

## Recovery

The call at 0x1507FAA8 in `func_1507F640` invokes this selector for the current player. It builds a list of sequence bytes from overrides, timers, actor state and level rules. The existing filter removes duplicates and recent entries, then falls back to history or zero when no fresh candidate remains. The selector draws a random index only for two or more choices. It resets the sequence cursor, advances the repeat counter and updates the five history bytes.

## Verification

All 289 words at ROM [0xAC480, 0xAC904) match directly from C in `conker/src/game/generated_AC030.c`. Explicit alternatives for the timeout and random index and the ordering of the history pointer and scalar locals reproduced the branch delays and stack offsets. No new guards were used. Neighboring text and relocations stayed identical.

Tools commit `26805f87` exercises 136 MIPS cases with the linked filter and history helpers. Native 32-bit GCC builds at -O0 and -O2 passed 136 cases each. Tests use synthetic sequence groups and modeled player queries, timer updates and random draws. Live gameplay and hardware remain untested.

The predicted ELF and isolated and production Make builds agree on SHA-256 `0e9928da9fbc1b41fea3e991717a6b7cdff9ad1ab240f2199fdfc96617b5760d`. No symbols moved. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes.

Total 5,347 / 5,514 (96.97%). Game 4,674 / 4,841 (96.55%). All 167 remaining differences are in Game.
