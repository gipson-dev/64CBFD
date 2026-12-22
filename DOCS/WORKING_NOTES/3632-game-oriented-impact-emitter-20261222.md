# Oriented impact emitter - 2026-12-22

[func_151BFE84](../../conker/src/game/generated_1ED0F0.c) now emits all 133 words at ROM 0x1ED334 directly from C. The call at 0x151C14D0 in func_151C1180 passes the triangle, point, direction and emission flag in registers, with the slot and context on the stack.

The four initial effects run even when emission is disabled. With emission enabled and a triangle supplied, a successful basis calculation with a negative normal Y adds func_151C0644. The routine then calls func_151C0360 and submits an oriented packet to func_1514FBFC, including the 18-byte triangle. Without a triangle it submits the simpler point packet to func_1514FB98.

## Compiler and validation

Plain parameters caused IDO to save two extra registers and emit 138 words. Volatile parameters restored the length but changed load scheduling. Taking the addresses of both trailing parameters on the first call recovered the original 288-byte frame and instruction order without adding guards.

The MIPS test exercised 9,216 cases across all slot bytes, absent and present triangles, three emission values, basis failure and success, and negative, negative-zero and positive normal Y. The native 32-bit tests exercised those cases at -O0 and -O2 and rejected ten mutations. The harnesses checked call order and packet contents using controlled callees. Visual behavior remains untested.

The production build preserved the full object, ELF, map, guard ledger and 189,088 protected bytes. Only func_151BFE84 changed language in the combined and Game reports. Both Make targets were current on the next dry run.

- Final object SHA-256 `8ab42498c2f33559ac26a1881bb0c954d492ecec821327c9c52e7063f1ed806d`
- Final ELF SHA-256 `35e1e594002c62fc85efbec06c60e779cf85f41a0d42d72d5c655b28586ed4ab`
- The [US verifier](../../scripts/verify-us-rom.py) confirmed the extracted image and every byte of the 67,108,864-byte cartridge, SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,525 converted functions match with no address drift. Next inspect func_151C0098, which shares the first four calls and uses a separate submission routine.
