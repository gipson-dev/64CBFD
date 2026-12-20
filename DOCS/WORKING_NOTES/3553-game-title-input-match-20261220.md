# Title input and menu dispatch

The mode 3 entry in D_8008FDEC calls `func_151DE8F0` through the indirect dispatch in `func_151E51EC`. The recovered no-argument callback replaces a zero-return stub in generated_20AE20.c. It handles title initialization, the exit request, paired roster shifts, controller crossings and repeat, demo skip, the timed message and menu dispatch. See [the original callback analysis](3543-game-title-input-candidate-20261220.md) and [the lock trace](3552-game-title-input-lock-20261220.md).

## Raw and guarded results

The unpadded IDO build emits 563 words, a 64-byte frame, the right 12 jump-table destinations and all 21 helper targets in order. It matches **396 words directly**. The other **167 words** require explicit expected-word and relocation guards. This is a guarded match. Four additional target rows bind the switch tables at 0x800AB960 and 0x800AB978. Two neighboring table-load entries account for the extra 0x30 bytes of compiler constants.

The independent schedule audit in tools commit `2a0f362b` takes the IDO bytes without reading the ledger or ROM. It inverts the transition branch, reassigns roster cursors, moves the locked-path pointer load into a likely delay slot and retargets the loop to word 109. It restores direct signed timer accesses and the repeated stores of the unchanged timer, folds the redundant narrowing for timer values 61 through 180, and reuses the constant one for mode dispatch. Subtracting 0.5 replaces adding -0.5 in the opacity calculation. The guest test compares the resulting bytes with ROM 0x20BDA0 through 0x20C66B.

## Validation

Run from the repository root under WSL with the project toolchain and Python Unicorn available.

```sh
python3 -B tools/tests/game_title_input_151de8f0_guest.py
python3 -B tools/tests/game_title_input_151de8f0_native.py
```

The raw owner passed 4,632 guest comparisons and 256 lock traces per build. The tests caught mutations to confirmation, dispatch, demo equality and a discarded controller read. Native tests passed multi-frame cases and 196,608 timer cases at both -O0 and -O2. These checks use controlled helpers. They do not establish live gameplay behavior.

The independent ELF prediction, isolated Make and production build agree at SHA-256 `a66bfbcf4358a65257a33938ee70c3fe82346dbacef290f7edb11eaece72abc5`. All 59 neighboring owner functions, 5,925 other linked functions, 1,454 other objects and 189,088 protected bytes were preserved. No host files changed.
