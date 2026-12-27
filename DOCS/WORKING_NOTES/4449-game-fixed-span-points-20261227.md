# Fixed-span point initialization

[initializeFixedSpanPoints](../../conker/src/game/fixed_span_points.c#L4) (func_151B4B78) initializes ten points across nine intervals. The expression 2000.0f / 9.0f rounds to the original 0x435E38E4 at D_800AA3C8. A separate literal unit keeps the pool independent of other functions in generated_1E0560. Both units use the same record definitions in owner_points.h.

## Scheduling

The old recipe in note 1205 checked all 41 words and rewrote 27. The new IDO output has the retail floating register assignments. Only 17 words differ, at +0x44 through +0x80 and +0x88. The remaining guards move two zero stores ahead of the pointer advance, adjust the displacements and schedule the last addition in the loop delay slot. The build checks the full raw body digest, relocation pair and pool before applying them. This removes 24 CSV rows, including 14 that already had identical words. No new compiler-only function is counted.

## Verification

Run PYTHONPATH=. python3 -B scripts/verify-fixed-span-points.py from the repository root under WSL with Unicorn.

- The verifier checks the literal and registration at US image offsets 0x24EE88 and 0x2345CC, compares all 164 linked bytes and checks every changed word against the CSV.
- Raw and linked MIPS each passed 256 flag cases including 60 aliases between the spacing literal and position or velocity fields. Both preserve velocity bytes and clear only flag 0x02. Native SDK32 passed 256 cases each at -O0, -O2 and -O3 and rejected three mutations. The portable source uses the retail spacing constant. Runtime modification of that constant is outside the native test.
- The independent private link and production build preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. All 5,919 linked C functions match with zero drift. The inventory retained 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate recipe warnings remain. No gameplay or hardware testing ran.

88,852 guard rows remain across 1,053 Game functions, 57 Init functions and one Debugger function.
