# Game ring display list

[submitRingDisplayList](../../conker/src/game/generated_193430.c#L247) (func_151668B8) saves the signed ring offset, advances it by 0x80 and resets it at 0x500. It passes the saved offset to the draw wrapper before submitting the render state.

Splitting 0x2CA0 into 0x20, 0x80, 0x400 and 0x2800 recovers the temporary registers. Reading table entries 6 and 7 in index order recovers the two remaining loads. IDO emits all 56 words with a 56-byte frame and 18 relocation sites. All five guards were removed.

## Verification

- The [ring regression](../../scripts/verify-ring-display-list.py) checks the raw code and bindings against the production object, then compares the bound result with both the ELF and ROM. The guest test covers all 56 instructions over 2,688 cases. Every seventh case connects the original draw wrapper, descriptor updater and renderer. Another 768 cases exercise the descriptor callback window and command cursor.
- The SDK32 sweep runs all 65,536 signed halfword inputs with four mutation modes, three cache states and direct or indirect calls. Each of three optimization profiles passed 1,572,864 cases. The four negative controls change the mask, table operation, reset threshold and advance. The lower draw service is modeled.
- All 1,475 production object hashes, the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The build still reports duplicate Make recipes. No gameplay or hardware testing was performed.

85,337 guard rows remain across 955 Game, 56 Init and one Debugger function. Compiler-only matches now total 4,291 Game, 436 Init and 180 Debugger.
