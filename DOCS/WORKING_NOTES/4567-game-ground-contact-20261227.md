# Game ground contact effect

[updateGroundContactEffect](../../conker/src/game/generated_197120.c#L150) (func_1516A3F4) now emits all 81 instructions and seven relocation sites directly from IDO. The stack frame is 80 bytes. All 17 former register and scheduling guards were removed.

The floor query updates the cached height and the local comparison value in one assignment. The effect tag is initialized before the extent, and the type follows the two size fields. Below the threshold the two signed motion components use one scale load. Both products still truncate through a signed 32-bit integer before the halfword stores.

## Verification

- The [installed regression](../../scripts/verify-ground-contact.py) compares the direct IDO object and both padding paths to the assembly reference, then binds the raw instructions against the ELF and US ROM at 0x1978A4. Twelve GNU links covered three layouts.
- The guest model checked 640 cases per stream including helper mutations and the complete 24-byte effect payload. Two original indirect caller windows exercised 144 cases per stream via entry 7. The access tests checked 94 interrupted prefixes over four fixtures.
- The SDK32 harness replayed 160 fixtures at each of -O0, -O2 and -O3 with UBSan and seven negative controls. Helper calls were modeled. These checks do not establish in-game rendering or hardware behavior.
- All 1,475 production object hashes, 20,292 ELF symbols, ELF bytes, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- Existing duplicate Make recipe warnings remain.

85,098 guard rows remain across 951 Game, 56 Init and one Debugger function. Compiler-only matches total 4,295 Game, 436 Init and 180 Debugger.
