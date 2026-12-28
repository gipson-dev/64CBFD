# Game ring constructor - 2026-12-28

[createRingEffect](../../conker/src/game/generated_F5800.c#L191) (func_150C88D0) now emits 99 of 102 words directly. Moving the final band pointer calculation ahead of the clears at 0x40 and 0x44 removes 19 of 22 guards. The three remaining words are the commutative allocation add at +0x40 and the angle-step store and branch at +0x128 and +0x12C.

Retail reads descriptor->count at word 56, before clearing the floats. For a guest descriptor at effect+0x2C the count itself lies at effect+0x40. The guest model covers that overlap. Native cases use nonoverlapping legal objects.

## Verification

Run [verify-ring-constructor.py](../../scripts/verify-ring-constructor.py) in WSL after building the US image.

- Raw IDO and the fitted owner agree on all six relocation sites. The raw stream passed 820 semantic cases. Normalized code, fitted code, linked code and US image each passed the same 820 cases and 135 paired access cuts using the Note 2678 models.
- Both caller windows at ROM calls 0xF79A0 and 0xF9A00 passed 144 executions across the four streams. A changed priority was detected. Provider internals were modeled.
- Native SDK32 checks passed 376 cases each at -O0, -O2 and -O3 and rejected ten deliberate errors. No gameplay or hardware test ran.
- All 18 neighboring bodies and relative bindings were unchanged. The updater literal pool check passed. The private fitted object and all 1,475 production objects matched the baseline byte for byte, as did the ELF with 20,292 symbols, map, binary and progress CSV. Existing pointer and duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. Independent US ROM reproduction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,034 to 83,015 rows across 971 guarded functions (915 Game, 55 Init and one Debugger). Functions without guards remain at 4,331 of 5,246 Game (82.56%) and 4,948 of 5,919 overall (83.60%).
