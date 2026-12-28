# Game jittered particles - 2026-12-28

[spawnJitteredGroundParticles](../../conker/src/game/generated_1A20A0.c#L112) (func_15174BF0) now emits 199 of 237 words directly. The view table uses 0x9A0-byte rows. The relative vector and surface pointer occupy SP+0xA4 and SP+0x9C in the 216-byte frame. Assigning the slot earlier and reading the model before storing the variant recovers the retail initialization and sound branch schedule.

## Remaining guards

The ledger drops from 79 to 38 rows for this routine. The change removes 42 previous offsets, updates seven expected instructions and adds one paired LO16 guard at +0x30C for the surface base. Eight remaining words cover floating-point register selection. The other 30 involve the ground query, surface classification and loop registers. Keep the ground pointer uninitialized on the guest failure path. The native checks do not establish defined C behavior for a provider that leaves this pointer unwritten.

## Verification

Run [verify-jittered-particles.py](../../scripts/verify-jittered-particles.py) in WSL after building the US image.

- Both padding tools matched all nine functions and literal pools. The constructor matched the original assembly across four GNU link layouts. Relocation types identify calls, including guMtxF2L in neighboring code.
- Guest comparisons covered 1,152 semantic cases, 72 caller cases, 391 memory boundaries, 36 unwritten outputs and 36 connected ground failures. Two unmapped surface boundaries matched. Failure-path boundary checks compare the original and fitted streams.
- The 32-bit native fixture uses the current signed RNG provider declaration. It passed 351 cases per profile at -O0, -O2 and -O3 and rejected three deliberate errors. No gameplay or hardware tests ran.
- All eight neighboring bodies and relative bindings remained unchanged. The fitted owner and all 1,475 production objects, ELF with 20,292 symbols, map, binary and progress CSV remained identical. The existing sqrtf intrinsic and duplicate Make recipe warnings remain.
- The linked count is 5,919 of 5,919 with zero drift. The assembly audit retained 132 entries. Independent reproduction matched the complete 67,108,864-byte US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The ledger now contains 82,643 rows across 964 functions (908 Game, 55 Init and one Debugger). This partial reduction adds no compiler-only function credit.
