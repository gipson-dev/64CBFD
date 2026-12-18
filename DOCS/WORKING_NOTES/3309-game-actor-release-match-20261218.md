# 3309 — Actor cleanup

In `conker/src/game_83300.c`, `func_15060F28` releases actor resources and updates the slot state. Reason 1 additionally unregisters the actor by index. Reason 2 clears the slot directly. Otherwise record flags determine whether the high bit survives. The routine reads the attachment again after callbacks that may replace it.

The 32-byte frame and 175 raw instructions came from C. The seven expected-word guards adjust five branch offsets, move the slot store ahead of the unconditional branch and duplicate the first resource load in its delay slot. All 176 padded words and 39 relocations matched. Five independent link layouts agreed with retail assembly. The 88 other functions in the object stayed unchanged.

All 1,536 MIPS cases covered the full routine and matched raw and padded callback arguments, slot state and writes. A freestanding 32-bit GCC test at -O0 and -O2 reproduced all callback traces, including attachment replacement and per-player limits from -1 to 3. The fixture models helpers. It does not establish gameplay behavior or 64-bit portability.

The 58 retail call sites and their delay slots stayed unchanged from the prior production build. Of these, 44 occur in 36 byte-exact callers. The routine makes 23 calls to 14 helpers. Only `func_15084558` still differs from retail.

Production and private Make matched the predicted ELF SHA-256 `c5532ebf8b783fe89f5608aa9d76f833796b7dddb72f52eaf7110781a178e148`. All 5,947 other named routines, 1,454 other objects and 189,088 protected data bytes stayed unchanged.
