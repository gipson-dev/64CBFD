# Packed fade callback matches directly in C - 2026-12-24

The second callback in D_8008CBA0, `func_1516ECAC`, matches all 47 words after four normal relocations. The compound subtraction `value -= (u32)D_800BE9E4 * record[0x26]` preserves unsigned arithmetic and lets IDO load the step before the rate byte. The second LO16 relocation moves from +0x50 to +0x4C. This removes the three load corrections from [Note 1395](1395-packed-fade-scale-callback-and-renderer-deferral-20261015.md).

With an active timer, intensity increases toward 255. Otherwise the callback subtracts the step times the rate and clamps negative results to zero. If both the timer and intensity are zero, it returns 1 without updating either extent. The [updater](4021-game-packed-updater-20261224.md) handles removal.

## Verification

- Run `python3 -B scripts/verify-packed-fade.py` from the repository. The verifier checks the current raw object, relocation positions, linked code and retail bytes. It checks the callback pointer at ROM 0x231664 against the protected Game data.
- The guest tests passed 6,144 cases and 130 injected access faults. Running the actual updater, callback and cleanup instructions produced two removals and 254 active records in 256 cases. Lower-level unlink and destructor services were simulated.
- Native 32-bit tests checked all intensity and rate bytes across two timer states and eight step values, totaling 1,048,576 cases per profile at -O0, -O2 and -O3 with UBSan traps and strict aliasing disabled. The tests detected the wrong subtraction sign and wrong scale shift.
- The private padded object matched production. Make rebuilt only the affected C unit. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,454 word guards across 1,753 functions and 4,162 guard-free functions (70.36% of 5,915).
