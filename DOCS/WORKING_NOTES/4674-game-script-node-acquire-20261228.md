# Game script node acquisition - 2026-12-28

[acquireScriptNode](../../conker/src/game_C8950.c#L76) (func_1509B5AC) now emits all 86 words and 13 relocations directly. This retires the six register guards from [Note 2381](2381-game-script-node-acquisition-match-20261113.md).

Both bitmap probes put the signed byte offset before the base pointer in the address expression. IDO now computes the offset in the original temporary register. The initial probe uses the full script ID even though lookup takes a signed halfword. The second probe still reads the bitmap and masked node ID after insertion.

## Verification

- [The regression](../../scripts/verify-script-node-acquire.py) compiles the owner with the Make flags, checks raw and fitted payloads and zero guards, relocates the raw code and compares the ELF and US slot. It checks both aligned direct calls and replays 96 cases per body through the original table caller.
- The guest suite passed 2,240 cases across four call paths with all 86 words covered and 128 additional stack overlap cases. The interpreter remains a bounded test provider.
- The current body passed 2,240 defined SDK32 cases per profile at -O0, -O2 and -O3. All six negative controls failed as intended. No hardware or gameplay test ran.
- The adjacent pointer diagnostics on lines 67 and 70 of game_C8950.c predate this change.
- The independently predicted object and ELF were identical to production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
