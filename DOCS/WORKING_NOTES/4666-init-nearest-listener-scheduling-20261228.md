# Init nearest listener scheduling - 2026-12-28

[queryNearestListenerSpatialAudio](../../conker/src/init_EB00.c#L1201) (func_100114D0) keeps the 120-byte frame and all five relocations from [Note 609](609-init-nearest-listener-spatial-query-match-20260930.md). Moving the result local and initializing the minimum before the cursor, with a separate -Wo,-no_const_in_reg compilation for this slot, recovers 81 of 85 words directly. The count load, test and loop-limit copy still use v1 instead of v0. The four remaining guards at offsets 0x24, 0x28, 0x34 and 0x3C preserve the D_80082FA0 binding. Removed 46 of 50 rows.

Unsigned operations retain the low 32 bits for coordinate differences, squared distances and scaling. A strict comparison keeps the first listener on ties. The zero index selects entry zero without a scan. The helper declaration follows init_A420.c. Both callers in this file pass the heading as float bits in a3 using the existing listener field access convention. Native checks use -fno-strict-aliasing for the shared record view.

## Verification

- [The regression](../../scripts/verify-init-nearest-listener.py) compared raw and fitted words, checked the four replacements and verified the linked slot against the US image. Both MIPS streams and each SDK32 profile (-O0, -O2, -O3 with UBSan traps) passed 320 cases with tied distances, wraparound, optional outputs and scaled volume. Three controls changed tie handling, loop bounds and scaling. The helper is modeled.
- [The spatial volume caller](../../scripts/verify-init-spatial-volume.py) passed 144 dispatch cases and 1,048,576 native cases per profile. It models the query. Existing unsigned volume pointer warnings at init_B1B0.c lines 308 and 329 remain. No live audio or hardware test was run.
- All 1,475 production object hashes, independently predicted and actual ELF bytes, map, binary and progress CSV stayed identical. All 5,919 linked functions match without drift. The audit retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Other trials

No direct match emerged from the Game owner profile screen or the private loader and owner preset variants. Debugger func_16000F8C still needs five register guards after the mask and exponent trials. Neither section changed.
