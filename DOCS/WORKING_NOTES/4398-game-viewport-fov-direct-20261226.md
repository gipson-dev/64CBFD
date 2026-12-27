# Viewport FOV transfer matches directly

`func_1501B0A0` (`transferViewportFov`) now compiles to all 99 retail words with an 80-byte frame. The 13 prologue guards from [Note 1371](1371-view-fov-transfer-reconstruction-20261014.md) are gone. The two signed indices, the seven helper calls and the caller at 0x1501AB4C are unchanged.

The IDO half-angle coefficient is 0.008726646f (0x3C0EFA35). Loading it as a literal schedules the load before the saved return address. A local variable moved seven stack references. The scoped macro avoids that extra stack slot. Native builds retain the mapped D_800968F4 input. The two later coefficients remain separate live loads at D_800968F8 and D_800968FC. Make checks the literal and the two relocation offsets before binding the pool. A one-bit mutation failed the check.

Run `python3 -B scripts/verify-game-viewport-fov.py` under WSL to check fresh IDO output, all 25 bindings, the linked slot, the half-angle factor, and the caller and delay slot.

- The private replay used the view FOV transfer oracle with the fresh raw words linked to current symbols. All 2,160 paired MIPS cases, 528 access prefixes and 36 cases using recovered sine and cosine code passed. The angle helper and final command were modeled. Live gameplay was not tested.
- Native 32-bit builds at -O0 and -O2 each passed 648 cases and rejected a late half-angle reload, wrong factor and wrong final scale. A constant equal to the fixture's initial value was indistinguishable from the initial read and received no negative-test credit.
- The other ten owner functions retained their code and bindings. All 1,475 production object hashes remained unchanged. The private and production links reproduced the baseline ELF byte for byte. The production map, decompressed image and progress CSV were unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions match without drift. All 132 retained assembly slots passed audit. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,563 guards remain across 1,161 functions, including 1,103 Game, 57 Init and one Debugger function.
