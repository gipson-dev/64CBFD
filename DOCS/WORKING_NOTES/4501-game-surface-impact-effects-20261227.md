# Game surface impact effects

[querySurfaceAndEmitImpactEffects](../../conker/src/game/generated_E7380.c#L57) (func_150B9ED0) now compiles directly to all 291 instructions with 33 relocation sites. This retires all 103 guards from [Note 2551](2551-game-surface-impact-callback-guarded-byte-match-20261118.md).

## Source recovery

Naming the gate, query and burst results and restoring the local declaration order recovered the 344-byte frame. The callback still reads fresh coordinates for each gate. Computing the raised probe height in the same scope as the direction and query reproduced the last 29 scheduling and floating-point register differences. The integrity check, random draw order and descriptor fields are unchanged.

## Verification

Run `python3 -B scripts/verify-surface-impact-effects.py` after building. It rejects any guard for this function and checks raw object bytes and relocations against production before comparing the bound compiler stream and ELF with the US reference. The fixtures use the retail frame for all streams. The factory test takes its third stream from the linked ELF in place of the historical normalized code.

- Both private and installed checks passed 1,792 guest cases per stream and reached every instruction. They covered all mode bytes, descriptor contents including unwritten bytes, provider mutations and saved registers.
- The 25-word calling sequence in func_15058898 passed 576 cases. The factory test passed 192 cases, covering all 59 wrapper words with allocation, setup and release modeled.
- Native 32-bit checks passed 1,024 cases at each of -O0, -O2 and -O3. Ten deliberate mutations failed at -O2. The native checks compare initialized descriptor bytes. No live gameplay was tested.
- The four-function object and all 1,475 production object hashes were unchanged, as were the ELF, map, binary and progress CSV. Duplicate Make recipe warnings remain.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,501 guard rows remain across 1,014 Game, 57 Init and one Debugger function.
