# Game wave surface

[updateWaveSurface](../../conker/src/game/generated_142560.c#L3290) (`func_1511CB44`) no longer needs any of the eight stack corrections from [Note 3530](3530-game-wave-surface-match-20261220.md). Its 532 instructions and 168-byte frame are unchanged after linking.

## Stack layout

Writing the allocation to the mesh and then reading back the state pointer removes the temporary that IDO made for the chained assignment. A four-byte pad after the mode puts the rotation step at SP+0x58, width at SP+0x54 and height at SP+0x50. The angle spill stays at SP+0x4C. Padding alone enlarged the frame during testing.

Four HI16/LO16 entries still bind 0.81f and 12000.0f to D_800A3200 and D_800A3204. Both constant values are checked in the compact object before relocating. After resolving the literals, all 2,128 bytes match retail. This remains a guarded function.

## Verification

Run `python3 -B scripts/verify-wave-surface.py` under Linux with Unicorn and the 32-bit GCC toolchain. The [tools update](https://github.com/gipson-dev/64CBFD-Tools/commit/2434f748e27c368baef9631b1fbb21e63285f284) checks each of the four remaining bindings and rejects any raw byte difference after relocation. Both combinations of stale source and ledger failed during private validation.

- The native harness passed at -O0 and -O2, including category selection, displacement, shading, pulse alpha, handle creation and texture rotation wraparound.
- Both original mesh dispatch sites participated in 1,248 paired MIPS cases. The guest rejected a changed allocation size. Allocation, cosine, handle creation and rotation use controlled helpers. Live visuals and hardware behavior remain untested.
- The installed object has 31 relocation sites in this callback. Its resolved bytes agree with the compact function, production ELF and retail slot.

Focused Make preserved the complete 84-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,299 guard rows remain across 988 Game, 57 Init and one Debugger function.
