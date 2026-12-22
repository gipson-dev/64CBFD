# Particle scale callback - 2026-12-22

[generated_15D730.c](../../conker/src/game/generated_15D730.c) now has no assembly includes. The final callback, func_15131D9C, matches 20 words at extracted offset 0x15F24C with a 40-byte frame, one call relocation and no word guards.

## Caller and payload

The extracted image contains a single pointer at 0x800897F8 and no direct JAL. Slot 38 of D_80089760 dispatches from func_151303EC with a particle and its previous position. The callback ignores the second argument. Its 16-byte payload at +0xA8 holds two byte phases, two signed rates, a float base and two amplitudes. The existing func_15131C84 advances the phases and writes width and height at +0x38 and +0x3C. Returning one keeps the particle active.

## Verification

The relocated IDO bytes matched retail before padding. All 256 starting phases were exercised with opposing signed rates, four tick values and both direct and dispatched entry, for 2,048 MIPS cases. Expected outputs came from the retail wave table. Native tests used a deterministic wave substitute at -O0 and -O2, passed 2,048 cases and rejected eight mutations. The allocator and motion suites ran again. These checks cover code behavior without a gameplay claim.

Production Make retained the bytes of 1,475 objects, the map, the guard table, all 189,088 protected bytes and the linked ELF. Only this function's language changed in the Game and total CSVs. The recount found 5,539 exact C functions with zero drift and zero differences. The independent [US ROM check](../../scripts/verify-us-rom.py) matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Follow-up

Investigate the indirect entries for func_15116984 at 0x80088E94 and func_15165B80 at 0x8008B398. Check the dispatcher signatures before choosing return types. In particular, generated_129EE0.c and generated_191C30.c disagree on the return type of func_15165BB0.
